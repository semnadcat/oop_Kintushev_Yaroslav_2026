#include "EnergyItem.h"
#include "Robot.h"
EnergyItem::EnergyItem(int energyAmount)
    : energyAmount(energyAmount)
{
}
std::string EnergyItem::getName() const
{
    return "Energy Battery";
}
bool EnergyItem::use(Robot& robot)
{
    if (robot.getHealth() <= 0 ||
        robot.getEnergy() >= robot.getMaxEnergy())
    {
        return false;
    }
    robot.restoreEnergy(energyAmount);
    return true;
}
ItemKind EnergyItem::kind() const { return ItemKind::Energy; }
