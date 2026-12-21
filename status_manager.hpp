#pragma once
#include <optional>
using std::optional;

#include "shield.hpp"
#include "burning.hpp"
#include "slowdown.hpp"
#include "overload.hpp"

class StatusManager {
private:
    optional<Shield> shield;
    std::optional<Burning> burning;
    std::optional<Slowdown> slowdown;
    std::optional<Overload> overload;

public:
    bool add_shield(const Shield& other);
    int get_shield() const;
    int absorb_damage(int damage);

    bool add_burning(const Burning& other);
    int process_burning();

    bool add_slowdown(const Slowdown& other);
    void process_slowdown();
    bool has_slowdown() const;

    void add_overload();
    bool consume_overload();

    // 3
    struct State {
        int shield;
        int burning;
        int slowdown;
        bool overload;
    };

    State get_state() const;
    void restore_state(const State& state);
};