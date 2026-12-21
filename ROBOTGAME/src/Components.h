#pragma once
#include "Ability.h"
#include "Item.h"
#include "Status.h"
#include <memory>
#include <random>

class Components
{
public:
	std::unique_ptr<Ability> ability(AbilityKind kind) const;
	std::unique_ptr<Ability> enemyAbility(std::mt19937& random) const;
	std::unique_ptr<Item> item(ItemKind kind) const;
	std::unique_ptr<Status> cellStatus(std::mt19937& random) const;
};
