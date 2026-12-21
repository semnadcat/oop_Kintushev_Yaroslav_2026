#pragma once
#include "Command.h"
#include "MovementManager.h"

class PlayerController
{
	MovementManager& movement;
	bool moved = false;

public:
	explicit PlayerController(MovementManager& movement);
	bool execute(Robot& player, const Command& command);
	void reset();
	bool hasMoved() const;
	void restoreMovement(bool value);
};
