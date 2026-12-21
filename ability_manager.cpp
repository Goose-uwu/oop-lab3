#include "ability_manager.hpp"
#include "robot.hpp"


IAbility* AbilityManager::get_ability(AbilityType type) {
    IAbility* res = nullptr;

    switch (type) {
        case AbilityType::HEAL:
            if (heal)
                res = &heal.value();
            break;

        case AbilityType::AREA_ATTACK:
            if (area_attack)
                res = &area_attack.value();
            break;

        case AbilityType::RANGED_ATTACK:
            if (ranged_attack)
                res = &ranged_attack.value();
            break;

        case AbilityType::TELEPORT:
            if (teleport)
                res = &teleport.value();
            break;

        default:
            return nullptr;
    }
    // levels[(int)type]++;
    return res;
}

void AbilityManager::give_ability(AbilityType type) {
    IAbility* ability = get_ability(type);

    if (ability) {
        ability->upgrade();
    } else {
        switch (type) {
            case AbilityType::HEAL:
                heal.emplace();
                break;

            case AbilityType::AREA_ATTACK:
                area_attack.emplace();
                break;

            case AbilityType::RANGED_ATTACK:
                ranged_attack.emplace();
                break;

            case AbilityType::TELEPORT:
                teleport.emplace();
                break;

            default:
                return;
        }
    }
    levels[(int)type]++;
}

int AbilityManager::get_ranged_range() const {
    int res = 0;
    if (ranged_attack)
        res = ranged_attack->get_range();
    return res;
}

bool AbilityManager::can_activate(AbilityType type, const Robot& user) {
    IAbility* ability = get_ability(type);
    bool res = ability && user.get_energy() >= ability->get_energy_cost();
    if (res && type == AbilityType::HEAL)
        res = heal->can_activate(user);
    return res;
}

bool AbilityManager::activate(AbilityType type, Robot& user,GameField& field, const Position* target) {
    if (!can_activate(type, user))
        return false;

    if ((type == AbilityType::TELEPORT || type == AbilityType::RANGED_ATTACK) && !target)
        return false;

    if (user.consume_overload() && user.spend_energy(get_ability(type)->get_energy_cost()))
        return false;

    bool res = false;
    switch (type) {
        case AbilityType::HEAL:
            res = heal->activate(user);
            break;

        case AbilityType::AREA_ATTACK:
            res = area_attack->activate(user, field);
            break;

        case AbilityType::RANGED_ATTACK:
            res = ranged_attack->activate(user, field, *target);
            break;

        case AbilityType::TELEPORT:
            res = teleport->activate(user, field, *target);
            break;

        default:
            return res;
    }

    return res;
}

// 
AbilityManager::State AbilityManager::get_state() const {
    return levels;
}

void AbilityManager::restore_state(const State& state) {
    for (int level : state) {
        if (level < 0)
            throw invalid_argument("Error! Incorrect AbilityManager state.");
    }

    heal.reset();
    area_attack.reset();
    ranged_attack.reset();
    teleport.reset();

    levels.fill(0);

    for (int i = 0; i < (int)state.size(); i++) {
        for (int j = 0; j < state[i]; j++)
            give_ability((AbilityType)i);
    }
}