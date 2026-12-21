#include "Components.h"
#include "AreaAttackAbility.h"
#include "RangedAttackAbility.h"
#include "HealAbility.h"
#include "TeleportAbility.h"
#include "HealthItem.h"
#include "EnergyItem.h"
#include "AttackBoostItem.h"
#include "Statuses.h"
#include <stdexcept>

std::unique_ptr<Ability> Components::ability(AbilityKind kind) const
{
	switch (kind)
	{
		case AbilityKind::Area: return std::make_unique<AreaAttackAbility>();
		case AbilityKind::Ranged: return std::make_unique<RangedAttackAbility>();
		case AbilityKind::Heal: return std::make_unique<HealAbility>();
		case AbilityKind::Teleport: return std::make_unique<TeleportAbility>();
	}
	throw std::invalid_argument("Unknown ability");
}

std::unique_ptr<Ability> Components::enemyAbility(std::mt19937& random) const
{
	return ability(std::uniform_int_distribution<int>(0, 1)(random) == 0
		? AbilityKind::Heal : AbilityKind::Teleport);
}

std::unique_ptr<Item> Components::item(ItemKind kind) const
{
	switch (kind)
	{
		case ItemKind::Health: return std::make_unique<HealthItem>();
		case ItemKind::Energy: return std::make_unique<EnergyItem>();
		case ItemKind::AttackBoost: return std::make_unique<AttackBoostItem>();
	}
	throw std::invalid_argument("Unknown item");
}

std::unique_ptr<Status> Components::cellStatus(std::mt19937& random) const
{
	using namespace GameConstants;
	switch (std::uniform_int_distribution<int>(0, Generation::STATUS_TYPE_COUNT - 1)(random))
	{
		case 0: return std::make_unique<SlowStatus>();
		case 1: return std::make_unique<OverloadStatus>();
		case 2: return std::make_unique<BurnStatus>(GameConstants::Status::BURN_DURATION, GameConstants::Status::BURN_DAMAGE);
		case 3: return std::make_unique<ShieldStatus>(GameConstants::Status::SHIELD_STRENGTH);
		default: return std::make_unique<ItemPickupStatus>(
			static_cast<ItemKind>(std::uniform_int_distribution<int>(0, GameConstants::Item::TYPE_COUNT - 1)(random)));
	}
}
