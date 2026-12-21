#include "stats.hpp"

void stats_base::update(int value) {
    max_hp += value;
    hp = max_hp;

    max_energy += value;
    energy = max_energy;
};

void stats_base::take_damage(int damage){
    if (hp>0 && damage >= 0) {
        if (hp - damage > 0)
            hp -= damage;
        else 
            hp = 0;
    }
};

void stats_base::heal(int value){
    if (hp>0 && value > 0) {
        if (hp + value > max_hp) 
            hp = max_hp;
        else 
            hp += value;
    }
};

void stats_base::restore_energy(int amount){
    if (amount >= 0) {
        energy+=amount;
        if (energy > max_energy)
            energy = max_energy;
    }
};

Team stats_base::get_team() const {
    return team;
};

int stats_base::get_hp() const {
    return hp;
};

