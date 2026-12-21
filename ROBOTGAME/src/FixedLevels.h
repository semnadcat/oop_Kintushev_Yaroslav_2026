#pragma once
#include "LevelMode.h"
#include "LevelPlan.h"
#include <cstddef>
#include <filesystem>
#include <random>

class FixedLevels
{
	std::vector<LevelPlan> plans;

public:
	explicit FixedLevels(const std::filesystem::path& path);
	LevelMode mode() const { return LevelMode::Fixed; }
	bool contains(std::size_t level) const;
	LevelPlan make(std::size_t level, std::mt19937&) const;
};
