#pragma once
#include "LevelPlan.h"
#include <cstddef>
#include <random>

class RandomLayout
{
public:
	LevelPlan make(std::size_t level, std::mt19937& random) const;
};
