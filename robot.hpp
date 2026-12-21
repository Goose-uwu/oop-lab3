#pragma once

#include <stdexcept>
using std::invalid_argument;

#include <vector>
using std::vector;

#include <memory>
using std::unique_ptr;

// #include <utility>
// using std::move;

// лб2-3
#include <optional>
using std::optional;

#include "stats.hpp"

// 2
// #include "status.hpp"
#include "burning.hpp"
#include "shield.hpp"
// #include "overload.hpp"
#include "slowdown.hpp"
#include "ability.hpp"

// лб2-3
#include "status_manager.hpp"
#include "inventory.hpp"
#include "ability_manager.hpp"


class Robot
{
private:
    stats_base stats;
    int max_speed, speed;
    int attack, visibility;
    int rank, exp_next_rank, exp;

    // 2
    // vector<unique_ptr<IStatus>> statuses;
    // vector<unique_ptr<IAbility>> abilities;
    // int rank_up();
    // 2
    int count_ability_upgrades = 0;

    void rank_up();
    // int get_energy() const;
    
    void damage(Robot* robotB);
    void heal(Robot* robotB);
    
    int get_damage(int damage);
    int get_heal(int heal);

    // 2 доп
    int next_attack_bonus = 0;

    // лб2-3
    StatusManager status_manager;
    std::optional<Inventory> inventory;
    AbilityManager ability_manager;

public:
    Robot(int max_hp,int max_energy, int attack, int max_speed,\
        int rank, int exp_next_rank,Team team, int visibility);

    void interact(Robot* robotB);

    int get_hp() const;
    int get_rank() const;

    int get_speed() const;
    void speed_move(int difficulty);
    void speed_update();

    void update_energy();
    Team get_team() const;
    int get_attack() const;
    int get_visibility() const;

    // 2
    // void add_status(unique_ptr<IStatus> status);
    // void remove_finished_statuses();

    void process_burning();
    void process_slowdown();
    int restore_hp(int value);
    
    int get_energy() const;
    bool spend_energy(int value);

    // void add_ability(AbilityType type, unique_ptr<IAbility> ability);
    // bool use_ability(AbilityType type, GameField* field = nullptr, const Position* target = nullptr);
    IAbility* get_ability(AbilityType type);

    // 2
    bool can_use_ability(AbilityType type);
    int get_max_hp() const;

    bool consume_overload();
    
// void damage(Robot* robotB);
    void damage(Robot* robotB, int damage_value);

    // 2
    int get_count_ability_upgrades() const;
    bool spend_ability_upgrade();

    int restore_energy(int value);

    void add_attack_bonus(int value);
    
    int get_max_energy() const;
    int get_shield() const;

    // лб2-3
    bool add_shield(const Shield& shield);
    bool add_burning(const Burning& burning);
    bool add_slowdown(const Slowdown& slowdown);
    void add_overload();

    void init_inventory();
    bool add_item(const Item& item);
    const Inventory* get_inventory() const;
    bool use_item(ItemType type);
    bool can_use_item(ItemType type) const;
    void give_ability(AbilityType type);
    int get_ranged_range() const;
    bool use_ability(AbilityType type, GameField& field, const Position* target = nullptr);

    void add_exp(int value);
    void prepare_next_level();


    struct State {
        int max_hp;
        int hp;
        int max_energy;
        int energy;
        int attack;
        int max_speed;
        int speed;
        int rank;
        int exp;
        int exp_next_rank;
        int visibility;
        int count_ability_upgrades;
        int next_attack_bonus;
        Team team;

        AbilityManager::State abilities;
        StatusManager::State statuses;
        optional<Inventory::State> inventory;
    };

    State get_state() const;
    void restore_state(const State& state);
};