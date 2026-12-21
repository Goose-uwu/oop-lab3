#pragma once

#include <optional>
using std::optional;

#include <array>
using std::array;

#include "heal.hpp"
#include "area_attack.hpp"
#include "ranged_attack.hpp"
#include "teleport.hpp"
#include "types.hpp"

class AbilityManager {
public:
    using State = array<int, (int)AbilityType::COUNT>;
private:
    optional<Heal> heal;
    optional<AreaAttack> area_attack;
    optional<RangedAttack> ranged_attack;
    optional<Teleport> teleport;

    State levels{};
public:
    void give_ability(AbilityType type);
    IAbility* get_ability(AbilityType type);
    int get_ranged_range() const;

    bool can_activate(AbilityType type, const Robot& user);
    bool activate(AbilityType type, Robot& user, GameField& field, const Position* target = nullptr);

    State get_state() const;
    void restore_state(const State& state);
};