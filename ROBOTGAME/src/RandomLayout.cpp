#include "RandomLayout.h"
#include "Constants.h"
#include <algorithm>
#include <climits>
#include <utility>
#include <vector>

LevelPlan RandomLayout::make(std::size_t level, std::mt19937& random) const
{
	using namespace GameConstants;
	const int width = Field::DEFAULT_WIDTH, height = Field::DEFAULT_HEIGHT + 2;
	LevelPlan plan;
	plan.rows.assign(height, std::string(width, '.'));
	plan.enemyRank = static_cast<int>(std::min(level, static_cast<std::size_t>(INT_MAX)));
	plan.factoryPeriod = Factory::PRODUCTION_PERIOD;
	auto& rows = plan.rows;
	std::uniform_int_distribution<int> percent(0, 99);
	for (int y = 0; y < height; ++y)
		for (int x = 0; x < width; ++x)
		{
			const int value = percent(random);
			if (x > 0 && y > 0 && x < width - 1 && y < height - 1 &&
				x % 2 == 0 && y % 2 == 0 && value < 60) rows[y][x] = '#';
			else if (value < 10) rows[y][x] = '3';
			else if (value < 25) rows[y][x] = '2';
		}
	for (int y = 2; y <= 3; ++y)
		for (int x = width - 2; x < width; ++x) rows[y][x] = 'F';
	rows[1][1] = 'P';
	rows[1][width - 2] = 'E';
	rows[height - 2][width - 2] = 'E';
	rows[height - 2][1] = 'E';
	std::vector<std::pair<int, int>> candidates;
	for (int y = 0; y < height; ++y)
		for (int x = 0; x < width; ++x)
			if (rows[y][x] == '.') candidates.emplace_back(x, y);
	std::shuffle(candidates.begin(), candidates.end(), random);
	const std::size_t statusCells = std::min(candidates.size(), 8 + 4 * std::min<std::size_t>(level, 25));
	for (std::size_t index = 0; index < statusCells; ++index)
	{
		const auto [x, y] = candidates[index];
		rows[y][x] = percent(random) < 25 ? '@' : '!';
	}
	return plan;
}
