#ifndef VISIBILITY_MANAGER_H
#define VISIBILITY_MANAGER_H
#include "GameField.h"
#include "MovementManager.h"
#include "Robot.h"
class VisibilityManager
{
private:
    GameField& field;
    MovementManager& movement;
public:
    VisibilityManager(
        GameField& field,
        MovementManager& movement
    );
    void update(const Robot& player);
};
#endif