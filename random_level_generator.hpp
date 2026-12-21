#pragma once

#include <random>
using std::mt19937;

#include <vector>
using std::vector; 

#include "game_field.hpp"

#include "robot.hpp"
#include "shield.hpp"
#include "burning.hpp"
#include "slowdown.hpp"
#include "overload.hpp"
#include "item_pickup.hpp"

#include <algorithm>
#include <memory>

using std::vector;
using std::uniform_int_distribution;
using std::shuffle;
using std::max;
using std::min;
using std::unique_ptr;
using std::make_unique;
using std::move;

class RandomLevelGenerator {
private:
    GameField& field;
    mt19937& gen;
    vector<Position> generate_positions(int width, int height);
    void place_factories(int factory_count,const vector<Position>& positions);
    void place_walls(int block_count,const vector<Position>& positions);
    Robot* place_player(const vector<Position>& positions);
    // void place_enemies(int enemy_count,const vector<Position>& positions);
    // void populate_cells(const vector<Position>& positions);
    void place_enemies(int enemy_count,const vector<Position>& positions,int level);
    void populate_cells(const vector<Position>& positions,int level);
public:
    RandomLevelGenerator(GameField& field, mt19937& gen);
    // Robot* generate(int width, int height);
    Robot* generate(int width, int height, int level = 1);

};