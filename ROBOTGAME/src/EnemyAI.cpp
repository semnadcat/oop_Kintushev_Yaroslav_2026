#include "EnemyAI.h"
#include <array>
#include <cstdlib>

EnemyAI::EnemyAI(MovementManager& movement) : movement(movement) {}

void EnemyAI::takeTurn(std::vector<std::unique_ptr<Robot>>& robots, Robot& player)
{
	int playerX, playerY;
	if (!movement.findRobotPosition(player, playerX, playerY)) return;
	const std::array<std::array<int, 2>, 4> directions{{{0, -1}, {0, 1}, {-1, 0}, {1, 0}}};
	for (const auto& entry : robots)
	{
		if (player.getHealth() == 0) break;
		Robot& enemy = *entry;
		int x, y;
		if (enemy.getHealth() == 0 || !movement.findRobotPosition(enemy, x, y)) continue;
		movement.recordTurn(enemy, x, y);
		const Ability* ability = enemy.getAbility(0);
		const int distance = std::abs(playerX - x) + std::abs(playerY - y);
		if (ability && ability->kind() == AbilityKind::Heal && enemy.getHealth() <= enemy.getMaxHealth() / 2)
			enemy.useAbility(0, movement);

		if (distance == 1)
		{
			movement.moveRobot(enemy, playerX, playerY);
			continue;
		}
		int bestX = x, bestY = y, bestDistance = distance;
		for (const auto& direction : directions)
		{
			const int targetX = x + direction[0], targetY = y + direction[1];
			const int nextDistance = std::abs(playerX - targetX) + std::abs(playerY - targetY);
			if (nextDistance < bestDistance && movement.canMoveTo(enemy, targetX, targetY))
			{
				bestDistance = nextDistance;
				bestX = targetX;
				bestY = targetY;
			}
		}
		if (bestDistance < distance)
			movement.moveRobot(enemy, bestX, bestY);
		else if (ability && ability->kind() == AbilityKind::Teleport)
			for (const auto& direction : directions)
			{
				const int targetX = playerX + direction[0], targetY = playerY + direction[1];
				const Cell* cell = movement.getField().getCell(targetX, targetY);
				if (!cell || !cell->isPassable() || cell->hasRobot()) continue;
				enemy.useAbility(0, movement, targetX, targetY);
				break;
			}
	}
}
