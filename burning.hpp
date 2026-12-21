#pragma once
#include "status.hpp"

class Burning : public IStatus
{
private:
    int step = 0;
    int burning_value = 20;
public:
    Burning(int value);
    int damag();
    
    bool is_finished() const;
    // void add(int value);
    // bool merge(const IStatus& other);

    // лб2-3
    bool apply(Robot& robot) const override;
    void merge(const Burning& other);
    int get_step() const;
    StatusType get_type() const override;

    int get_parameter() const override;
};