#pragma once

#include <vector>
using std::vector;

#include <map>
using std::map;

#include <list>
using std::list;

#include "cell.hpp"
#include "factory.hpp"
#include "robot.hpp"

#include <random>
using std::mt19937;
using std::random_device;
using std::uniform_int_distribution;


class GameField
{
private:
    int width;
    int height;
    vector<vector<Cell>> cells;

    list<Robot> robots;
    map<Robot*, Position> robot_pos;

    list<Factory> factories;
    map<Factory*, Position> factory_pos;

    Position get_next_position(Position current, Direction direction) const;
    bool has_enough_movement(Robot* robot, Cell* cell);

    bool add_robot(Robot* robot, Position position);
    bool add_factory(Factory* factory, Position position);

    // void remove_robot(Robot* robot);
    void remove_factory(Factory* factory);

    mt19937 gen;
    int generate_difficulty();

    // 2 
    void relocate_robot(Robot* robot, Cell* old_cell, Cell* new_cell);
    void apply_cell_status(Robot* robot, Cell* cell_new);
public:
    GameField(int width, int height);

    Robot* create_robot(int max_hp,int max_energy, int attack, int max_speed, \
        int rank, int exp_next_rank, int visibility, Team team, Position position);
    Robot* get_robot_at(Position position);
    const Position* get_robot_position(Robot* robot) const;
    vector<Robot*> get_robots();
    bool has_robot(Robot* robot) const;
    
    Factory* create_factory(int max_hp,int max_energy,int energy_restore, int spawn_cost, Team team, Position position);
    Factory* get_factory_at(Position position);
    const Position* get_factory_position(Factory* factory) const;
    vector<Factory*> get_factorys();

    Cell* get_cell(Position position);

    bool is_free_cell(Position position);

    bool is_inside(Position position) const;
    int get_width() const;
    int get_height() const;
    bool find_free_pos_around(Position top_left,int object_width,int object_height,Position& result);

    MoveResult move_robot(Robot* robot, Direction direction);

    // 2
    void process_burning_all();
    void remove_robot(Robot* robot);

    bool teleport_robot(Robot* robot, const Position& target);

    // 3
    GameField(GameField&&) = default;
};