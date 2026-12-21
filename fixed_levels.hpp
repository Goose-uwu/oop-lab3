#pragma once

#include <fstream>
using std::ifstream;

#include <string>
using std::string;

#include <vector>
using std::vector;
using std::pair;

#include "game_field.hpp"
using std::mt19937;

#include <stdexcept>
using std::runtime_error;

#include <memory>
using std::unique_ptr;
using std::make_unique;

#include "robot.hpp"
#include "shield.hpp"
#include "burning.hpp"
#include "slowdown.hpp"
#include "overload.hpp"
#include "item_pickup.hpp"

#include "status_factory.hpp"

class FixedLevels {
private:
    int width;
    int height;

    vector<vector<string>> levels;
    unique_ptr<IStatus> create_status(char symbol) const;
public:
    FixedLevels(const string& filename);

    bool has_level(int level) const;

    int get_width() const;
    int get_height() const;

    Robot* generate(GameField& field, mt19937& gen, int width, int height, int level);
};