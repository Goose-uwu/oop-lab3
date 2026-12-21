#pragma once
#include "status.hpp"

class Overload : public IStatus {
public:
    bool apply(Robot& robot) const override;
    StatusType get_type() const override;

    int get_parameter() const override;
};