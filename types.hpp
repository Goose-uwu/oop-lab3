#pragma once

enum class Team {
    FRIEND,
    ENEMY,
};

enum class Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT, 
};

enum class MoveResult {
    NOTHING,
    MOVED,
    INTERACTED
};

// 
enum class Command {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    END_TURN,
    INVALID,
    HEAL,
    AREA_ATTACK,
    TELEPORT,
    RANGED_ATTACK,
    INVENTORY,
    CHANGE_VIEW,
    SAVE,
    LOAD,
    EXIT_TO_MENU
};

enum class AbilityType {
    HEAL = 0,
    AREA_ATTACK = 1,
    RANGED_ATTACK = 2,
    TELEPORT = 3,
    COUNT
};

enum class ItemType {
    HEALTH,
    ENERGY,
    ATTACK,
    COUNT
};

enum class StatusType {
    SHIELD,
    BURNING,
    SLOWDOWN,
    OVERLOAD,
    HEALTH_PICKUP,
    ENERGY_PICKUP,
    ATTACK_PICKUP,
    COUNT
};