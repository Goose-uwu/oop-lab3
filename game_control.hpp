#pragma once

#include <iostream>
#include <string>
using std::cin; 

#include <algorithm>
using std::max;
using std::min;
using std::shuffle;

#include <memory>
using std::make_unique;

#include <random>
using std::mt19937;
using std::random_device;
using std::uniform_int_distribution;

#include <stdexcept>
using std::runtime_error;

#include "game_field.hpp"
#include "ranged_attack.hpp"
#include "teleport.hpp"
#include "heal.hpp"
#include "area_attack.hpp"
#include "inventory.hpp"
#include "item_pickup.hpp"
#include "random_level_generator.hpp"
#include "fixed_levels.hpp"
#include "random_levels.hpp"
#include "endless_levels.hpp"


class GameController
{
private:
    GameField field;
    Robot* player;
    bool game_over = false;

    Direction get_direction_x(int dx);
    Direction get_direction_y(int dy);
    Direction choose_direction(int dx, int dy);

    void restore_energy();
    bool has_enemies();

    // void player_turn(Renderer& renderer);
    // void enemy_turn(Renderer& renderer);
    // void factory_turn(Renderer& renderer);

    // void generate_game(int width, int height);

    // vector<Position> generate_positions(int width, int height,mt19937 gen);
    // void place_factories(int factory_count, const vector<Position>& positions);
    // void place_walls(int block_count, const vector<Position>& positions);
    // void place_player(const vector<Position>& positions);
    // void place_enemies(int enemy_count,const vector<Position>& positions);

    // 2
    // void populate_cells(const vector<Position>& positions, mt19937& gen);

    // bool is_game_over();

    // 2
    void enemy_turn();
    void factory_turn();

    bool use_player_ability(Command com, const Position* target = nullptr);
    
    void give_random_enemy_ability(Robot* robot);

    mt19937 gen{random_device{}()};
    void give_ability(Robot* robot, AbilityType type);

    // Inventory inventory;
    // void collect_player_item();
        

public:
    GameController(int width, int height);
    // void run(Renderer& renderer);

    // ..
    void begin_player_turn();
    bool process_command(Command command);
    void finish_player_turn();
    GameField& get_field();
    Robot* get_player() const;
    bool is_game_over();

    // 2
    bool has_available_actions();
    bool teleport_player(int dx, int dy);
    vector<Robot*> get_ranged_targets();
    bool ranged_attack_player(int choice);
    
    bool set_starting_ability(AbilityType type);
    bool upgrade_robot_ability(Robot* robot, AbilityType type);

    bool use_player_item(ItemType type);

    const Inventory* get_inventory() const;

    // 3
    template <typename LevelStrategy>
    GameController(int width, int height, LevelStrategy& strategy, int level);

    bool is_player_alive();
    bool is_level_completed();

    // 3
    GameController(GameField&& restored_field, Position player_pos);
    
};