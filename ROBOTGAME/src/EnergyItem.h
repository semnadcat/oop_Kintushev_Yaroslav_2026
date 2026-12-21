#ifndef ENERGY_ITEM_H
#define ENERGY_ITEM_H
#include "Item.h"
#include "Constants.h"
class EnergyItem : public Item
{
private:
	friend class GameSave;
    int energyAmount;
public:
	ItemKind kind() const override;
    explicit EnergyItem(int energyAmount = GameConstants::Item::ENERGY_RESTORE);
    std::string getName() const override;
    bool use(Robot& robot) override;
};
#endif