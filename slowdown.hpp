#pragma once
#include "status.hpp"

class Slowdown : public IStatus
{
private:
    int step = 0;
public:
    Slowdown(int value);
    void pass_turn();

    bool is_finished() const;
    // void add(int value);
    // bool merge(const IStatus& other);

    bool apply(Robot& robot) const override;
    void merge(const Slowdown& other);
    int get_step() const;
    StatusType get_type() const override;

    int get_parameter() const override;
};
