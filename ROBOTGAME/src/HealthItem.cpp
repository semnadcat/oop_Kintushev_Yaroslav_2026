#include "HealthItem.h"
#include "Robot.h"
HealthItem::HealthItem(int healingAmount)
    : healingAmount(healingAmount)
{
}
std::string HealthItem::getName() const
{
    return "Health Kit";
}
bool HealthItem::use(Robot& robot)
{
    if (robot.getHealth() <= 0 ||
        robot.getHealth() >= robot.getMaxHealth())
    {
        return false;
    }
    robot.heal(healingAmount);
    return true;
}
ItemKind HealthItem::kind() const { return ItemKind::Health; }
