#pragma once
#include <memory>
using std::unique_ptr;
using std::make_unique;

#include <stdexcept>
using std::runtime_error;

#include "shield.hpp"
#include "burning.hpp"
#include "slowdown.hpp"
#include "overload.hpp"
#include "item_pickup.hpp"


class StatusFactory {
public:
    unique_ptr<IStatus> create_status(StatusType type, int parameter) const;
};