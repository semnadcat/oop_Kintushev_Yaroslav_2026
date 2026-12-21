#include "RobotFactory.h"
#include "Components.h"
#include <stdexcept>
#include <utility>

RobotFactory::RobotFactory(int x, int y, int period) : x(x), y(y), productionPeriod(period)
{
	if (x < 0 || y < 0 || period <= 0) throw std::invalid_argument("Invalid factory");
}
int RobotFactory::getX() const { return x; }
int RobotFactory::getY() const { return y; }
int RobotFactory::getProductionPeriod() const { return productionPeriod; }

bool RobotFactory::advanceTurn()
{
	if (++turnsPassed < productionPeriod) return false;
	turnsPassed = 0;
	return true;
}

bool RobotFactory::produceEnemy(GameField& field, MovementManager& movement,
	std::vector<std::unique_ptr<Robot>>& robots, std::mt19937& random, int rank)
{
	using namespace GameConstants::Factory;
	const int positions[SPAWN_POSITION_COUNT][2] = {
		{x - 1, y}, {x - 1, y + 1}, {x + 2, y}, {x + 2, y + 1},
		{x, y - 1}, {x + 1, y - 1}, {x, y + 2}, {x + 1, y + 2}
	};
	for (const auto& position : positions)
	{
		Cell* cell = field.getCell(position[0], position[1]);
		if (!cell || !cell->isPassable() || cell->hasRobot()) continue;
		auto enemy = std::make_unique<Robot>("FactoryEnemy", Faction::Enemy, ENEMY_MAX_HEALTH,
			ENEMY_ATTACK_POWER, ENEMY_SPEED, ENEMY_VISIBILITY, ENEMY_MAX_ENERGY,
			ENEMY_EXPERIENCE_TO_NEXT_RANK);
		enemy->setEnemyRank(rank);
		enemy->addAbility(Components().enemyAbility(random));
		if (!movement.placeRobot(*enemy, position[0], position[1])) continue;
		robots.push_back(std::move(enemy));
		return true;
	}
	return false;
}
