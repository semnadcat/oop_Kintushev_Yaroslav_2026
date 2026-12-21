#ifndef ATTACK_BOOST_ITEM_H
#define ATTACK_BOOST_ITEM_H
#include "Item.h"
#include "Constants.h"
class AttackBoostItem : public Item
{
private:
	friend class GameSave;
    int bonus;
    int duration;
public:
	ItemKind kind() const override;
    AttackBoostItem(int bonus = GameConstants::Item::ATTACK_BOOST_BONUS,
                    int duration = GameConstants::Item::ATTACK_BOOST_DURATION);
    std::string getName() const override;
    bool use(Robot& robot) override;
};
#endif