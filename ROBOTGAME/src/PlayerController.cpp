#include "PlayerController.h"

PlayerController::PlayerController(MovementManager& movement) : movement(movement) {}

bool PlayerController::execute(Robot& player, const Command& command)
{
	switch (command.action)
	{
		case Action::Ability: return player.useAbility(command.index - 1, movement, command.x, command.y);
		case Action::Item: return player.getInventory()->useItem(command.index - 1, player);
		case Action::Learn:
			return command.index >= 1 && command.index <= 4 &&
				player.learnAbility(static_cast<AbilityKind>(command.index - 1));
		case Action::Upgrade: return player.upgradeAbility(command.index - 1);
		case Action::North: case Action::South: case Action::West: case Action::East: break;
		default: return false;
	}
	int x, y;
	if (moved || !movement.findRobotPosition(player, x, y)) return false;
	x += (command.action == Action::East) - (command.action == Action::West);
	y += (command.action == Action::South) - (command.action == Action::North);
	moved = movement.moveRobot(player, x, y);
	return moved;
}

void PlayerController::reset() { moved = false; }
bool PlayerController::hasMoved() const { return moved; }
void PlayerController::restoreMovement(bool value) { moved = value; }
