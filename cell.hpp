#pragma once

#include <stdexcept>
using std::invalid_argument;

#include <vector>
using std::vector;

#include <memory>
using std::unique_ptr;

#include "position.hpp"
#include "status.hpp"

// 
#include "item.hpp"

class Cell
{
private:
    Position pos;
    bool blocked;
    int difficulty;
    bool occupied;

    // 2
    vector<unique_ptr<IStatus>> statuses;
    // vector<Item> items;
public:
    Cell(Position position, bool blocked, int difficulty);

    Position get_position() const;
    bool is_blocked() const;
    int get_difficulty() const;
    bool is_occupied() const;

    void occupy();
    void free();
    void wall();

    // 2
    void add_status(unique_ptr<IStatus> status);
    int get_status_count() const;
    // unique_ptr<IStatus> take_status(int ind);
    const IStatus* get_status(int index) const;
    
    // void add_item(const Item& item);
    // const Item* get_item() const;
    // void remove_item();

    // лб2-3
    bool apply_status(int ind, Robot& robot);
    void set_difficulty(int value);
};
