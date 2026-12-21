#pragma once
#include "types.hpp"

class Robot;

class Item {
private:
    ItemType type;
    int value;

    // лб2-3
    using Effect = bool (*)(Robot&, int);
    using Condition = bool (*)(const Robot&);
    struct Behavior {
        Effect effect;
        Condition condition;
    };

    Effect effect = nullptr;
    Condition condition = nullptr;

public:
    Item(ItemType type, int value);

    ItemType get_type() const;
    int get_value() const;
    // лб-23
    bool apply(Robot& robot) const;
    bool can_apply(const Robot& robot) const;
};