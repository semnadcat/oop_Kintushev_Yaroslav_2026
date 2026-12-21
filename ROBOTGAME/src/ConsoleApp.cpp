#include "ConsoleApp.h"
#include "EndlessLevels.h"
#include "FixedLevels.h"
#include "Game.h"
#include "RandomLevels.h"
#include <iostream>
#include <sstream>
#include <utility>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

ConsoleApp::ConsoleApp(std::filesystem::path directory)
	: assets(std::move(directory)), saveFile("robotgame.save"), input(assets / "controls.txt"),
	  renderer(std::cout,
#ifdef _WIN32
		[](HANDLE handle)
		{
			DWORD mode;
			return GetConsoleMode(handle, &mode) &&
				SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
		}(GetStdHandle(STD_OUTPUT_HANDLE))
#else
		isatty(STDOUT_FILENO)
#endif
	) {}

std::unique_ptr<GameSession> ConsoleApp::makeSession(LevelMode mode) const
{
	switch (mode)
	{
		case LevelMode::Fixed: return std::make_unique<Game<FixedLevels>>(FixedLevels(assets / "levels.txt"));
		case LevelMode::Random: return std::make_unique<Game<RandomLevels<3>>>();
		case LevelMode::Endless: return std::make_unique<Game<EndlessLevels>>();
	}
	throw std::runtime_error("Unknown game mode");
}

int ConsoleApp::choice(std::string_view prompt, int maximum)
{
	std::string line;
	while (true)
	{
		renderer.prompt(prompt);
		if (!input.readLine(line)) return -1;
		std::istringstream parser(line);
		int number;
		char extra;
		if (parser >> number && !(parser >> extra) && number >= 0 && number <= maximum) return number;
		renderer.message("Invalid option.");
	}
}

bool ConsoleApp::settings()
{
	const int theme = choice("Theme: 0 standard, 1 assets/visuals.txt: ", 1);
	if (theme < 0) return false;
	const int mask = choice("Add categories: 1 program, 2 game, 4 program errors, 8 game errors. 0 off, 15 all: ", 15);
	if (mask < 0) return false;
	const int split = mask ? choice("0 robotgame.log, 1 info.log + errors.log: ", 1) : 0;
	if (split < 0) return false;
	if (!(split ? log.configure<true>(mask) : log.configure<false>(mask)))
	{
		renderer.message("Cannot open log files. Previous settings retained.");
		return true;
	}
	if (theme == 0) renderer.setTheme<false>({});
	else if (!renderer.setTheme<true>(assets / "visuals.txt"))
	{
		renderer.setTheme<false>({});
		renderer.message("Invalid visuals.txt. Standard theme enabled.");
		log.write(Channel::ProgramError, "Invalid visuals.txt");
	}
	log.write(Channel::Program, "Settings updated, log mask=", mask);
	if (input.usesFallback()) log.write(Channel::ProgramError, "Invalid controls.txt; defaults enabled");
	renderer.message("Settings applied.");
	return true;
}

bool ConsoleApp::load(std::unique_ptr<GameSession>& current)
{
	try
	{
		log.write(Channel::Program, "Load requested");
		LevelMode mode;
		auto level = saves.load(saveFile, mode);
		auto candidate = makeSession(mode);
		if (!candidate->restore(std::move(level))) throw std::runtime_error("Level does not belong to this mode");
		candidate->attach(log);
		current = std::move(candidate);
		log.write(Channel::Program, "Loaded level ", current->state().getNumber());
		renderer.message("Game loaded.");
		return true;
	}
	catch (const std::exception& error)
	{
		log.write(Channel::ProgramError, "Load failed: ", error.what());
		renderer.message(std::string("Load failed: ") + error.what());
		return false;
	}
}

bool ConsoleApp::prepare(Command& command, const Robot& player)
{
	std::string line;
	switch (command.action)
	{
		case Action::Learn:
			if (player.getPendingUpgrades() == 0) return false;
			renderer.abilityChoices(&player);
			[[fallthrough]];
		case Action::Ability: case Action::Item: case Action::Upgrade: break;
		default: return true;
	}
	renderer.prompt(command.action == Action::Ability
		? "Ability number (targeted: number x y, coordinates start at 0): " : "Number: ");
	if (!input.readArguments(line)) return false;
	std::istringstream arguments(line);
	if (!(arguments >> command.index) || command.index <= 0) return false;
	if (command.action == Action::Ability)
	{
		const Ability* ability = player.getAbility(command.index - 1);
		if (!ability) return false;
		if (ability->needsTarget() && !(arguments >> command.x >> command.y)) return false;
	}
	arguments >> std::ws;
	return arguments.eof();
}

bool ConsoleApp::play(std::unique_ptr<GameSession>& current)
{
	renderer.render(current->state());
	while (true)
	{
		if (log.hasFailed()) { renderer.message("Log write failed. Logging disabled."); log.configure<false>(0); }
		renderer.actionPrompt(input.bindings());
		std::optional<Action> action;
		if (!input.readAction(action)) return false;
		if (!action) { log.write(Channel::GameError, "Unknown key"); renderer.message("Unknown action."); continue; }
		if (*action == Action::Menu) { log.write(Channel::Program, "Return to menu"); return true; }
		if (*action == Action::Save)
		{
			try
			{
				log.write(Channel::Program, "Save requested");
				saves.save(saveFile, *current);
				log.write(Channel::Program, "Game saved");
				renderer.message("Game saved.");
			}
			catch (const std::exception& error)
			{
				log.write(Channel::ProgramError, "Save failed: ", error.what());
				renderer.message(std::string("Save failed: ") + error.what());
			}
			continue;
		}
		if (*action == Action::Load)
		{
			if (load(current)) renderer.render(current->state());
			continue;
		}

		Command command{*action};
		const auto name = Command::names[static_cast<std::size_t>(*action)];
		if (!prepare(command, current->state().getPlayer()))
		{
			log.write(Channel::GameError, "Invalid arguments: ", name);
			renderer.message("Invalid arguments or unavailable choice.");
			continue;
		}
		const auto result = current->dispatch(command);
		if (result == RoundResult::Rejected)
			log.write(Channel::GameError, "Player rejected: ", name, " slot=", command.index);
		else
			log.write(Channel::Game, "Player completed ", name, " slot=", command.index);
		if (result == RoundResult::Won || result == RoundResult::Lost)
		{
			log.write(Channel::Game, result == RoundResult::Won ? "Victory" : "Defeat");
			renderer.message(result == RoundResult::Won ? "You won!" : "You lost!");
			return true;
		}
		if (result == RoundResult::Rejected)
		{
			const auto& state = current->state();
			if (*action == Action::Ability && state.usedAbility() && state.difficulty().has(Difficulty::SingleCast))
				renderer.message("Only one successful cast per turn.");
			else if (*action == Action::Upgrade && state.difficulty().has(Difficulty::NoUpgrade))
				renderer.message("Upgrades disabled. Learn a new ability instead.");
			else renderer.message("Action rejected.");
		}
		else if (result == RoundResult::NextLevel) renderer.message("Next level.");
		renderer.render(current->state());
	}
}

void ConsoleApp::run()
{
	if (input.usesFallback()) renderer.message("Invalid or missing controls file. Default controls enabled.");
	std::string line;
	while (true)
	{
		renderer.menu();
		if (!input.readLine(line)) return;
		std::istringstream selection(line);
		int option;
		char extra;
		if (!(selection >> option) || (selection >> extra) || option < 0 || option > 5)
		{
			renderer.message("Invalid menu choice.");
			continue;
		}
		if (option == 0) { log.write(Channel::Program, "Exit"); return; }
		if (option == 5)
		{
			if (!settings()) return;
			continue;
		}
		std::unique_ptr<GameSession> current;
		try
		{
			if (option == 4)
			{
				if (!load(current)) continue;
			}
			else
			{
				current = makeSession(static_cast<LevelMode>(option));
				renderer.abilityChoices();
				renderer.prompt("Starting ability (1-4, 0 to return): ");
				if (!input.readLine(line)) return;
				std::istringstream start(line);
				int ability = -1;
				if (!(start >> ability) || (start >> extra) || ability < 0 || ability > 4)
				{
					renderer.message("Invalid starting ability.");
					continue;
				}
				if (ability == 0) continue;
				const int grade = choice("Difficulty: 0 classic, 1 medium, 2 hard, 3 extreme: ", 3);
				if (grade < 0) return;
				current->attach(log);
				current->start(static_cast<AbilityKind>(ability - 1), std::mt19937(std::random_device{}()), grade);
				log.write(Channel::Program, "New game mode=", option, " difficulty=", grade,
					" modifiers=", current->state().difficulty().mask());
			}
			if (!play(current)) return;
		}
		catch (const std::exception& error)
		{
			log.write(Channel::ProgramError, "Game error: ", error.what());
			renderer.message(std::string("Game error: ") + error.what());
		}
	}
}
