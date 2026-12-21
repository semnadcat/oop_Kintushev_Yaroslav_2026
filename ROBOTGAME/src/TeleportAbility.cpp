#include "TeleportAbility.h"
#include "MovementManager.h"
#include "Statuses.h"
#include <algorithm>
#include <cstdlib>

TeleportAbility::TeleportAbility(int radius, int energyCost)
	: radius(std::max(1, radius)),
	  energyCost(std::max(1, energyCost))
{
}

AbilityKind TeleportAbility::kind() const { return AbilityKind::Teleport; }
std::string TeleportAbility::getName() const { return "Teleportation"; }
bool TeleportAbility::needsTarget() const { return true; }

bool TeleportAbility::use(Robot& robot, MovementManager& movement, int targetX, int targetY)
{
	if (robot.getEnergy() < energyCost || !movement.teleport(robot, targetX, targetY, radius))
		return false;
	return robot.consumeEnergy(energyCost);
}

bool TeleportAbility::upgrade()
{
	if (energyCost == 1)
		return false;
	energyCost = std::max(1, energyCost - GameConstants::Ability::TELEPORT_ENERGY_REDUCTION);
	return true;
}
