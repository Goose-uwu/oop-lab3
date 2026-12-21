#include "burning.hpp"
#include "robot.hpp"

Burning::Burning(int value) {
    step = value;
}

int Burning::damag(){
    int res = 0;
    if (step > 0) {
        res = burning_value;
        step--;
    }
    return res;
}

// void Burning::add(int value) {
//     if (value > 0)
//         step += value;
// }
// bool Burning::is_finished() const{
//     return step == 0;
// };

// bool Burning::merge(const IStatus& other){
//     bool res = false;
//     const Burning* other_shield = dynamic_cast<const Burning*>(&other);
//     if (other_shield) {
//         res = true;
//         add(other_shield->step);
//     }
//     return res;
// };

// лб2-3
bool Burning::apply(Robot& robot) const{
    return robot.add_burning(*this);
};

void Burning::merge(const Burning& other){
    if (other.get_step() > 0)
        this->step+=other.get_step();
};

int Burning::get_step() const{
    return step;
};

bool Burning::is_finished() const {
    return step == 0;
}

StatusType Burning::get_type() const {
    return StatusType::BURNING;
}

int Burning::get_parameter() const {
    return get_step();
}