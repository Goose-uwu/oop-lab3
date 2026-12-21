#include "input.hpp"

// Command Input::read_command(){
//     Command res = Command::INVALID;
//     char command;
//     if (!(cin >> command))
//         return res;

//     command = toupper(command);
//     switch (command) {
//         case 'W':
//             res = Command::UP;
//             break;

//         case 'A':
//             res = Command::LEFT;
//             break;

//         case 'S':
//             res = Command::DOWN;
//             break;

//         case 'D':
//             res = Command::RIGHT;
//             break;

//         case 'E':
//             res = Command::END_TURN;
//             break;
//         // 2
//         case 'H':
//             res = Command::HEAL;
//             break;

//         case 'R':
//             res = Command::RANGED_ATTACK;
//             break;

//         case 'T':
//             res = Command::TELEPORT;
//             break;

//         case 'F':
//             res = Command::AREA_ATTACK;
//             break;

//         case 'I':
//             res = Command::INVENTORY;
//             break;
//         case 'V':
//             res = Command::CHANGE_VIEW;
//             break;
//     }
//     return res;
// };


bool Input::read_offset(int& dx, int& dy) {
    bool res = true;
    int x, y;
    if (!(cin >> x >> y)) {
        if (!cin.eof()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        res = false;
    }
    if (res) {
        dx = x;
        dy = y;
    }
    return res;
}

bool Input::read_choice(int& choice) {
    bool res = false;
    bool end = false;
    int x;

    while (!(cin >> x) && !end) {
        if (cin.eof())
            end = true;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    if (!end) {
        choice = x;
        res = true;
    }
    
    return res;
}


bool Input::load_config() {
    ifstream file("controls.txt");
    if (!file.is_open())
        return false;

    const map<string, Command> command_names = {
        {"UP", Command::UP},
        {"DOWN", Command::DOWN},
        {"LEFT", Command::LEFT},
        {"RIGHT", Command::RIGHT},
        {"END_TURN", Command::END_TURN},
        {"HEAL", Command::HEAL},
        {"AREA_ATTACK", Command::AREA_ATTACK},
        {"TELEPORT", Command::TELEPORT},
        {"RANGED_ATTACK", Command::RANGED_ATTACK},
        {"INVENTORY", Command::INVENTORY},
        {"CHANGE_VIEW", Command::CHANGE_VIEW},
        {"SAVE", Command::SAVE},
        {"LOAD", Command::LOAD},
        {"EXIT_TO_MENU", Command::EXIT_TO_MENU},
    };

    map<Command, char> loaded;
    string name, key;

    while (file >> name) {
        if (!(file >> key) || command_names.count(name) == 0 || key.size() != 1)
            return false;

        Command com = command_names.at(name);
        char symbol = toupper(static_cast<unsigned char>(key[0]));

        // Проверка повторения команды
        if (loaded.count(com) != 0)
            return false;

        // Проверка повторения клавиши
        for (const auto& entry : loaded) {
            if (entry.second == symbol)
                return false;
        }

        // Добавление пары
        loaded[com] = symbol;
    }

    if (!file.eof() || file.bad() || loaded.size() != command_names.size())
        return false;

    bindings = loaded;
    return true;
}

Input::Input() {
    config_loaded = load_config();

    if (!config_loaded) {
        bindings = {
            {Command::UP, 'W'},
            {Command::DOWN, 'S'},
            {Command::LEFT, 'A'},
            {Command::RIGHT, 'D'},
            {Command::END_TURN, 'E'},
            {Command::HEAL, 'H'},
            {Command::AREA_ATTACK, 'F'},
            {Command::TELEPORT, 'T'},
            {Command::RANGED_ATTACK, 'R'},
            {Command::INVENTORY, 'I'},
            {Command::CHANGE_VIEW, 'V'},
            {Command::SAVE, 'K'},
            {Command::LOAD, 'L'},
            {Command::EXIT_TO_MENU, 'Q'},
        };
    }
}

bool Input::get_config_loaded() const {
    return config_loaded;
}

Command Input::read_command() {
    Command res = Command::INVALID;
    char com;
    if (!(cin >> com))
        return res;
    com = toupper(static_cast<unsigned char>(com));
    for (const auto& entry : bindings){
        if (com  == entry.second)
            res = entry.first;
    }
    return res;
};

const map<Command, char>& Input::get_bindings() const{
    return bindings;
};