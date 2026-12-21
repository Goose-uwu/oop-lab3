#include "cell.hpp"

Cell::Cell(Position position, bool blocked, int difficulty): pos(position) {
    if (difficulty <= 0)
        throw invalid_argument("Error! Incorrect characteristics Cell.");
    this->blocked = blocked;
    this->difficulty = difficulty;
    occupied = false;
};

Position Cell::get_position() const {
    return pos;
};

bool Cell::is_blocked() const {
    return blocked;
};

int Cell::get_difficulty() const {
    return difficulty;
};

bool Cell::is_occupied() const {
    return occupied;
};

void Cell::occupy() {
    blocked = true;
    occupied = true;
};
void Cell::free() {
    blocked = false;
    occupied = false;
};

void Cell::wall() {
    blocked = true;
    occupied = false;
};

// 2
// int Cell::get_status_count() const{
//     int res = 0;
    
//     for (const auto& st : statuses) {
//         res++;
//     }
//     return res;
// };

void Cell::add_status(unique_ptr<IStatus> status){
    if (status && get_status_count() < 2) {
        statuses.push_back(move(status));
    }
};

// unique_ptr<IStatus> Cell::take_status(int ind){
//     unique_ptr<IStatus> res = nullptr;
//     if (ind>=0 && ind< get_status_count()) {
//         res = move(statuses[ind]);
//         statuses.erase(statuses.begin() + ind);
//     }
//     return res;
// };

const IStatus* Cell::get_status(int ind) const{
    IStatus* res = nullptr;
    if (ind>=0 && ind< get_status_count()) {
        res = statuses[ind].get();
    }
    return res;
};

// void Cell::add_item(const Item& item){
//     if (items.empty()) {
//         items.push_back(item);
//     }
// }

// const Item* Cell::get_item() const {
//     const Item* item = nullptr;
//     if (!items.empty())
//         item = &items.back();
    
//     return item;
// }

// void Cell::remove_item() {
//     items.clear();
// }

// лб2-3
bool Cell::apply_status(int ind, Robot& robot) {
    bool res = false;

    if (ind >= 0 && ind < get_status_count()) {
        res = statuses[ind]->apply(robot);

        if (res)
            statuses.erase(statuses.begin() + ind);
    }

    return res;
}

int Cell::get_status_count() const {
    return (int)statuses.size();
}

void Cell::set_difficulty(int value) {
    if (value <= 0)
        throw invalid_argument("Incorrect cell difficulty");

    difficulty = value;
}