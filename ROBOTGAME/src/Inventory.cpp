#include "Inventory.h"
#include <utility>

void Inventory::addItem(std::unique_ptr<Item> item)
{
	if (item) items.push_back(std::move(item));
}

bool Inventory::useItem(int index, Robot& robot)
{
	if (!getItem(index) || !items[index]->use(robot)) return false;
	items.erase(items.begin() + index);
	return true;
}

int Inventory::getItemCount() const { return static_cast<int>(items.size()); }
const Item* Inventory::getItem(int index) const
{
	return index >= 0 && index < getItemCount() ? items[index].get() : nullptr;
}
