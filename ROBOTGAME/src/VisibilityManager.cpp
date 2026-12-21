#include "VisibilityManager.h"
#include <cstdlib>
VisibilityManager::VisibilityManager(
    GameField& field,
    MovementManager& movement
)
    : field(field),
      movement(movement)
{
}
void VisibilityManager::update(const Robot& player)
{
    for (int y = 0; y < field.getHeight(); y++)
    {
        for (int x = 0; x < field.getWidth(); x++)
        {
            Cell* cell = field.getCell(x, y);
            cell->setVisible(false);
        }
    }
    int playerX;
    int playerY;
    if (!movement.findRobotPosition(player, playerX, playerY))
    {
        return;
    }
    int radius = player.getVisibility();
    for (int y = 0; y < field.getHeight(); y++)
    {
        for (int x = 0; x < field.getWidth(); x++)
        {
            int distance =
                std::abs(x - playerX) +
                std::abs(y - playerY);
            if (distance > radius)
            {
                continue;
            }
            Cell* cell = field.getCell(x, y);
            if (cell == nullptr)
            {
                continue;
            }
            cell->setVisible(true);
            cell->setDiscovered(true);
        }
    }
}