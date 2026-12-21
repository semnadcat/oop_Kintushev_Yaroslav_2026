#pragma once
#include "Item.h"
#include <memory>
#include <vector>

class Inventory
{
	friend class GameSave;
	std::vector<std::unique_ptr<Item>> items;

public:
	void addItem(std::unique_ptr<Item> item);
	bool useItem(int index, Robot& robot);
	int getItemCount() const;
	const Item* getItem(int index) const;
};
