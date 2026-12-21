#ifndef CONSTANTS_H
#define CONSTANTS_H
namespace GameConstants
{
    namespace Field
    {
        constexpr int DEFAULT_WIDTH = 10;
        constexpr int DEFAULT_HEIGHT = 7;
        constexpr int MIN_SIZE = 5;
        constexpr int MAX_SIZE = 50;
    }
    namespace Cell
    {
        constexpr int DEFAULT_MOVEMENT_COST = 1;
        constexpr int MAX_STATUSES = 2;
        constexpr int MEDIUM_MOVEMENT_COST = 2;
        constexpr int HIGH_MOVEMENT_COST = 3;
    }
    namespace Player
    {
        constexpr int MAX_HEALTH = 100;
        constexpr int ATTACK_POWER = 20;
        constexpr int SPEED = 3;
        constexpr int VISIBILITY = 4;
        constexpr int MAX_ENERGY = 50;
        constexpr int EXPERIENCE_TO_NEXT_RANK = 100;
        constexpr int INITIAL_EXPERIENCE = 0;
        constexpr int INITIAL_RANK = 1;
        constexpr int START_X = 1;
        constexpr int START_Y = 1;
    }
    namespace Enemy
    {
        constexpr int COUNT = 3;
        constexpr int MAX_HEALTH = 40;
        constexpr int ATTACK_POWER = 10;
        constexpr int SPEED = 2;
        constexpr int VISIBILITY = 3;
        constexpr int MAX_ENERGY = 40;
        constexpr int EXPERIENCE_TO_NEXT_RANK = 100;
    }
    namespace Factory
    {
        constexpr int X = 8;
        constexpr int Y = 2;
        constexpr int PRODUCTION_PERIOD = 3;
        constexpr int SPAWN_POSITION_COUNT = 8;
        constexpr int ENEMY_MAX_HEALTH = 60;
        constexpr int ENEMY_ATTACK_POWER = 10;
        constexpr int ENEMY_SPEED = 2;
        constexpr int ENEMY_VISIBILITY = 3;
        constexpr int ENEMY_MAX_ENERGY = 40;
        constexpr int ENEMY_EXPERIENCE_TO_NEXT_RANK = 100;
    }
    namespace Ability
    {
        constexpr int MIN_PARAMETER = 1;
        constexpr int AREA_RADIUS = 1;
        constexpr int AREA_DAMAGE = 10;
        constexpr int AREA_ENERGY_COST = 10;
        constexpr int RANGED_RADIUS = 3;
        constexpr int RANGED_DAMAGE = 20;
        constexpr int RANGED_ENERGY_COST = 15;
        constexpr int RANGED_BURN_DURATION = 2;
        constexpr int RANGED_BURN_DAMAGE = 5;
        constexpr int HEAL_AMOUNT = 25;
        constexpr int HEAL_ENERGY_COST = 10;
        constexpr int TELEPORT_RADIUS = 5;
        constexpr int TELEPORT_ENERGY_COST = 20;
        constexpr int MAX_ABILITY_COUNT = 4;
        constexpr int RADIUS_UPGRADE = 1;
        constexpr int DAMAGE_UPGRADE = 5;
        constexpr int HEAL_UPGRADE = 5;
        constexpr int TELEPORT_ENERGY_REDUCTION = 5;
    }
    namespace Status
    {
        constexpr int SLOW_DURATION = 1;
        constexpr int BURN_DURATION = 2;
        constexpr int BURN_DAMAGE = 5;
        constexpr int SHIELD_STRENGTH = 15;
        constexpr int ATTACK_BOOST_BONUS = 10;
        constexpr int ATTACK_BOOST_DURATION = 3;
    }
    namespace Item
    {
        constexpr int HEALTH_RESTORE = 30;
        constexpr int ENERGY_RESTORE = 30;
        constexpr int ATTACK_BOOST_BONUS = 10;
        constexpr int ATTACK_BOOST_DURATION = 3;
        constexpr int TYPE_COUNT = 3;
    }
    namespace Generation
    {
        constexpr int STATUS_TYPE_COUNT = 5;
        constexpr int RANDOM_PERCENT_RANGE = 100;
        constexpr int TWO_STATUS_CHANCE_LIMIT = 10;
        constexpr int ONE_STATUS_CHANCE_LIMIT = 30;
        constexpr int ENEMY_ABILITY_CHOICE_COUNT = 2;
        constexpr int FIRST_RANDOM_RESULT = 0;
    }
    namespace Progression
    {
        constexpr int ENERGY_RESTORED_PER_TURN = 5;
        constexpr int HEALTH_PER_RANK = 10;
        constexpr int ATTACK_PER_RANK = 2;
        constexpr int ENERGY_PER_RANK = 5;
        constexpr int EXPERIENCE_REQUIREMENT_INCREASE = 10;
        constexpr int EXPERIENCE_FOR_KILL = 50;
    }
    namespace Combat
    {
        constexpr int ALLY_HEAL_AMOUNT = 10;
    }
    namespace Visualization
    {
        constexpr int STANDARD_MODE = 0;
        constexpr int ENEMIES_MODE = 1;
        constexpr int IMPASSABLE_MODE = 2;
        constexpr int STATUSES_MODE = 3;
        constexpr int MAX_MODE = STATUSES_MODE;
        constexpr int MEDIUM_COST_SYMBOL = 2;
        constexpr int HIGH_COST_SYMBOL = 3;
    }
    namespace MapLayout
    {
        constexpr int WALL_X = 4;
        constexpr int WALL_Y_START = 2;
        constexpr int WALL_Y_END = 6;
        constexpr int SECOND_WALL_X_START = 5;
        constexpr int SECOND_WALL_X_END = 7;
        constexpr int SECOND_WALL_Y = 5;
        constexpr int COST_CELL_1_X = 2;
        constexpr int COST_CELL_1_Y = 2;
        constexpr int COST_CELL_2_X = 3;
        constexpr int COST_CELL_2_Y = 2;
        constexpr int COST_CELL_3_X = 2;
        constexpr int COST_CELL_3_Y = 3;
        constexpr int COST_CELL_4_X = 3;
        constexpr int COST_CELL_4_Y = 3;
    }
}
#endif