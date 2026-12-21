#include "Renderer.h"
#include "Components.h"
#include <iomanip>
#include <ostream>

Renderer::Renderer(std::ostream& output, bool color) : out(output), color(color) { setTheme<false>({}); }

void Renderer::printBorder(int width) const
{
	out << "   ";
	for (int x = 0; x < width; ++x) out << "+---";
	out << "+\n";
}

void Renderer::renderField(const GameField& field, int mode) const
{
	out << "    ";
	for (int x = 0; x < field.getWidth(); ++x) out << std::setw(2) << x << "  ";
	out << '\n';
	printBorder(field.getWidth());
	for (int y = 0; y < field.getHeight(); ++y)
	{
		out << std::setw(2) << y << ' ';
		for (int x = 0; x < field.getWidth(); ++x)
		{
			const Cell& cell = *field.getCell(x, y);
			const Robot* robot = cell.getRobot();
			Palette::Entity entity = Palette::Fog;
			if (cell.isVisible() && robot && robot->getHealth() > 0)
				entity = robot->getFaction() == Faction::Player ? Palette::Player : Palette::Enemy;
			else if (cell.isDiscovered() && !cell.isPassable())
				entity = cell.isFactory() ? Palette::Factory : Palette::Wall;
			else if (cell.isVisible())
			{
				if (mode == GameConstants::Visualization::STATUSES_MODE && cell.getStatusCount() > 0)
					entity = Palette::StatusCell;
				else if (cell.getMovementCost() == 2) entity = Palette::Cost2;
				else if (cell.getMovementCost() == 3) entity = Palette::Cost3;
				else entity = Palette::Floor;
			}
			const auto [symbol, code] = palette.get(mode, entity);
			out << "| ";
			if (color && code) out << "\033[" << code << 'm';
			out << symbol;
			if (color && code) out << "\033[0m";
			out << ' ';
		}
		out << "|\n";
		printBorder(field.getWidth());
	}
}

void Renderer::render(const LevelState& state) const
{
	const Robot& player = state.getPlayer();
	const char* views[] = {"standard", "enemies", "impassable", "statuses"};
	out << "\nLevel " << state.getNumber() << " | view: " << views[state.getView()] << "\n";
	renderField(state.getField(), state.getView());
	for (std::size_t i = 0; i < Palette::names.size(); ++i)
		out << palette.get(state.getView(), i).first << ':' << Palette::names[i] << "  ";
	const auto& rules = state.difficulty();
	out << "\nDifficulty " << rules.level();
	if (rules.has(Difficulty::SingleCast)) out << (state.usedAbility() ? " | cast spent" : " | one cast");
	if (rules.has(Difficulty::RandomStatus)) out << " | random status";
	if (rules.has(Difficulty::KeepStatuses)) out << " | persistent statuses";
	if (rules.has(Difficulty::NoUpgrade)) out << " | learn only";
	out << '\n';
	out << "HP " << player.getHealth() << '/' << player.getMaxHealth()
		<< " | energy " << player.getEnergy() << '/' << player.getMaxEnergy()
		<< " | attack " << player.getAttackPower()
		<< " | rank " << player.getRank()
		<< " | XP " << player.getExperience() << '/' << player.getExperienceToNextRank()
		<< " | move " << (state.hasMoved() ? "used" : "ready") << '\n';
	for (const auto& status : player.getStatusDescriptions()) out << "  " << status << '\n';
	for (int index = 0; index < player.getAbilityCount(); ++index)
		out << "  Ability " << index + 1 << ": " << player.getAbility(index)->getName() << '\n';
	const auto& inventory = *player.getInventory();
	for (int index = 0; index < inventory.getItemCount(); ++index)
		out << "  Item " << index + 1 << ": " << inventory.getItem(index)->getName() << '\n';
	if (player.getPendingUpgrades() > 0) out << "Rank choices: " << player.getPendingUpgrades() << '\n';
}

void Renderer::menu() const
{
	prompt("\n1 Fixed levels | 2 Random levels | 3 Endless | 4 Load | 5 Settings | 0 Exit\nChoice: ");
}

void Renderer::actionPrompt(std::string_view keys) const
{
	for (std::size_t index = 0; index < Command::names.size(); ++index)
		out << keys[index] << ':' << Command::names[index] << "  ";
	prompt("\nAction: ");
}

void Renderer::abilityChoices(const Robot* player) const
{
	const Components components;
	for (int index = 0; index < 4; ++index)
	{
		const auto kind = static_cast<AbilityKind>(index);
		if (!player || !player->hasAbility(kind))
			out << index + 1 << " " << components.ability(kind)->getName() << '\n';
	}
}

void Renderer::message(std::string_view text) const { out << text << '\n'; }
void Renderer::prompt(std::string_view text) const { out << text << std::flush; }
