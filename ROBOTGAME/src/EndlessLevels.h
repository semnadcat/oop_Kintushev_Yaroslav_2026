#pragma once
#include "RandomLayout.h"
#include "LevelMode.h"

class EndlessLevels
{
	RandomLayout layout;
public:
	LevelMode mode() const { return LevelMode::Endless; }
	bool contains(std::size_t level) const { return level > 0; }
	LevelPlan make(std::size_t level, std::mt19937& random) const { return layout.make(level, random); }
};
