#pragma once

#include <memory>
using std::unique_ptr;

#include <memory>
using std::make_unique;

#include <utility>
using std::move;

#include <stdexcept>
using std::runtime_error;

#include "game_control.hpp"
#include "fixed_levels.hpp"
#include "random_levels.hpp"
#include "endless_levels.hpp"


template <typename LevelStrategy>
class Game {
private:
    LevelStrategy strategy;
    int width;
    int height;
    int level = 1;
    unique_ptr<GameController> controller;
public:
    Game(int width, int height, LevelStrategy strategy = {});
    Game(LevelStrategy strategy, int level,unique_ptr<GameController> restored_controller);
    GameController& get_controller();
    int get_level() const;
    bool has_next_level() const;
    bool next_level();
    bool can_player_act();
    void update_turn(bool end_requested);
};