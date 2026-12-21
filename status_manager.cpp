#include "status_manager.hpp"

bool StatusManager::add_shield(const Shield& other) {
    bool res = false;
    if (other.get_value() > 0){
        if (shield)
            shield->merge(other);
        else
            shield.emplace(other);
        res = true;
    }
    return res;
}

int StatusManager::get_shield() const {
    int res = 0;
    if (shield)
        res = shield->get_value();
    return res;
}

int StatusManager::absorb_damage(int damage){
    int res = 0;
    if (damage > 0) {
        res = damage;
        if (shield){
            res = shield->absorb_damage(damage);
            if (shield->is_finished())
                shield.reset();
        }
    }
    return res;
};


bool StatusManager::add_burning(const Burning& other){
    bool res = false;
    if (other.get_step() > 0)
    {   
        if (burning)
            burning->merge(other);
        else
            burning.emplace(other);
        res = true;
    }
    return res;
    
};

int StatusManager::process_burning(){
    int res = 0;
    if (burning) {
        res = burning->damag();
        if (burning->is_finished())
            burning.reset();       
    }
    return res;
};

bool StatusManager::add_slowdown(const Slowdown& other) {
    bool res = false;

    if (other.get_step() > 0) {
        if (slowdown)
            slowdown->merge(other);
        else
            slowdown.emplace(other);

        res = true;
    }

    return res;
}

void StatusManager::process_slowdown() {
    if (slowdown) {
        slowdown->pass_turn();

        if (slowdown->is_finished())
            slowdown.reset();
    }
}

bool StatusManager::has_slowdown() const {
    return slowdown.has_value();
}

void StatusManager::add_overload() {
    if (!overload)
        overload.emplace();
}

bool StatusManager::consume_overload() {
    bool res = false;

    if (overload) {
        overload.reset();
        res = true;
    }

    return res;
}

StatusManager::State StatusManager::get_state() const {
    return {get_shield(), burning ? burning->get_step() : 0, slowdown ? slowdown->get_step() : 0, overload.has_value()};
}

void StatusManager::restore_state(const State& state) {
    shield.reset();
    burning.reset();
    slowdown.reset();
    overload.reset();

    if (state.shield > 0)
        shield.emplace(state.shield);

    if (state.burning > 0)
        burning.emplace(state.burning);

    if (state.slowdown > 0)
        slowdown.emplace(state.slowdown);

    if (state.overload)
        overload.emplace();
}