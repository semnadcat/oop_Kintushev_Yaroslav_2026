#pragma once
#include <string>
#include <vector>

struct LevelPlan
{
	std::vector<std::string> rows;
	int enemyRank = 1;
	int factoryPeriod = 0;
};
