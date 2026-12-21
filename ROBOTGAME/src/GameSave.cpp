#include "GameSave.h"
#include "AreaAttackAbility.h"
#include "RangedAttackAbility.h"
#include "HealAbility.h"
#include "TeleportAbility.h"
#include "Statuses.h"
#include "HealthItem.h"
#include "EnergyItem.h"
#include "AttackBoostItem.h"
#include <climits>
#include <fstream>
#include <iomanip>
#include <limits>
#include <stdexcept>
#include <utility>

void GameSave::writeAbility(std::ostream& out, const Ability& ability) const
{
	out << static_cast<int>(ability.kind());
	switch (ability.kind())
	{
		case AbilityKind::Area:
		{
			const auto& a = static_cast<const AreaAttackAbility&>(ability);
			out << ' ' << a.radius << ' ' << a.damage << ' ' << a.energyCost;
			break;
		}
		case AbilityKind::Ranged:
		{
			const auto& a = static_cast<const RangedAttackAbility&>(ability);
			out << ' ' << a.radius << ' ' << a.damage << ' ' << a.energyCost
				<< ' ' << a.burnDuration << ' ' << a.burnDamage;
			break;
		}
		case AbilityKind::Heal:
		{
			const auto& a = static_cast<const HealAbility&>(ability);
			out << ' ' << a.healAmount << ' ' << a.energyCost;
			break;
		}
		case AbilityKind::Teleport:
		{
			const auto& a = static_cast<const TeleportAbility&>(ability);
			out << ' ' << a.radius << ' ' << a.energyCost;
			break;
		}
	}
	out << '\n';
}

std::unique_ptr<Ability> GameSave::readAbility(const SaveReader& reader) const
{
	const auto kind = static_cast<AbilityKind>(reader.value(0, 3, "Invalid ability kind"));
	const int primary = reader.value(1, INT_MAX, "Invalid ability parameter");
	const int secondary = reader.value(1, INT_MAX, "Invalid ability parameter");
	switch (kind)
	{
		case AbilityKind::Area: return std::make_unique<AreaAttackAbility>(primary, secondary,
			reader.value(1, INT_MAX, "Invalid energy cost"));
		case AbilityKind::Ranged:
		{
			const int cost = reader.value(1, INT_MAX, "Invalid energy cost");
			const int duration = reader.value(1, INT_MAX, "Invalid burn duration");
			const int damage = reader.value(1, INT_MAX, "Invalid burn damage");
			return std::make_unique<RangedAttackAbility>(primary, secondary, cost, duration, damage);
		}
		case AbilityKind::Heal: return std::make_unique<HealAbility>(primary, secondary);
		case AbilityKind::Teleport: return std::make_unique<TeleportAbility>(primary, secondary);
	}
	throw std::runtime_error("Invalid ability");
}

void GameSave::writeStatus(std::ostream& out, const Status& status) const
{
	out << static_cast<int>(status.kind());
	switch (status.kind())
	{
		case StatusKind::Slow: out << ' ' << static_cast<const SlowStatus&>(status).duration; break;
		case StatusKind::Overload: break;
		case StatusKind::Burn:
		{
			const auto& s = static_cast<const BurnStatus&>(status);
			out << ' ' << s.duration << ' ' << s.damage << ' ' << s.playerSource; break;
		}
		case StatusKind::Shield: out << ' ' << static_cast<const ShieldStatus&>(status).strength; break;
		case StatusKind::AttackBoost:
		{
			const auto& s = static_cast<const AttackBoostStatus&>(status);
			out << ' ' << s.bonus << ' ' << s.duration; break;
		}
		case StatusKind::ItemPickup:
			out << ' ' << static_cast<int>(static_cast<const ItemPickupStatus&>(status).item); break;
	}
	out << '\n';
}

std::unique_ptr<Status> GameSave::readStatus(const SaveReader& reader) const
{
	switch (static_cast<StatusKind>(reader.value(0, 5, "Invalid status kind")))
	{
		case StatusKind::Slow: return std::make_unique<SlowStatus>(reader.value(1, INT_MAX, "Invalid slow duration"));
		case StatusKind::Overload: return std::make_unique<OverloadStatus>();
		case StatusKind::Burn:
		{
			const int duration = reader.value(1, INT_MAX, "Invalid burn duration");
			const int damage = reader.value(1, INT_MAX, "Invalid burn damage");
			return std::make_unique<BurnStatus>(duration, damage, reader.value(0, 1, "Invalid burn source") != 0);
		}
		case StatusKind::Shield: return std::make_unique<ShieldStatus>(reader.value(1, INT_MAX, "Invalid shield"));
		case StatusKind::AttackBoost:
		{
			const int bonus = reader.value(1, INT_MAX, "Invalid attack bonus");
			return std::make_unique<AttackBoostStatus>(bonus, reader.value(1, INT_MAX, "Invalid boost duration"));
		}
		case StatusKind::ItemPickup: return std::make_unique<ItemPickupStatus>(
			static_cast<ItemKind>(reader.value(0, 2, "Invalid pickup kind")));
	}
	throw std::runtime_error("Invalid status");
}

void GameSave::writeItem(std::ostream& out, const Item& item) const
{
	out << static_cast<int>(item.kind());
	switch (item.kind())
	{
		case ItemKind::Health: out << ' ' << static_cast<const HealthItem&>(item).healingAmount; break;
		case ItemKind::Energy: out << ' ' << static_cast<const EnergyItem&>(item).energyAmount; break;
		case ItemKind::AttackBoost:
		{
			const auto& boost = static_cast<const AttackBoostItem&>(item);
			out << ' ' << boost.bonus << ' ' << boost.duration; break;
		}
	}
	out << '\n';
}

std::unique_ptr<Item> GameSave::readItem(const SaveReader& reader) const
{
	const auto kind = static_cast<ItemKind>(reader.value(0, 2, "Invalid item kind"));
	const int amount = reader.value(1, INT_MAX, "Invalid item parameter");
	switch (kind)
	{
		case ItemKind::Health: return std::make_unique<HealthItem>(amount);
		case ItemKind::Energy: return std::make_unique<EnergyItem>(amount);
		case ItemKind::AttackBoost: return std::make_unique<AttackBoostItem>(
			amount, reader.value(1, INT_MAX, "Invalid item duration"));
	}
	throw std::runtime_error("Invalid item");
}

void GameSave::writeRobot(std::ostream& out, const LevelState& state, const Robot& robot) const
{
	int x, y;
	if (!state.movement.findRobotPosition(robot, x, y)) throw std::logic_error("Robot is missing from field");
	out << x << ' ' << y << ' ' << std::quoted(robot.name) << ' ' << robot.health << ' '
		<< robot.maxHealth << ' ' << robot.attackPower << ' ' << robot.speed << ' '
		<< robot.visibility << ' ' << robot.energy << ' ' << robot.maxEnergy << ' '
		<< robot.experience << ' ' << robot.experienceToNextRank << ' ' << robot.rank << ' '
		<< robot.pendingUpgrades << '\n';
	out << robot.abilities.size() << '\n';
	for (const auto& ability : robot.abilities) writeAbility(out, *ability);
	out << robot.statuses.size() << '\n';
	for (const auto& status : robot.statuses) writeStatus(out, *status);
	out << (robot.inventory ? robot.inventory->items.size() : 0) << '\n';
	if (robot.inventory)
		for (const auto& item : robot.inventory->items) writeItem(out, *item);
}

std::unique_ptr<Robot> GameSave::readRobot(const SaveReader& reader, LevelState& state, Faction faction) const
{
	const int x = reader.value(0, state.field.getWidth() - 1, "Invalid robot X");
	const int y = reader.value(0, state.field.getHeight() - 1, "Invalid robot Y");
	std::string name;
	reader.require(static_cast<bool>(reader.stream() >> std::quoted(name)) &&
		!name.empty() && name.size() <= 64 && name.find_first_of("\r\n") == std::string::npos, "Invalid robot name");
	const int health = reader.value(1, INT_MAX, "Invalid health");
	const int maxHealth = reader.value(health, INT_MAX, "Invalid maximum health");
	const int attack = reader.value(1, INT_MAX, "Invalid attack");
	const int speed = reader.value(1, INT_MAX, "Invalid speed");
	const int vision = reader.value(1, INT_MAX, "Invalid visibility");
	const int energy = reader.value(0, INT_MAX, "Invalid energy");
	const int maximum = reader.value(energy > 0 ? energy : 1, INT_MAX, "Invalid maximum energy");
	const int experience = reader.value(0, INT_MAX - 1, "Invalid experience");
	const int threshold = reader.value(experience + 1, INT_MAX, "Invalid rank threshold");
	const int rank = reader.value(1, INT_MAX, "Invalid rank");
	const bool isPlayer = faction == Faction::Player;
	const int pending = reader.value(0, isPlayer ? rank - 1 : 0, "Invalid rank rewards");
	auto robot = std::make_unique<Robot>(name, faction, maxHealth, attack, speed, vision, maximum, threshold);
	robot->health = health;
	robot->energy = energy;
	robot->experience = experience;
	robot->rank = rank;
	robot->pendingUpgrades = pending;
	const int abilityCount = reader.value(1, isPlayer ? 4 : 1, "Invalid ability count");
	for (int index = 0; index < abilityCount; ++index)
	{
		auto ability = readAbility(reader);
		const auto kind = ability->kind();
		reader.require(isPlayer || kind == AbilityKind::Heal || kind == AbilityKind::Teleport, "Invalid enemy ability");
		reader.require(robot->addAbility(std::move(ability)), "Duplicate ability");
	}
	const int statusCount = reader.value(0, INT_MAX, "Invalid robot status count");
	for (int index = 0; index < statusCount; ++index)
	{
		robot->addStatus(readStatus(reader));
		reader.require(robot->statuses.size() == static_cast<std::size_t>(index) + 1, "Duplicate mergeable status");
	}
	const int itemCount = reader.value(0, isPlayer ? INT_MAX : 0, "Invalid inventory size");
	for (int index = 0; index < itemCount; ++index) robot->inventory->addItem(readItem(reader));
	reader.require(state.movement.placeRobot(*robot, x, y), "Invalid robot placement");
	return robot;
}

void GameSave::save(const std::filesystem::path& path, const GameSession& session) const
{
	const LevelState& state = session.state();
	auto temporary = path;
	temporary += ".tmp";
	try
	{
		std::ofstream out(temporary, std::ios::trunc);
		if (!out) throw std::runtime_error("Cannot open save file for writing");
		out << "ROBOT_SAVE_2\n" << static_cast<int>(session.mode()) << ' ' << state.number << ' '
			<< state.field.getWidth() << ' ' << state.field.getHeight() << ' ' << state.enemyRank << ' '
			<< state.view << ' ' << state.controller.hasMoved() << '\n'
			<< state.rules.level() << ' ' << state.rules.mask() << ' ' << state.castUsed << '\n' << state.random << '\n';
		out << static_cast<bool>(state.factory) << '\n';
		if (state.factory)
			out << state.factory->x << ' ' << state.factory->y << ' '
				<< state.factory->productionPeriod << ' ' << state.factory->turnsPassed << '\n';
		for (int y = 0; y < state.field.getHeight(); ++y)
			for (int x = 0; x < state.field.getWidth(); ++x)
			{
				const ::Cell& cell = *state.field.getCell(x, y);
				out << cell.isPassable() << ' ' << cell.isFactory() << ' ' << cell.isDiscovered()
					<< ' ' << cell.getMovementCost() << ' ' << cell.statuses.size() << '\n';
				for (const auto& status : cell.statuses) writeStatus(out, *status);
			}
		writeRobot(out, state, *state.player);
		out << state.enemies.size() << '\n';
		for (const auto& enemy : state.enemies) writeRobot(out, state, *enemy);
		out << "END\n";
		out.close();
		if (!out) throw std::runtime_error("Error writing save file");
		std::filesystem::rename(temporary, path);
	}
	catch (...)
	{
		std::error_code ignored;
		std::filesystem::remove(temporary, ignored);
		throw;
	}
}

std::unique_ptr<LevelState> GameSave::load(const std::filesystem::path& path, LevelMode& mode) const
{
	std::error_code error;
	const auto size = std::filesystem::file_size(path, error);
	if (error) throw std::runtime_error("Save unavailable: " + error.message());
	if (size > 8 * 1024 * 1024) throw std::runtime_error("Save too large");
	std::ifstream input(path);
	const SaveReader reader(input);
	std::string marker;
	reader.require(static_cast<bool>(input >> marker) && (marker == "ROBOT_SAVE_1" || marker == "ROBOT_SAVE_2"), "Invalid save header");
	const auto loadedMode = static_cast<LevelMode>(reader.value(1, 3, "Invalid level mode"));
	const auto number = reader.value(1ULL, std::numeric_limits<unsigned long long>::max(), "Invalid level number");
	reader.require(number <= std::numeric_limits<std::size_t>::max(), "Level number is too large");
	using namespace GameConstants;
	const int width = reader.value(Field::MIN_SIZE, Field::MAX_SIZE, "Invalid field width");
	const int height = reader.value(Field::MIN_SIZE, Field::MAX_SIZE, "Invalid field height");
	const int rank = reader.value(1, INT_MAX, "Invalid level rank");
	const int view = reader.value(0, Visualization::MAX_MODE, "Invalid render mode");
	const bool moved = reader.value(0, 1, "Invalid move flag") != 0;
	Difficulty difficulty;
	bool used = false;
	if (marker == "ROBOT_SAVE_2")
	{
		const int grade = reader.value(0, 3, "Invalid difficulty");
		const int flags = reader.value(0, 15, "Invalid modifiers");
		difficulty = Difficulty(grade, flags);
		used = reader.value(0, 1, "Invalid ability flag") != 0;
	}
	std::mt19937 random;
	reader.require(static_cast<bool>(input >> random), "Invalid random generator state");
	auto state = std::make_unique<LevelState>(width, height, static_cast<std::size_t>(number), random);
	state->enemyRank = rank;
	state->rules = difficulty;
	state->castUsed = used;
	state->view = view;
	state->controller.restoreMovement(moved);
	if (reader.value(0, 1, "Invalid factory flag"))
	{
		const int x = reader.value(0, width - 2, "Invalid factory X");
		const int y = reader.value(0, height - 2, "Invalid factory Y");
		const int period = reader.value(1, INT_MAX, "Invalid factory period");
		state->factory = std::make_unique<RobotFactory>(x, y, period);
		state->factory->turnsPassed = reader.value(0, period - 1, "Invalid factory counter");
	}
	for (int y = 0; y < height; ++y)
		for (int x = 0; x < width; ++x)
		{
			::Cell& cell = *state->field.getCell(x, y);
			const bool passable = reader.value(0, 1, "Invalid passability") != 0;
			const bool factory = reader.value(0, 1, "Invalid factory cell flag") != 0;
			const bool known = reader.value(0, 1, "Invalid discovery flag") != 0;
			const int cost = reader.value(1, GameConstants::Cell::HIGH_MOVEMENT_COST, "Invalid movement cost");
			const int count = reader.value(0, passable ? GameConstants::Cell::MAX_STATUSES : 0, "Invalid cell status count");
			const auto* found = state->factory.get();
			const bool inFactory = found && x >= found->x && x <= found->x + 1 && y >= found->y && y <= found->y + 1;
			reader.require(factory == inFactory && !(factory && passable), "Inconsistent factory footprint");
			cell.setPassable(passable);
			cell.setFactory(factory);
			cell.setDiscovered(known);
			cell.setMovementCost(cost);
			for (int index = 0; index < count; ++index) cell.addStatus(readStatus(reader));
		}
	state->player = readRobot(reader, *state, Faction::Player);
	const int enemyCount = reader.value(1, width * height - 1, "Invalid number of enemies");
	for (int index = 0; index < enemyCount; ++index)
		state->enemies.push_back(readRobot(reader, *state, Faction::Enemy));
	reader.require(static_cast<bool>(input >> marker) && marker == "END", "Missing end of save");
	input >> std::ws;
	reader.require(input.eof(), "Unexpected data after save");
	state->visibility.update(*state->player);
	mode = loadedMode;
	return state;
}
