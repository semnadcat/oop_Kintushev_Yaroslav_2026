#include "GameInitializer.h"
#include "Components.h"
#include "Statuses.h"
#include <algorithm>
#include <queue>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

void GameInitializer::validate(const LevelPlan& plan) const
{
	using namespace GameConstants;
	const int height = static_cast<int>(plan.rows.size());
	const int width = height == 0 ? 0 : static_cast<int>(plan.rows.front().size());
	if (width < Field::MIN_SIZE || width > Field::MAX_SIZE || height < Field::MIN_SIZE ||
		height > Field::MAX_SIZE || plan.enemyRank < 1 || plan.factoryPeriod < 0)
		throw std::runtime_error("Invalid level parameters");
	int players = 0, enemies = 0, factoryCells = 0;
	std::pair<int, int> start{}, factory{};
	for (int y = 0; y < height; ++y)
	{
		if (static_cast<int>(plan.rows[y].size()) != width)
			throw std::runtime_error("Inconsistent level row width");
		for (int x = 0; x < width; ++x)
		{
			const char cell = plan.rows[y][x];
			if (std::string_view(".#23PEFsobhi!@").find(cell) == std::string_view::npos)
				throw std::runtime_error("Unknown level cell");
			if (cell == 'P') { ++players; start = {x, y}; }
			if (cell == 'E') ++enemies;
			if (cell == 'F' && factoryCells++ == 0) factory = {x, y};
		}
	}
	if (players != 1 || enemies == 0 || (factoryCells != 0 && factoryCells != 4) ||
		(factoryCells == 0) != (plan.factoryPeriod == 0))
		throw std::runtime_error("Invalid number of players, enemies or factory cells");
	const auto [fx, fy] = factory;
	if (factoryCells && (fx + 1 >= width || fy + 1 >= height ||
		plan.rows[fy][fx + 1] != 'F' || plan.rows[fy + 1][fx] != 'F' ||
		plan.rows[fy + 1][fx + 1] != 'F'))
		throw std::runtime_error("Factory must occupy a 2 by 2 square");

	std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
	std::queue<std::pair<int, int>> frontier;
	frontier.push(start);
	visited[start.second][start.first] = true;
	const int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
	while (!frontier.empty())
	{
		const auto [x, y] = frontier.front();
		frontier.pop();
		for (const auto& direction : directions)
		{
			const int nx = x + direction[0], ny = y + direction[1];
			if (nx < 0 || nx >= width || ny < 0 || ny >= height || visited[ny][nx]) continue;
			const char cell = plan.rows[ny][nx];
			if (cell == '#' || cell == 'F') continue;
			if (cell == 'E') --enemies;
			visited[ny][nx] = true;
			frontier.emplace(nx, ny);
		}
	}
	if (enemies != 0) throw std::runtime_error("Unreachable enemy location");
}

std::unique_ptr<Robot> GameInitializer::createPlayer(AbilityKind ability) const
{
	using namespace GameConstants::Player;
	auto player = std::make_unique<Robot>("Player", Faction::Player, MAX_HEALTH,
		ATTACK_POWER, SPEED, VISIBILITY, MAX_ENERGY, EXPERIENCE_TO_NEXT_RANK);
	player->addAbility(Components().ability(ability));
	return player;
}

std::unique_ptr<LevelState> GameInitializer::build(const LevelPlan& plan, std::size_t number, std::mt19937 random) const
{
	validate(plan);
	using namespace GameConstants;
	auto state = std::make_unique<LevelState>(static_cast<int>(plan.rows.front().size()),
		static_cast<int>(plan.rows.size()), number, std::move(random));
	state->enemyRank = plan.enemyRank;
	Components components;
	for (int y = 0; y < state->field.getHeight(); ++y)
		for (int x = 0; x < state->field.getWidth(); ++x)
		{
			::Cell& cell = *state->field.getCell(x, y);
			switch (plan.rows[y][x])
			{
				case '#': cell.setPassable(false); break;
				case '2': cell.setMovementCost(GameConstants::Cell::MEDIUM_MOVEMENT_COST); break;
				case '3': cell.setMovementCost(GameConstants::Cell::HIGH_MOVEMENT_COST); break;
				case 'F':
					cell.setFactory(true);
					if (!state->factory) state->factory = std::make_unique<RobotFactory>(x, y, plan.factoryPeriod);
					break;
				case 'P': state->startX = x; state->startY = y; break;
				case 'E':
				{
					auto enemy = std::make_unique<Robot>("Enemy", Faction::Enemy, Enemy::MAX_HEALTH,
						Enemy::ATTACK_POWER, Enemy::SPEED, Enemy::VISIBILITY,
						Enemy::MAX_ENERGY, Enemy::EXPERIENCE_TO_NEXT_RANK);
					enemy->setEnemyRank(plan.enemyRank);
					enemy->addAbility(components.enemyAbility(state->random));
					state->movement.placeRobot(*enemy, x, y);
					state->enemies.push_back(std::move(enemy));
					break;
				}
				case 's': cell.addStatus(std::make_unique<SlowStatus>()); break;
				case 'o': cell.addStatus(std::make_unique<OverloadStatus>()); break;
				case 'b': cell.addStatus(std::make_unique<BurnStatus>(GameConstants::Status::BURN_DURATION, GameConstants::Status::BURN_DAMAGE)); break;
				case 'h': cell.addStatus(std::make_unique<ShieldStatus>(GameConstants::Status::SHIELD_STRENGTH)); break;
				case 'i': cell.addStatus(std::make_unique<ItemPickupStatus>(ItemKind::Energy)); break;
				case '@':
					cell.addStatus(components.cellStatus(state->random));
					[[fallthrough]];
				case '!': cell.addStatus(components.cellStatus(state->random)); break;
			}
		}
	return state;
}
