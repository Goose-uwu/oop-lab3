#pragma once
#include <fstream>
using std::ifstream;
using std::ostream;
using std::istream;

#include <memory>
using std::unique_ptr;

#include <string>
using std::string;

#include <stdexcept>
using std::ofstream;
using std::runtime_error;

#include "game_control.hpp"
#include "status_factory.hpp"

class SaveManager {
private:
    void save_cells(ostream& file, GameField& field);
    void save_robots(ostream& file, GameField& field);
    void save_factories(ostream& file, GameField& field);
    
    void expect(istream& file, const string& expected);
    void load_cells(istream& file, GameField& field);
    void load_robots(istream& file, GameField& field);
    void load_factories(istream& file, GameField& field);
public:
    struct LoadedGame {
    int mode;
    int level;
    unique_ptr<GameController> controller;
    };
    
    void save(const string& filename, int mode, int level, GameController& game);
    LoadedGame load(const string& filename);
};
