#include "LevelState.h"
#include "Components.h"
#include <algorithm>
#include <stdexcept>
#include <utility>

LevelState::LevelState(int width, int height, std::size_t number, std::mt19937 random)
	: random(std::move(random)), field(width, height), movement(field, this->random),
	  controller(movement), enemyAI(movement), visibility(field, movement), number(number) {}

const GameField& LevelState::getField() const { return field; }
const Robot& LevelState::getPlayer() const { return *player; }
const RobotFactory* LevelState::getFactory() const { return factory.get(); }
std::size_t LevelState::getNumber() const { return number; }
int LevelState::getView() const { return view; }
bool LevelState::hasMoved() const { return controller.hasMoved(); }
bool LevelState::hasEnemies() const { return !enemies.empty(); }
const std::mt19937& LevelState::randomState() const { return random; }

void LevelState::configure(Difficulty difficulty, EventLog* events)
{
	rules = difficulty;
	log = events;
	movement.attach(events);
}

void LevelState::applyRandomStatus()
{
	if (!rules.has(Difficulty::RandomStatus)) return;
	auto status = Components().cellStatus(random);
	if (log) log->write(Channel::Game, "Player receives ", status->describe());
	player->addStatus(std::move(status));
}

void LevelState::enter(std::unique_ptr<Robot> robot)
{
	if (player || !robot || !movement.placeRobot(*robot, startX, startY))
		throw std::logic_error("Invalid player placement");
	player = std::move(robot);
	applyRandomStatus();
	visibility.update(*player);
}

std::unique_ptr<Robot> LevelState::takePlayer()
{
	movement.removeRobot(*player);
	return std::move(player);
}

void LevelState::removeFallen()
{
	enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](const auto& enemy)
		{ return enemy->getHealth() <= 0; }), enemies.end());
}

RoundResult LevelState::apply(const Command& command)
{
	const int oldRank = player->getRank();
	if (command.action == Action::Upgrade && rules.has(Difficulty::NoUpgrade))
		return RoundResult::Rejected;
	if (command.action == Action::Ability && rules.has(Difficulty::SingleCast) && castUsed)
		return RoundResult::Rejected;
	if (command.action == Action::View)
	{
		view = (view + 1) % (GameConstants::Visualization::MAX_MODE + 1);
		return RoundResult::Applied;
	}
	if (command.action == Action::End)
	{
		if (log) log->write(Channel::Game, "Player ends turn, enemy phase");
		player->processStatusesAtTurnEnd();
		enemyAI.takeTurn(enemies, *player);
		for (auto& enemy : enemies)
		{
			if (enemy->processStatusesAtTurnEnd() && enemy->getHealth() == 0)
				player->gainExperience(GameConstants::Progression::EXPERIENCE_FOR_KILL);
			if (enemy->getHealth() == 0) movement.removeRobot(*enemy);
			else enemy->restoreEnergyPerTurn();
		}
		if (player->getHealth() == 0) return RoundResult::Lost;
		player->restoreEnergyPerTurn();
		controller.reset();
		castUsed = false;
		removeFallen();
		if (hasEnemies() && factory && factory->advanceTurn())
		{
			if (factory->produceEnemy(field, movement, enemies, random, enemyRank) && log)
				log->write(Channel::Game, "Factory produced enemy rank ", enemyRank);
		}
		if (hasEnemies()) applyRandomStatus();
	}
	else
	{
		if (!controller.execute(*player, command)) return RoundResult::Rejected;
		if (command.action == Action::Ability) castUsed = true;
		removeFallen();
	}
	visibility.update(*player);
	if (log && player->getRank() != oldRank)
		log->write(Channel::Game, "Player rank ", oldRank, " -> ", player->getRank());
	return hasEnemies() ? RoundResult::Applied : RoundResult::NextLevel;
}
