#include "position.hpp"

Position::Position(int x, int y) {
        this->x = x;
        this->y = y;
};

int Position::get_x() const {
    return x;
};

int Position::get_y() const {
    return y;
};


