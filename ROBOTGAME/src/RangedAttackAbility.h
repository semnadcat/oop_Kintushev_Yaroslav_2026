#pragma once
#include "Ability.h"
#include "Constants.h"

class RangedAttackAbility : public Ability
{
	friend class GameSave;
	int radius;
	int damage;
	int energyCost;
	int burnDuration;
	int burnDamage;

public:
	explicit RangedAttackAbility(int radius = GameConstants::Ability::RANGED_RADIUS, int damage = GameConstants::Ability::RANGED_DAMAGE, int energyCost = GameConstants::Ability::RANGED_ENERGY_COST, int burnDuration = GameConstants::Ability::RANGED_BURN_DURATION, int burnDamage = GameConstants::Ability::RANGED_BURN_DAMAGE);
	AbilityKind kind() const override;
	std::string getName() const override;
	bool needsTarget() const override;
	bool use(Robot& robot, MovementManager& movement, int x, int y) override;
	bool upgrade() override;
};
