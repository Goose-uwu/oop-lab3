#include "robot.hpp"

Robot::Robot(int max_hp,int max_energy, int attack, int max_speed, \
        int rank, int exp_next_rank,Team team, int visibility) {
            if (max_hp <= 0 || max_energy < 0 || attack < 0 || max_speed < 0 || rank <= 0 || exp_next_rank <= 0 || visibility < 0) {
                throw invalid_argument("Error! Incorrect characteristics Robot.");
            }

            this->stats.max_hp = max_hp;
            this->stats.hp = max_hp;

            this->stats.max_energy = max_energy;
            this->stats.energy = max_energy;

            this->stats.team = team;

            this->attack = attack;
            this->max_speed = max_speed;
            this->speed = max_speed;

            this->exp_next_rank = exp_next_rank;
            this->exp = 0;
        
            this->rank = rank;

            this->visibility = visibility;
};

int Robot::get_heal(int value) {
    int exp_d = 0;
    int old_hp = stats.hp;
    if (stats.hp > 0 && value > 0) {
        stats.heal(value);
        if (stats.hp==stats.max_hp) 
            exp_d = stats.max_hp - old_hp;
        else 
            exp_d = value/2;
    }
    return exp_d;
};

void Robot::update_energy() {
    int new_energy = (stats.max_energy * (rank*10))/100;
    stats.restore_energy(new_energy);
};

int Robot::get_rank() const {
    return rank;
};

int Robot::get_speed() const {
    return speed;
};

void Robot::speed_move(int difficulty) {
    if (speed-difficulty>=0)
        speed-=difficulty;
};


// лб2 
// void Robot::speed_update() {
//     // speed=max_speed;
//     Slowdown* slowdown = nullptr;
//     for (const auto& st : statuses) {
//         slowdown = dynamic_cast<Slowdown*>(st.get());
//         if (slowdown) 
//             break;
//     }

//     if (slowdown && !slowdown->is_finished()) {
//         speed = 0;
//         // slowdown->pass_turn();
//         // remove_finished_statuses();
//     } else
//         speed=max_speed;
// };

int Robot::get_hp() const {
    return stats.get_hp();
};

Team Robot::get_team() const {
    return stats.get_team();
}

int Robot::get_energy() const {
    return stats.energy;
};

int Robot::get_attack() const {
    return attack;
};

int Robot::get_visibility() const {
    return visibility;
};

void Robot::rank_up() {
    int new_value;
    while (exp >= exp_next_rank) {
        new_value = rank*10;
        stats.update(new_value);
        attack+=new_value;
        max_speed+=new_value/2;
        
        rank++;
        exp -= exp_next_rank;
        exp_next_rank+=new_value*2;
        count_ability_upgrades++;
    }
};

void Robot::interact(Robot* robotB) {
    if (robotB) {
        if (robotB->get_team() == this->get_team()) {
            heal(robotB);
        } else {
            damage(robotB);
        }
    }
};

void Robot::heal(Robot* robotB) {
    if (robotB) {
        this->exp += robotB->get_heal(this->attack);
        rank_up();
    }
};

// 

// void Robot::add_status(unique_ptr<IStatus> status){
//     for (const auto& st : statuses) {
//         if (st->merge(*status)) {
//             return;
//         }
//     }

//     statuses.push_back(move(status));
// };

// void Robot::remove_finished_statuses(){
//     for (auto it = statuses.begin(); it != statuses.end();) {
//         if ((*it)->is_finished()) {
//             it = statuses.erase(it);
//         } else {
//             it++;
//         }
//     }
// }


// void Robot::process_burning(){
//     Burning* burning = nullptr;
//     for (const auto& st : statuses) {
//         burning = dynamic_cast<Burning*>(st.get());
//         if (burning) 
//             break;
//     }

//     if (burning) 
//         get_damage(burning->damag());
// };

// void Robot::process_slowdown(){
//     Slowdown* slowdown = nullptr;
//     for (const auto& st : statuses) {
//         slowdown = dynamic_cast<Slowdown*>(st.get());
//         if (slowdown) 
//             break;
//     }

//     if (slowdown){
//         slowdown->pass_turn();
//         remove_finished_statuses();
//     }
// };

int Robot::restore_hp(int value) {
    if (value <= 0 || stats.hp <= 0)
        return 0;

    int old_hp = stats.hp;
    if (stats.hp < stats.max_hp) {
        stats.heal(value);
    }

    return stats.hp - old_hp;
}

bool Robot::spend_energy(int value){
    bool res = false;
    if (value > 0 && stats.energy > 0){
        if (stats.energy >= value) {
            stats.energy -= value;
            res = true;
        }
    }
    return res;
}

// void Robot::add_ability(AbilityType type, unique_ptr<IAbility> ability){
//     int ind = (int)type;
//     if (ind >= 0 && ind < (int)AbilityType::COUNT){
//         if (ability && !abilities[ind])
//             abilities[ind] = move(ability);
//     }
// };

// IAbility* Robot::get_ability(AbilityType type){
//     IAbility* res =  nullptr;
//     int ind = (int)type;
//     if (ind >= 0 && ind < (int)abilities.size())
//         res = abilities[ind].get();
//     return res;
// };


// bool Robot::can_use_ability(AbilityType type){
//     bool res = false;
//     int ind = (int)type;
//     if (ind >= 0 && ind < (int)abilities.size())
//         if (abilities[ind] && abilities[ind]->get_energy_cost() <= stats.energy)
//             res = true;
//     return res;
// };

int Robot::get_max_hp() const{
    return stats.max_hp;
};

// bool Robot::consume_overload(){
//     bool res = false;
//     Overload* overload = nullptr;
//     for (const auto& st : statuses) {
//         overload = dynamic_cast<Overload*>(st.get());
//         if (overload) 
//             break;
//     }

//     if (overload && !overload->is_finished()){
//         overload->consume();
//         remove_finished_statuses();
//         res = true;
//     }
//     return res;
// }

// перезагрузка
void Robot::damage(Robot* robotB) {
    damage(robotB, attack);
}

void Robot::damage(Robot* robotB, int damage_value) {
    if (robotB) {
        // добавил из-за зелья
        damage_value += next_attack_bonus;
        next_attack_bonus = 0;

        exp += robotB->get_damage(damage_value);
        rank_up();
    }
}

int Robot::get_count_ability_upgrades() const{
    return count_ability_upgrades;
};

bool Robot::spend_ability_upgrade(){
    return count_ability_upgrades > 0 ? count_ability_upgrades-- : false;
};

int Robot::restore_energy(int value) {
    int res = 0;

    if (value > 0) {
        int old_energy = stats.energy;
        stats.restore_energy(value);
        res = stats.energy - old_energy;
    }

    return res;
}

void Robot::add_attack_bonus(int value){
    if (value > 0)
        next_attack_bonus+=value;
}

int Robot::get_max_energy() const {
    return stats.max_energy;
}

// int Robot::get_shield() const {
//     int total = 0;

//     for (const auto& status : statuses) {
//         const Shield* shield = dynamic_cast<const Shield*>(status.get());

//         if (shield)
//             total += shield->get_value();
//     }

//     return total;
// }

// лб2-3
bool Robot::add_shield(const Shield& shield) {
    return status_manager.add_shield(shield);
}

int Robot::get_damage(int damage) {
    int exp_d = damage/2;
    if (stats.hp > 0 && damage >= 0) {
        damage = status_manager.absorb_damage(damage);
        stats.take_damage(damage);

        if (stats.hp <= 0) 
            exp_d = stats.max_hp;
    }
    return exp_d;
};

bool Robot::add_burning(const Burning& burning){
    return status_manager.add_burning(burning);
};

void Robot::process_burning(){
    int damage = status_manager.process_burning();
    if (damage) 
        get_damage(damage);
};

// лб2-3
void Robot::process_slowdown() {
    status_manager.process_slowdown();
}

void Robot::speed_update() {
    if (status_manager.has_slowdown())
        speed = 0;
    else
        speed = max_speed;
}

bool Robot::add_slowdown(const Slowdown& slowdown) {
    bool res = status_manager.add_slowdown(slowdown);
    if (res)
        speed_update();
    return res;
}

void Robot::add_overload() {
    status_manager.add_overload();
}

bool Robot::consume_overload() {
    return status_manager.consume_overload();
}

int Robot::get_shield() const {
    return status_manager.get_shield();
}

void Robot::init_inventory() {
    if (!inventory)
        inventory.emplace();
}

bool Robot::add_item(const Item& item) {
    bool res = false;

    if (inventory) {
        inventory->add_item(item);
        res = true;
    }

    return res;
}

const Inventory* Robot::get_inventory() const {
    const Inventory* res = nullptr;

    if (inventory)
        res = &inventory.value();

    return res;
}

bool Robot::use_item(ItemType type) {
    bool res = false;

    if (inventory && inventory->get_count(type) > 0) {
        const Item* item = inventory->get_item(type);

        if (item) {
            res = item->apply(*this);

            if (res)
                inventory->spend_item(type);
        }
    }

    return res;
}

bool Robot::can_use_item(ItemType type) const {
    bool res = false;

    if (inventory && inventory->get_count(type) > 0) {
        const Item* item = inventory->get_item(type);

        if (item)
            res = item->can_apply(*this);
    }

    return res;
}

void Robot::give_ability(AbilityType type) {
    ability_manager.give_ability(type);
}

IAbility* Robot::get_ability(AbilityType type) {
    return ability_manager.get_ability(type);
}

bool Robot::can_use_ability(AbilityType type) {
    return ability_manager.can_activate(type, *this);
}

int Robot::get_ranged_range() const {
    return ability_manager.get_ranged_range();
}

bool Robot::use_ability(AbilityType type, GameField& field,const Position* target) {
    return ability_manager.activate(type, *this, field, target);
}

void Robot::add_exp(int value) {
    if (value > 0) {
        exp += value;
        rank_up();
    }
}

void Robot::prepare_next_level() {
    stats.energy = stats.max_energy;
    status_manager = StatusManager{};
    speed = max_speed;
    next_attack_bonus = 0;
}

Robot::State Robot::get_state() const {
    State state{ 
        stats.max_hp,
        stats.hp,
        stats.max_energy,
        stats.energy,
        attack,
        max_speed,
        speed,
        rank,
        exp,
        exp_next_rank,
        visibility,
        count_ability_upgrades,
        next_attack_bonus,
        stats.team,
        ability_manager.get_state(),
        status_manager.get_state(),
        {}};
    if (inventory)
        state.inventory = inventory->get_state();

    return state;
}

void Robot::restore_state(const State& state){
    if (state.hp <= 0 || state.hp > stats.max_hp || state.energy < 0 || state.energy > stats.max_energy || state.speed < 0 || state.speed > max_speed || state.exp < 0 || state.exp >= exp_next_rank || state.count_ability_upgrades < 0 || state.next_attack_bonus < 0)
        throw invalid_argument("Error! Incorrect Robot state.");
    
    ability_manager.restore_state(state.abilities);
    status_manager.restore_state(state.statuses);
    inventory.reset();

    if (state.inventory) {
        init_inventory();
        inventory->restore_state(state.inventory.value());
    }

    stats.hp = state.hp;
    stats.energy = state.energy;
    this->speed = state.speed;
    this->exp = state.exp;
    this->count_ability_upgrades = state.count_ability_upgrades;
    this->next_attack_bonus = state.next_attack_bonus;
}