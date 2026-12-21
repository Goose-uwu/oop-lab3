#pragma once
#include "ability.hpp"


class AreaAttack : public IAbility{
private:
    int radius = 1;
    int energy_cost =  40;
public:
    int get_energy_cost() const;
    void upgrade();
    // bool activate(Robot& user, GameField* field = nullptr, const Position* target = nullptr) override;
    bool activate(Robot& user, GameField& field);
    // bool can_activate(const Robot& user, const GameField* field= nullptr) const override;
};
