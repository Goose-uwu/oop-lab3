#pragma once
#include "ability.hpp"

class Robot;

class Heal : public IAbility{
private:
    int heal_value = 15;
    int energy_cost =  20;
public:
    int get_energy_cost() const;
    void upgrade();
    // bool activate(Robot& user, GameField* field  = nullptr, const Position* target = nullptr);
    // bool can_activate(const Robot& user, const GameField* field= nullptr) const;
    bool activate(Robot& user);
    bool can_activate(const Robot& user) const;
};

