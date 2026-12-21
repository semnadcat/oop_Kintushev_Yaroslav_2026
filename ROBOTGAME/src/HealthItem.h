#ifndef HEALTH_ITEM_H
#define HEALTH_ITEM_H
#include "Item.h"
#include "Constants.h"
class HealthItem : public Item
{
private:
	friend class GameSave;
    int healingAmount;
public:
	ItemKind kind() const override;
    explicit HealthItem(int healingAmount = GameConstants::Item::HEALTH_RESTORE);
    std::string getName() const override;
    bool use(Robot& robot) override;
};
#endif