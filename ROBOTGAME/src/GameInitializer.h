#pragma once
#include "LevelPlan.h"
#include "LevelState.h"

class GameInitializer
{
public:
	void validate(const LevelPlan& plan) const;
	std::unique_ptr<Robot> createPlayer(AbilityKind ability) const;
	std::unique_ptr<LevelState> build(const LevelPlan& plan, std::size_t number, std::mt19937 random) const;
};
