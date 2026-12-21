#include "item.hpp"
#include "robot.hpp"

Item::Item(ItemType type, int value) : type(type), value(value) {
    static const Behavior behaviors[] = {
        {[](Robot& robot, int value) {return robot.restore_hp(value) > 0;}, [](const Robot& robot) {return robot.get_hp() < robot.get_max_hp();}},
        {[](Robot& robot, int value) {return robot.restore_energy(value) > 0;},[](const Robot& robot) {return robot.get_energy() < robot.get_max_energy();}},
        {[](Robot& robot, int value) {robot.add_attack_bonus(value);return true;},[](const Robot&) {return true;}},
    };

    int ind = (int)type;
    if (ind >= 0 && ind < (int)ItemType::COUNT) {
        effect = behaviors[ind].effect;
        condition = behaviors[ind].condition;
    }
}

bool Item::apply(Robot& robot) const {
    bool res = false;
    if (effect)
        res = effect(robot, value);
    return res;
}

ItemType Item::get_type() const {
    return type;
};

int Item::get_value() const {
    return value;
};

bool Item::can_apply(const Robot& robot) const {
    return condition && condition(robot);
}
