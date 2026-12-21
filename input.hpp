#pragma once

#include "types.hpp"

#include <iostream>
#include <string>
using std::cin; 
//2
#include <limits>
using std::numeric_limits;
using std::streamsize;

// 3
#include <map>
using std::map;

#include <fstream>
using std::ifstream;
using std::string;


class Input {
private:
    bool config_loaded;
    map<Command, char> bindings;
    bool load_config();
    void set_default_controls();
public:
    Input();
    const map<Command, char>& get_bindings() const;
    bool get_config_loaded() const;

    Command read_command();

    // 2
    bool read_offset(int& dx, int& dy);
    bool read_choice(int& choice);
};