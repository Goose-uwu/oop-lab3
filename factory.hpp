#pragma once

#include <stdexcept>
#include "stats.hpp"

using std::invalid_argument;

class Factory
{
private:
    
    stats_base stats;
    int energy_restore;
    int spawn_cost;
public:
    Factory(int max_hp,int max_energy,int energy_restore, int spawn_cost, Team team);

    bool can_spawn() const;
    void update_energy();
    void spawn_done();
    bool spawn_possible();
    void damage(int dam);

    Team get_team() const;
    int get_hp() const;

    // 3
    struct State {
        int max_hp;
        int hp;
        int max_energy;
        int energy;
        int energy_restore;
        int spawn_cost;
        Team team;
    };
    
    State get_state() const;
    void restore_state(int hp, int energy);
};