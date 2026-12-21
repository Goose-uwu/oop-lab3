#pragma once

#include "types.hpp"

struct stats_base
{
    int max_hp, hp;
    int max_energy, energy;
    Team team;

    void update(int value);

    void take_damage(int damage);
    void heal(int value);
    void restore_energy(int amount);

    Team get_team() const;
    int get_hp() const;
};