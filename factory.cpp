#include "factory.hpp"

Factory::Factory(int max_hp,int max_energy,int energy_restore, int spawn_cost, Team team) {
    if (max_hp <= 0 || max_energy < 0 || energy_restore < 0 || spawn_cost < 0)
        throw invalid_argument("Error! Incorrect characteristics Factory.");
    
    this->stats.max_hp = max_hp;
    this->stats.hp = max_hp;

    this->stats.max_energy = max_energy;
    this->stats.energy = max_energy;

    this->stats.team = team;

    this->energy_restore = energy_restore;
    this->spawn_cost = spawn_cost;
}

bool Factory::can_spawn() const{
    return stats.energy == stats.max_energy;
};

void Factory::update_energy(){
    stats.restore_energy(energy_restore);
};

bool Factory::spawn_possible() {
    return stats.energy >= spawn_cost;
};

void Factory::spawn_done() {
    stats.energy -= spawn_cost;
};

Team Factory::get_team() const {
    return stats.get_team();
}

void Factory::damage(int dam){
    stats.take_damage(dam);
}

int Factory::get_hp() const {
    return stats.get_hp();
};

// 3
Factory::State Factory::get_state() const {
    return {
        stats.max_hp,
        stats.hp,
        stats.max_energy,
        stats.energy,
        energy_restore,
        spawn_cost,
        stats.team
    };
}

void Factory::restore_state(int hp, int energy) {
    if (hp <= 0 || hp > stats.max_hp || energy < 0 || energy > stats.max_energy)
        throw invalid_argument("Error! Incorrect Factory state.");

    stats.hp = hp;
    stats.energy = energy;
}