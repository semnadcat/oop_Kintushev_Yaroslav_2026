#pragma once
#include "GameField.h"
#include <random>
#include "EventLog.h"

class MovementManager
{
	GameField& field;
	EventLog* log = nullptr;
	std::mt19937& random;
	void enter(Robot& robot, Cell& origin, Cell& destination);

public:
	void attach(EventLog* events) { log = events; }
	void recordTurn(const Robot& actor, int x, int y) const
	{
		if (log) log->write(Channel::Game, actor.getName(), " starts turn at ", x, ",", y);
	}
	void recordAbility(const Robot& actor, const Ability& ability, int x, int y, bool success, bool blocked) const;
	MovementManager(GameField& field, std::mt19937& random);
	bool findRobotPosition(const Robot& robot, int& x, int& y) const;
	bool canMoveTo(Robot& robot, int x, int y) const;
	bool placeRobot(Robot& robot, int x, int y);
	bool moveRobot(Robot& robot, int x, int y);
	bool teleport(Robot& robot, int x, int y, int radius);
	bool removeRobot(Robot& robot);
	bool finishAttack(Robot& attacker, Robot& target);
	GameField& getField();
};
