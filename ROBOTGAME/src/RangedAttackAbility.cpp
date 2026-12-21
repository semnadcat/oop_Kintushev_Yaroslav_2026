#include "RangedAttackAbility.h"
#include "MovementManager.h"
#include "Statuses.h"
#include <algorithm>
#include <climits>
#include <cstdlib>

RangedAttackAbility::RangedAttackAbility(int radius, int damage, int energyCost, int burnDuration, int burnDamage)
	: radius(std::max(1, radius)),
	  damage(std::max(1, damage)),
	  energyCost(std::max(1, energyCost)),
	  burnDuration(std::max(1, burnDuration)),
	  burnDamage(std::max(1, burnDamage))
{
}

AbilityKind RangedAttackAbility::kind() const { return AbilityKind::Ranged; }
std::string RangedAttackAbility::getName() const { return "Ranged Attack"; }
bool RangedAttackAbility::needsTarget() const { return true; }

bool RangedAttackAbility::use(Robot& robot, MovementManager& movement, int targetX, int targetY)
{
	int x, y;
	Cell* cell = movement.getField().getCell(targetX, targetY);
	Robot* target = cell ? cell->getRobot() : nullptr;
	if (!target || target == &robot || !movement.findRobotPosition(robot, x, y) ||
		std::abs(targetX - x) + std::abs(targetY - y) > radius ||
		!robot.consumeEnergy(energyCost))
		return false;
	target->takeDamage(damage);
	if (!movement.finishAttack(robot, *target))
		target->addStatus(std::make_unique<BurnStatus>(burnDuration, burnDamage,
			robot.getFaction() == Faction::Player));
	return true;
}

bool RangedAttackAbility::upgrade()
{
	if (damage > INT_MAX - GameConstants::Ability::DAMAGE_UPGRADE) return false;
	damage += GameConstants::Ability::DAMAGE_UPGRADE;
	return true;
}
