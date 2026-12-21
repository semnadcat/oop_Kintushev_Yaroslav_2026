#pragma once
#ifdef NDEBUG
#error Tests require assertions. Build without -DNDEBUG.
#endif
#include "TestLevels.h"
#include "Palette.h"
#include "Difficulty.h"
#include "CommandInput.h"
#include "EventLog.h"
#include <chrono>
#include "Game.h"
#include "EndlessLevels.h"
#include "FixedLevels.h"
#include "GameSave.h"
#include "RandomLevels.h"
#include "Components.h"
#include "Statuses.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>

class GameTests
{
	void mechanics()
	{
		GameField field(5, 5);
		std::mt19937 random(17);
		MovementManager movement(field, random);
		Robot player("P", Faction::Player, 100, 20, 3, 4, 50, 100);
		Robot enemy("E", Faction::Enemy, 40, 10, 2, 3, 40, 100);
		Components components;
		assert(movement.placeRobot(player, 0, 0));
		assert(movement.placeRobot(enemy, 4, 0));
		assert(player.addAbility(components.ability(AbilityKind::Ranged)));
		assert(!player.addAbility(components.ability(AbilityKind::Ranged)));
		assert(player.addAbility(components.ability(AbilityKind::Teleport)));
		assert(player.addAbility(components.ability(AbilityKind::Heal)));
		assert(player.addAbility(components.ability(AbilityKind::Area)));
		assert(player.getInventory() && !enemy.getInventory());
		assert(field.getCell(1, 0)->addStatus(std::make_unique<SlowStatus>()));
		assert(movement.moveRobot(player, 1, 0));
		int x, y;
		assert(movement.findRobotPosition(player, x, y) && x == 1 && y == 0);
		assert(!movement.moveRobot(player, 2, 0));
		assert(!player.useAbility(1, movement, 2, 1));
		player.processStatusesAtTurnEnd();
		assert(player.useAbility(0, movement, 4, 0));
		assert(enemy.getHealth() == 20);
		assert(player.useAbility(0, movement, 4, 0));
		assert(enemy.getHealth() == 0 && player.getExperience() == 50);
		assert(!field.getCell(4, 0)->hasRobot());
		player.addStatus(std::make_unique<OverloadStatus>());
		player.addStatus(std::make_unique<OverloadStatus>());
		assert(!player.useAbility(2, movement) && player.getEnergy() == 20);
		assert(player.useAbility(2, movement));
		assert(player.useAbility(3, movement));
		assert(!player.useAbility(2, movement));
		player.takeDamage(30);
		assert(player.getHealth() == 95);
		player.addStatus(std::make_unique<ItemPickupStatus>(ItemKind::Energy));
		player.processStatusesAtTurnEnd();
		assert(player.getInventory()->getItemCount() == 1);
		assert(player.getInventory()->useItem(0, player) && player.getEnergy() == 30);
		player.gainExperience(50);
		assert(player.getPendingUpgrades() == 1);
		assert(player.upgradeAbility(0) && player.getPendingUpgrades() == 0);
		player.restoreEnergy(50);
		assert(player.useAbility(1, movement, 4, 1));
		assert(movement.findRobotPosition(player, x, y) && x == 4 && y == 1);
	}
	void progression()
	{
		Game<TestLevels> game;
		game.start(AbilityKind::Ranged, std::mt19937(1));
		assert(game.dispatch({Action::South}) == RoundResult::Applied);
		assert(game.dispatch({Action::South}) == RoundResult::Rejected);
		assert(game.state().hasMoved());
		Game<TestLevels> battle;
		battle.start(AbilityKind::Ranged, std::mt19937(1));
		assert(battle.dispatch({Action::Ability, 1, 1, 0}) == RoundResult::Applied);
		assert(battle.dispatch({Action::Ability, 1, 1, 0}) == RoundResult::NextLevel);
		assert(battle.state().getNumber() == 2);
		assert(battle.state().getPlayer().getExperience() == 50);
		assert(battle.state().getPlayer().getEnergy() == 50);
		assert(battle.dispatch({Action::Ability, 1, 1, 0}) == RoundResult::Applied);
		assert(battle.dispatch({Action::Ability, 1, 1, 0}) == RoundResult::Won);
		assert(battle.state().getPlayer().getRank() == 2);
	}
	void levels(const std::filesystem::path& directory)
	{
		FixedLevels fixed(directory / "levels.txt");
		std::mt19937 random(52);
		assert(fixed.contains(3) && !fixed.contains(4));
		Game<FixedLevels> game(std::move(fixed));
		game.start(AbilityKind::Heal, random);
		Game<EndlessLevels> endless;
		endless.start(AbilityKind::Teleport, random);
		EndlessLevels endlessLevels;
		assert(endlessLevels.contains(300));
		RandomLevels<3> levels;
		assert(levels.contains(3) && !levels.contains(4));
		for (unsigned int seed = 0; seed != 120; ++seed)
		{
			std::mt19937 generator(seed);
			int previousCount = 0;
			for (std::size_t number = 1; number <= 8; ++number)
			{
				auto plan = endlessLevels.make(number, generator);
				GameInitializer().validate(plan);
				int count = 0;
				for (const auto& row : plan.rows)
					for (char value : row) if (value == '@' || value == '!') ++count;
				assert(count > previousCount);
				assert(plan.enemyRank == static_cast<int>(number));
				previousCount = count;
			}
		}
	}
	void storage(const std::filesystem::path& directory)
	{
		const auto first = directory / "unit-save.txt", second = directory / "unit-roundtrip.txt";
		Game<RandomLevels<3>> game;
		game.start(AbilityKind::Heal, std::mt19937(99));
		game.dispatch({Action::Ability, 1});
		game.dispatch({Action::South});
		game.dispatch({Action::View});
		GameSave store;
		store.save(first, game);
		store.save(first, game);
		LevelMode mode;
		auto restored = store.load(first, mode);
		assert(restored->hasMoved() == game.state().hasMoved());
		assert(restored->getPlayer().getEnergy() == game.state().getPlayer().getEnergy());
		assert(restored->getPlayer().getStatusDescriptions() == game.state().getPlayer().getStatusDescriptions());
		assert(restored->getView() == game.state().getView());
		Game<RandomLevels<3>> copy;
		assert(copy.restore(std::move(restored)) && mode == copy.mode());
		store.save(second, copy);
		std::ifstream a(first, std::ios::binary), b(second, std::ios::binary);
		assert(std::string(std::istreambuf_iterator<char>(a), {}) == std::string(std::istreambuf_iterator<char>(b), {}));
		a.close();
		b.close();
		std::ofstream(second, std::ios::app) << "extra";
		try { store.load(second, mode); assert(false); }
		catch (const std::runtime_error&) {}
		assert(copy.state().getPlayer().getEnergy() == game.state().getPlayer().getEnergy());
	}

	void statuses()
	{
		Robot r("r",Faction::Player,100,10,1,1,20,100);
		for(int i=0;i<2;++i){
			r.addStatus(std::make_unique<SlowStatus>(1));
			r.addStatus(std::make_unique<ShieldStatus>(4));
			r.addStatus(std::make_unique<OverloadStatus>());
			r.addStatus(std::make_unique<AttackBoostStatus>(3,2));
			r.addStatus(std::make_unique<ItemPickupStatus>(ItemKind::Energy));
		}
		assert(r.getAttackPower()==16 && r.preventsMovement());
		assert(r.preventsAbility() && !r.preventsAbility());
		r.takeDamage(9); assert(r.getHealth()==99);
		r.processStatusesAtTurnEnd();
		assert(r.getInventory()->getItemCount()==2 && r.preventsMovement());
		r.processStatusesAtTurnEnd();
		assert(r.getAttackPower()==10 && !r.preventsMovement() && r.getStatusDescriptions().empty());
		for(bool player:{true,false}){
			Robot e("e",Faction::Enemy,5,10,1,1,20,100);
			e.addStatus(std::make_unique<BurnStatus>(1,3,false));
			e.addStatus(std::make_unique<BurnStatus>(1,3,player));
			e.addStatus(std::make_unique<ShieldStatus>(1));
			assert(!e.processStatusesAtTurnEnd() && e.getHealth()==3);
			assert(e.processStatusesAtTurnEnd()==player && e.getHealth()==0);
		}
		
	}

	void configuration(const std::filesystem::path& assets)
	{
		assert(!CommandInput(assets / "controls.txt").usesFallback());
		std::ofstream("duplicate.txt") << "north w\nsouth W\n";
		CommandInput invalid("duplicate.txt");
		assert(invalid.usesFallback() && invalid.bindings() == Command::defaults);
		assert(CommandInput("missing.txt").usesFallback());
		Palette palette;
		assert(palette.initialize<false>({}));
		assert(palette.get(0, Palette::Player).first == 'P');
		assert(palette.initialize<true>(assets / "visuals.txt"));
		assert(palette.get(0, Palette::Player).first == '@');
		assert(!palette.initialize<true>("duplicate.txt"));
		std::mt19937 random(17);
		for (int grade = 0; grade <= 3; ++grade)
		{
			const auto rules = Difficulty::draw(grade, random);
			assert(rules.enemyRank(1) == 1 + grade);
			int count = 0;
			for (int bit = 1; bit <= 8; bit *= 2)
				if (rules.mask() & bit) ++count;
			assert(count == (grade == 3 ? 4 : grade));
		}
	}

	std::string readLog(const char* path)
	{
		std::ifstream file(path);
		assert(file);
		return std::string(std::istreambuf_iterator<char>(file), {});
	}

	void logs()
	{
		{
			EventLog log;
			assert(log.configure<false>(5));
			log.write(Channel::Program, "start");
			log.write(Channel::Game, "hidden");
			log.write(Channel::ProgramError, "failure");
			assert(log.configure<true>(15));
			log.write(Channel::Game, "move");
			log.write(Channel::GameError, "blocked");
			assert(!log.hasFailed());
		}
		assert(readLog("robotgame.log") == "[PROGRAM] start\n[PROGRAM ERROR] failure\n");
		assert(readLog("info.log") == "[GAME] move\n");
		assert(readLog("errors.log") == "[GAME ERROR] blocked\n");
	}

public:
	int run()
	{
		namespace fs = std::filesystem;
		const auto home = fs::current_path();
		const auto assets = home / "assets";
		if (!fs::is_regular_file(assets / "levels.txt"))
		{
			std::cerr << "Run the tests from the ROBOTGAME directory.\n";
			return 1;
		}
		const auto id = std::chrono::steady_clock::now().time_since_epoch().count();
		const auto temp = fs::temp_directory_path() / ("robotgame-tests-" + std::to_string(id));
		if (!fs::create_directory(temp)) return 1;
		try
		{
			fs::current_path(temp);
			mechanics();
			statuses();
			std::cout << "[OK] Mechanics and six statuses" << std::endl;
			progression();
			levels(assets);
			std::cout << "[OK] Progression, modes and 960 generated maps" << std::endl;
			storage(temp);
			std::cout << "[OK] Save, load and corrupted data" << std::endl;
			configuration(assets);
			logs();
			std::cout << "[OK] Controls, palette, difficulty and logging" << std::endl;
		}
		catch (const std::exception& error)
		{
			fs::current_path(home);
			std::cerr << error.what() << " (test data in " << temp << ")\n";
			return 1;
		}
		fs::current_path(home);
		fs::remove_all(temp);
		return 0;
	}
};
