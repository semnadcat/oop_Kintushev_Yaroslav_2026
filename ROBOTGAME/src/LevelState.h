#pragma once
#include "EnemyAI.h"
#include "Difficulty.h"
#include "PlayerController.h"
#include "RobotFactory.h"
#include "RoundResult.h"
#include "VisibilityManager.h"

class LevelState
{
	friend class GameInitializer;
	friend class GameSave;

	std::mt19937 random;
	GameField field;
	MovementManager movement;
	PlayerController controller;
	EnemyAI enemyAI;
	VisibilityManager visibility;
	std::unique_ptr<Robot> player;
	std::vector<std::unique_ptr<Robot>> enemies;
	std::unique_ptr<RobotFactory> factory;
	std::size_t number;
	int enemyRank = 1;
	int view = 0;
	Difficulty rules;
	EventLog* log = nullptr;
	bool castUsed = false;
	void applyRandomStatus();
	int startX = 0, startY = 0;
	void removeFallen();

public:
	LevelState(int width, int height, std::size_t number, std::mt19937 random);
	LevelState(const LevelState&) = delete;
	LevelState& operator=(const LevelState&) = delete;
	void configure(Difficulty difficulty, EventLog* events);
	const Difficulty& difficulty() const { return rules; }
	bool usedAbility() const { return castUsed; }
	const GameField& getField() const;
	const Robot& getPlayer() const;
	const RobotFactory* getFactory() const;
	std::size_t getNumber() const;
	int getView() const;
	bool hasMoved() const;
	bool hasEnemies() const;
	const std::mt19937& randomState() const;
	void enter(std::unique_ptr<Robot> robot);
	std::unique_ptr<Robot> takePlayer();
	RoundResult apply(const Command& command);
};
