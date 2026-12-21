#pragma once
#include "ability.hpp"

class Teleport : public IAbility{
private:
    int energy_cost = 80;
    int range = 5;
public:
    int get_energy_cost() const;
    void upgrade();
    // bool activate(Robot& user, GameField* field = nullptr, const Position* target = nullptr);
    bool activate(Robot& user, GameField& field,const Position& target);
    bool can_activate(const Robot& user, const GameField* field= nullptr) const;
};