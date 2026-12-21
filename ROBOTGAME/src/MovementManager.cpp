#include "MovementManager.h"
#include "Status.h"
#include <cstdlib>

MovementManager::MovementManager(GameField& field, std::mt19937& random)
	: field(field), random(random) {}

bool MovementManager::findRobotPosition(const Robot& robot, int& x, int& y) const
{
	for (int row = 0; row < field.getHeight(); ++row)
		for (int column = 0; column < field.getWidth(); ++column)
			if (field.getCell(column, row)->getRobot() == &robot)
			{
				x = column;
				y = row;
				return true;
			}
	return false;
}

bool MovementManager::placeRobot(Robot& robot, int x, int y)
{
	Cell* cell = field.getCell(x, y);
	int currentX, currentY;
	return cell && robot.getHealth() > 0 &&
		!findRobotPosition(robot, currentX, currentY) && cell->placeRobot(&robot);
}

bool MovementManager::canMoveTo(Robot& robot, int x, int y) const
{
	const Cell* cell = field.getCell(x, y);
	int originX, originY;
	return cell && cell->isPassable() && !cell->hasRobot() &&
		cell->getMovementCost() <= robot.getSpeed() &&
		robot.getHealth() > 0 && !robot.preventsMovement() &&
		findRobotPosition(robot, originX, originY) &&
		std::abs(x - originX) + std::abs(y - originY) == 1;
}

void MovementManager::enter(Robot& robot, Cell& origin, Cell& destination)
{
	destination.placeRobot(&robot);
	origin.removeRobot();
	robot.addStatus(destination.takeRandomStatus(random));
}

bool MovementManager::moveRobot(Robot& robot, int x, int y)
{
	int originX, originY;
	if (!field.isInside(x, y))
	{
		if (log) log->write(Channel::GameError, robot.getName(), " outside field at ", x, ",", y);
		return false;
	}
	if (robot.getHealth() <= 0 ||
		!findRobotPosition(robot, originX, originY)) return false;
	const int dx = x - originX;
	const int dy = y - originY;
	if (std::abs(dx) + std::abs(dy) != 1) return false;

	int remaining = robot.getSpeed();
	bool moved = false;
	while (remaining > 0)
	{
		Cell* next = field.getCell(x, y);
		if (!next || !next->isPassable() || next->getMovementCost() > remaining)
		{
			if (!moved && log) log->write(Channel::GameError, robot.getName(), " impassable or costly cell ", x, ",", y);
			break;
		}
		if (Robot* target = next->getRobot())
		{
			robot.interactWith(*target);
			if (log) log->write(Channel::Game, robot.getName(), " at ", x-dx, ",", y-dy,
				" interacts with ", target->getName(), " at ", x, ",", y, " HP=", target->getHealth());
			finishAttack(robot, *target);
			return true;
		}
		if (robot.preventsMovement()) break;
		enter(robot, *field.getCell(x - dx, y - dy), *next);
		if (log) log->write(Channel::Game, robot.getName(), " moves ", x-dx, ",", y-dy, " -> ", x, ",", y);
		moved = true;
		remaining -= next->getMovementCost();
		if (robot.preventsMovement()) break;
		x += dx;
		y += dy;
	}
	return moved;
}

bool MovementManager::teleport(Robot& robot, int x, int y, int radius)
{
	int originX, originY;
	Cell* cell = field.getCell(x, y);
	if (!cell || !cell->isPassable() || cell->hasRobot() || robot.preventsMovement() ||
		!findRobotPosition(robot, originX, originY) ||
		std::abs(x - originX) + std::abs(y - originY) > radius) return false;
	enter(robot, *field.getCell(originX, originY), *cell);
	return true;
}

bool MovementManager::removeRobot(Robot& robot)
{
	int x, y;
	if (!findRobotPosition(robot, x, y)) return false;
	field.getCell(x, y)->removeRobot();
	return true;
}

bool MovementManager::finishAttack(Robot& attacker, Robot& target)
{
	if (target.getHealth() > 0) return false;
	removeRobot(target);
	if (attacker.getFaction() == Faction::Player && target.getFaction() == Faction::Enemy)
		attacker.gainExperience(GameConstants::Progression::EXPERIENCE_FOR_KILL);
	return true;
}

void MovementManager::recordAbility(const Robot& actor, const Ability& ability, int x, int y,
	bool success, bool blocked) const
{
	if (!log) return;
	int ax = 0, ay = 0;
	findRobotPosition(actor, ax, ay);
	const std::string target = ability.needsTarget() ? " target " + std::to_string(x) + "," + std::to_string(y) : " self";
	const char* reason = success ? " used " : blocked ? " overload blocked " : " invalid target or insufficient energy for ";
	log->write(success ? Channel::Game : Channel::GameError, actor.getName(), " at ", ax, ",", ay,
		reason, ability.getName(), target, " energy=", actor.getEnergy());
}

GameField& MovementManager::getField() { return field; }
