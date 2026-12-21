#pragma once
#include "status.hpp"
#include "item.hpp"

class ItemPickup : public IStatus {
private:
    Item item;

public:
    ItemPickup(const Item& item);
    bool apply(Robot& robot) const override;
    StatusType get_type() const override;
    
    int get_parameter() const override;
};