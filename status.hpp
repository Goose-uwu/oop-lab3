#pragma once
#include "types.hpp"

class Robot;

class IStatus {
public:
    virtual ~IStatus() = default;

    // virtual bool is_finished() const = 0;
    // virtual void add(int value) = 0;
    // virtual bool merge(const IStatus& other) = 0;

    // лб2-3
    virtual bool apply(Robot& robot) const = 0;
    virtual StatusType get_type() const = 0;
    
    virtual int get_parameter() const = 0;
};