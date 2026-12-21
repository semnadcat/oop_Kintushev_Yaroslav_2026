#include "AttackBoostItem.h"
#include "Robot.h"
#include "AttackBoostStatus.h"
#include <memory>
AttackBoostItem::AttackBoostItem(int bonus, int duration)
    : bonus(bonus), duration(duration)
{
}
std::string AttackBoostItem::getName() const
{
    return "Attack Boost";
}
bool AttackBoostItem::use(Robot& robot)
{
    if (robot.getHealth() <= 0 ||
        bonus <= 0 ||
        duration <= 0)
    {
        return false;
    }
    robot.addStatus(
        std::make_unique<AttackBoostStatus>(bonus, duration)
    );
    return true;
}
ItemKind AttackBoostItem::kind() const { return ItemKind::AttackBoost; }
