#pragma once

class Robot;
class GameField;
struct Position;

class IAbility {
public:
    virtual ~IAbility() = default;

    virtual int get_energy_cost() const = 0;
    virtual void upgrade() = 0;
    // virtual bool activate(Robot& user, GameField* field = nullptr, const Position* target = nullptr) = 0;
    // virtual bool can_activate(const Robot& user, const GameField* field= nullptr) const = 0;
};