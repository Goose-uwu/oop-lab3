#include "overload.hpp"
#include "robot.hpp"

// void Overload::add(int value) {}

// bool Overload::is_finished() const {
//     return finished;
// }

// bool Overload::merge(const IStatus& other){
//     return dynamic_cast<const Overload*>(&other) != nullptr;
// };

// void Overload::consume(){
//     if (!finished)
//         finished = true;
// };

bool Overload::apply(Robot& robot) const {
    robot.add_overload();
    return true;
}

StatusType Overload::get_type() const {
    return StatusType::OVERLOAD;
}

int Overload::get_parameter() const {
    return 0;
}