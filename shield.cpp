#include "shield.hpp"
#include "robot.hpp"

Shield::Shield(int value) {
    shield_value=value;
}

// void Shield::add(int value) {
//     if (value > 0)
//         shield_value += value;
// }

int Shield::absorb_damage(int damage){
    int res = 0;
    if (damage) {
        if (shield_value - damage >= 0) {
            shield_value-= damage;
        } else {
            res = damage - shield_value;
            shield_value = 0;  
        }
    }
    return res;
};

bool Shield::is_finished() const {
    return shield_value == 0; 
}

// bool Shield::merge(const IStatus& other){
//     bool res = false;
//     const Shield* other_shield = dynamic_cast<const Shield*>(&other);
//     if (other_shield) {
//         res = true;
//         add(other_shield->shield_value);
//     }
//     return res;
// };

int Shield::get_value() const {
    return shield_value;
}

// лб2-3
void Shield::merge(const Shield& other){
    if (other.shield_value > 0)
        this->shield_value += other.shield_value;
};

bool Shield::apply(Robot& robot) const {
    return robot.add_shield(*this);
}

StatusType Shield::get_type() const {
    return StatusType::SHIELD;
}

int Shield::get_parameter() const {
    return get_value();
}