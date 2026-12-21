#pragma once
#include "LevelMode.h"
#include "LevelState.h"

class GameSession
{
public:
	virtual ~GameSession() = default;
	virtual void attach(EventLog& log) = 0;
	virtual LevelMode mode() const = 0;
	virtual void start(AbilityKind ability, std::mt19937 random, int grade = 0) = 0;
	virtual bool restore(std::unique_ptr<LevelState> state) = 0;
	virtual const LevelState& state() const = 0;
	virtual RoundResult dispatch(const Command& command) = 0;
};
