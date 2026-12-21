#include "ItemPickupStatus.h"
#include "Robot.h"
#include "Components.h"
#include <algorithm>
#include <climits>
#include <utility>

ItemPickupStatus::ItemPickupStatus(ItemKind item) : item(item) {}
StatusKind ItemPickupStatus::kind() const { return StatusKind::ItemPickup; }
std::string ItemPickupStatus::describe() const { return "Item Pickup"; }
bool ItemPickupStatus::isExpired() const { return expired; }
void ItemPickupStatus::onTurnEnd(Robot& robot)
{
	if (expired) return;
	expired = true;
	if (Inventory* inventory = robot.getInventory())
		inventory->addItem(Components().item(item));
}
