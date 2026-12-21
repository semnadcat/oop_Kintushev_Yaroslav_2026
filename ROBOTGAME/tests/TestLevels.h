#pragma once
#include "LevelMode.h"
#include "LevelPlan.h"
#include <random>

class TestLevels
{
public:
	LevelMode mode() const { return LevelMode::Fixed; }
	bool contains(std::size_t n) const { return n >= 1 && n <= 2; }
	LevelPlan make(std::size_t, std::mt19937&) const
	{
		return {{"PE...", ".....", ".....", ".....", "....."}, 1, 0};
	}
};
