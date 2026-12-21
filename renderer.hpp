#pragma once

#include <vector>
using std::vector;

#include <iostream>
// 2
using std::showpos;
using std::noshowpos;

#include <string>
using std::cout;
using std::string;
using std::to_string;

#include <cmath>
using std::pow;

#include <map>
using std::map;

#include <fstream>
using std::ifstream;

#include <array>
using std::array;

#include "colors.hpp"
#include "game_field.hpp"

#include "inventory.hpp"

enum class RenderMode {
    NORMAL,
    ENEMIES,
    WALLS,
    STATUSES,
    COUNT
};

enum class RenderEntity {
    PLAYER,
    ALLY,
    ENEMY,
    FACTORY,
    WALL,
    UNKNOWN,
    SHIELD,
    BURNING,
    SLOWDOWN,
    OVERLOAD,
    HEALTH_PICKUP,
    ENERGY_PICKUP,
    ATTACK_PICKUP,
    COUNT
};

template <bool CustomStyle = false>
class Renderer
{
private:
    Colors colors;
    
    vector<Position> known_walls;
    bool is_known_wall(Position position);
    void remember_wall(Position position);

    string render_cell_content(GameField& field, Position position, Robot* player, int line);
    void boundary(GameField& field);
    void clear_screen();

    void boundary_subtitle();
    // добавил аргумент
    // void info_subtitle(Robot* robot);
    // void subtitle(Robot* player);

    // 2
    void stats_player(const Robot* player);

    RenderMode mode = RenderMode::NORMAL;

    // 3
    bool load_style(const string& filename);
    struct Symbol {
        char value;
        int color;
    };

    array<array<Symbol, (int)RenderEntity::COUNT>, (int)RenderMode::COUNT> symbols;
public:
    Renderer();

    void render_visit(GameField& field, Robot* player);
    // void render(GameField& field, Robot* player);
    void game_over(bool win);

    // 2
    void render_offset_prompt();
    void render_ranged_targets(const vector<Robot*>& targets,const GameField& field,Robot* player);
    void render_ability_menu();
    void render_ability_upgrade_menu(Robot* robot);
    // void subtitle(Robot* player);

    void render_inventory(const Inventory& inventory);

    void next_mode();
    
    // лб2-3
    void render_main_menu();
    void render_message(const std::string& message);
    void info_subtitle(Robot* player, const map<Command, char>& bindings);
    void subtitle(Robot* player, const map<Command, char>& bindings);
    void init_default_style();
    string get_symbol(RenderEntity entity, int count = 1) const;
};