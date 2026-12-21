#ifndef ENEMY_AI_H
#define ENEMY_AI_H
#include <memory>
#include <vector>
#include "Robot.h"
#include "MovementManager.h"
class EnemyAI
{
private:
    MovementManager& movement;
public:
    explicit EnemyAI(MovementManager& movement);
    void takeTurn(
        std::vector<std::unique_ptr<Robot>>& robots,
        Robot& player
    );
};
#endif