#pragma once
#include "Robot.h"
#include "GameField.h"
#include "MovementManager.h"

class RobotFactory
{
	friend class GameSave;
	int x;
	int y;
	int productionPeriod;
	int turnsPassed = 0;

public:
	RobotFactory(int x, int y, int productionPeriod);
	int getX() const;
	int getY() const;
	int getProductionPeriod() const;
	bool advanceTurn();
	bool produceEnemy(GameField& field, MovementManager& movement,
		std::vector<std::unique_ptr<Robot>>& robots, std::mt19937& random, int rank);
};
