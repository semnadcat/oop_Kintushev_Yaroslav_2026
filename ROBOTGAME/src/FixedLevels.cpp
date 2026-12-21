#include "FixedLevels.h"
#include "Constants.h"
#include "GameInitializer.h"
#include <fstream>
#include <stdexcept>

FixedLevels::FixedLevels(const std::filesystem::path& path)
{
	std::ifstream input(path);
	std::string header;
	int count;
	if (!(input >> header >> count) || header != "ROBOT_LEVELS_1" || count < 1 || count > 100)
		throw std::runtime_error("Invalid fixed-level file header");
	for (int index = 0; index < count; ++index)
	{
		LevelPlan plan;
		int width, height;
		if (!(input >> width >> height >> plan.enemyRank >> plan.factoryPeriod) ||
			width < GameConstants::Field::MIN_SIZE || width > GameConstants::Field::MAX_SIZE ||
			height < GameConstants::Field::MIN_SIZE || height > GameConstants::Field::MAX_SIZE)
			throw std::runtime_error("Invalid fixed-level dimensions");
		for (int y = 0; y < height; ++y)
		{
			std::string row;
			if (!(input >> row) || static_cast<int>(row.size()) != width)
				throw std::runtime_error("Invalid row in fixed-level file");
			plan.rows.push_back(std::move(row));
		}
		GameInitializer().validate(plan);
		plans.push_back(std::move(plan));
	}
	if (input >> header) throw std::runtime_error("Unexpected data after fixed levels");
}

bool FixedLevels::contains(std::size_t level) const { return level > 0 && level <= plans.size(); }
LevelPlan FixedLevels::make(std::size_t level, std::mt19937&) const { return plans.at(level - 1); }
