#pragma once
#include "RandomLayout.h"
#include "LevelMode.h"

template<std::size_t Count>
class RandomLevels
{
	static_assert(Count > 0, "A finite game needs at least one level");
	RandomLayout layout;
public:
	LevelMode mode() const { return LevelMode::Random; }
	bool contains(std::size_t level) const { return level > 0 && level <= Count; }
	LevelPlan make(std::size_t level, std::mt19937& random) const { return layout.make(level, random); }
};
