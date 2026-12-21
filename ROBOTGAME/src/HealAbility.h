#pragma once
#include "Ability.h"
#include "Constants.h"

class HealAbility : public Ability
{
	friend class GameSave;
	int healAmount;
	int energyCost;

public:
	explicit HealAbility(int healAmount = GameConstants::Ability::HEAL_AMOUNT, int energyCost = GameConstants::Ability::HEAL_ENERGY_COST);
	AbilityKind kind() const override;
	std::string getName() const override;
	bool needsTarget() const override;
	bool use(Robot& robot, MovementManager& movement, int x, int y) override;
	bool upgrade() override;
};
