#include "AreaAttackAbility.h"
#include "MovementManager.h"
#include "Statuses.h"
#include <algorithm>
#include <climits>
#include <cstdlib>

AreaAttackAbility::AreaAttackAbility(int radius, int damage, int energyCost)
	: radius(std::max(1, radius)),
	  damage(std::max(1, damage)),
	  energyCost(std::max(1, energyCost))
{
}

AbilityKind AreaAttackAbility::kind() const { return AbilityKind::Area; }
std::string AreaAttackAbility::getName() const { return "Area Attack"; }
bool AreaAttackAbility::needsTarget() const { return false; }

bool AreaAttackAbility::use(Robot& robot, MovementManager& movement, int , int )
{
	int x, y;
	if (!movement.findRobotPosition(robot, x, y) || !robot.consumeEnergy(energyCost))
		return false;
	for (int targetY = 0; targetY < movement.getField().getHeight(); ++targetY)
	{
		for (int targetX = 0; targetX < movement.getField().getWidth(); ++targetX)
		{
			Robot* target = movement.getField().getCell(targetX, targetY)->getRobot();
			if (target && target != &robot && std::abs(targetX - x) + std::abs(targetY - y) <= radius)
			{
				target->takeDamage(damage);
				if (!movement.finishAttack(robot, *target))
					target->addStatus(std::make_unique<OverloadStatus>());
			}
		}
	}
	return true;
}

bool AreaAttackAbility::upgrade()
{
	if (radius > INT_MAX - GameConstants::Ability::RADIUS_UPGRADE) return false;
	radius += GameConstants::Ability::RADIUS_UPGRADE;
	return true;
}
