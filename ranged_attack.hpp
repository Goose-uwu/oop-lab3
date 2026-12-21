#pragma once
#include "ability.hpp"

class RangedAttack : public IAbility
{
private:
    int energy_cost = 30;
    int damage = 50;
    int range = 3;
public:
    int get_energy_cost() const;
    void upgrade();
    // bool activate(Robot& user, GameField* field = nullptr, const Position* target = nullptr);
    bool activate(Robot& user, GameField& field,const Position& target);
    // bool can_activate(const Robot& user, const GameField* field= nullptr) const;

    int get_range() const;
};