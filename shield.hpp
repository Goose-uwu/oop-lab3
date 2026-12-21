#pragma once
#include "status.hpp"

class Shield : public IStatus
{
private:
    int shield_value = 0;
public:
    Shield(int value);
    int absorb_damage(int damage);

    bool is_finished() const;

    // void add(int value);
    // bool merge(const IStatus& other);
    
    int get_value() const;

    // лб2-3
    bool apply(Robot& robot) const override;
    void merge(const Shield& other);
    StatusType get_type() const override;

    int get_parameter() const override;
};