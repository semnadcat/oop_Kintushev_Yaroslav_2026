#pragma once
#include "Ability.h"
#include "Constants.h"

class AreaAttackAbility : public Ability
{
	friend class GameSave;
	int radius;
	int damage;
	int energyCost;

public:
	explicit AreaAttackAbility(int radius = GameConstants::Ability::AREA_RADIUS, int damage = GameConstants::Ability::AREA_DAMAGE, int energyCost = GameConstants::Ability::AREA_ENERGY_COST);
	AbilityKind kind() const override;
	std::string getName() const override;
	bool needsTarget() const override;
	bool use(Robot& robot, MovementManager& movement, int x, int y) override;
	bool upgrade() override;
};
