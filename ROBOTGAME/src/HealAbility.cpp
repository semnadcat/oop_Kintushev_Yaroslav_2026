#include "HealAbility.h"
#include "MovementManager.h"
#include "Statuses.h"
#include <algorithm>
#include <climits>
#include <cstdlib>

HealAbility::HealAbility(int healAmount, int energyCost)
	: healAmount(std::max(1, healAmount)),
	  energyCost(std::max(1, energyCost))
{
}

AbilityKind HealAbility::kind() const { return AbilityKind::Heal; }
std::string HealAbility::getName() const { return "Healing"; }
bool HealAbility::needsTarget() const { return false; }

bool HealAbility::use(Robot& robot, MovementManager&, int, int)
{
	if (!robot.consumeEnergy(energyCost))
		return false;
	const int excess = healAmount - (robot.getMaxHealth() - robot.getHealth());
	robot.heal(healAmount);
	if (excess > 0)
		robot.addStatus(std::make_unique<ShieldStatus>(excess));
	return true;
}

bool HealAbility::upgrade()
{
	if (healAmount > INT_MAX - GameConstants::Ability::HEAL_UPGRADE) return false;
	healAmount += GameConstants::Ability::HEAL_UPGRADE;
	return true;
}
