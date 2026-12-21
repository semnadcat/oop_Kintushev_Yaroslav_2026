#pragma once
#include "GameInitializer.h"
#include "GameSession.h"
#include <limits>
#include <utility>

template<class LevelSource>
class Game : public GameSession
{
	LevelSource source;
	EventLog* log = nullptr;
	GameInitializer initializer;
	std::unique_ptr<LevelState> level;

	std::unique_ptr<LevelState> build(std::size_t number, std::mt19937 random, Difficulty rules)
	{
		LevelPlan plan = source.make(number, random);
		plan.enemyRank = rules.enemyRank(plan.enemyRank);
		auto result = initializer.build(plan, number, std::move(random));
		result->configure(rules, log);
		return result;
	}

public:
	explicit Game(LevelSource source = {}) : source(std::move(source)) {}
	LevelMode mode() const override { return source.mode(); }
	const LevelState& state() const override { return *level; }

	void attach(EventLog& events) override
	{
		log = &events;
		if (level) level->configure(level->difficulty(), log);
	}

	void start(AbilityKind ability, std::mt19937 random, int grade = 0) override
	{
		const auto rules = Difficulty::draw(grade, random);
		auto initial = build(1, std::move(random), rules);
		initial->enter(initializer.createPlayer(ability));
		level = std::move(initial);
	}

	bool restore(std::unique_ptr<LevelState> state) override
	{
		if (!state || !source.contains(state->getNumber())) return false;
		state->configure(state->difficulty(), log);
		level = std::move(state);
		return true;
	}

	RoundResult dispatch(const Command& command) override
	{
		const RoundResult result = level->apply(command);
		if (result != RoundResult::NextLevel) return result;
		// Each enemy is available only in the current level. A pending reward stays with the player.
		if (level->getNumber() == std::numeric_limits<std::size_t>::max() ||
			!source.contains(level->getNumber() + 1)) return RoundResult::Won;
		auto next = build(level->getNumber() + 1, level->randomState(), level->difficulty());
		auto player = level->takePlayer();
		player->resetForNextLevel(level->difficulty().has(Difficulty::KeepStatuses));
		next->enter(std::move(player));
		level = std::move(next);
		if (log) log->write(Channel::Game, "Next level ", level->getNumber());
		return RoundResult::NextLevel;
	}
};
