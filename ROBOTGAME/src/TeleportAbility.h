#pragma once
#include "Ability.h"
#include "Constants.h"

class TeleportAbility : public Ability
{
	friend class GameSave;
	int radius;
	int energyCost;

public:
	explicit TeleportAbility(int radius = GameConstants::Ability::TELEPORT_RADIUS, int energyCost = GameConstants::Ability::TELEPORT_ENERGY_COST);
	AbilityKind kind() const override;
	std::string getName() const override;
	bool needsTarget() const override;
	bool use(Robot& robot, MovementManager& movement, int x, int y) override;
	bool upgrade() override;
};
