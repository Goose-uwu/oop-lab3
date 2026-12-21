#include "slowdown.hpp"
#include "robot.hpp"

Slowdown::Slowdown(int value) {
    step = value;
}

// void Slowdown::add(int value) {
//     if (value > 0)
//         step += value;
// }

bool Slowdown::is_finished() const {
    return step == 0;
}

void Slowdown::pass_turn() {
    if (step > 0)
        step--;
}

// bool Slowdown::merge(const IStatus& other){
//     bool res = false;
//     const Slowdown* other_shield = dynamic_cast<const Slowdown*>(&other);
//     if (other_shield) {
//         res = true;
//         add(other_shield->step);
//     }
//     return res;
// };

// лб2-3
bool Slowdown::apply(Robot& robot) const {
    return robot.add_slowdown(*this);
}

void Slowdown::merge(const Slowdown& other) {
    if (other.step > 0)
        step += other.step;
}

int Slowdown::get_step() const {
    return step;
}

StatusType Slowdown::get_type() const {
    return StatusType::SLOWDOWN;
}

int Slowdown::get_parameter() const {
    return get_step();
}