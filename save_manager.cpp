#include "save_manager.hpp"

void SaveManager::save_cells(ostream& file, GameField& field) {
    file << "CELLS\n";

    for (int y = 0; y < field.get_height(); y++) {
        for (int x = 0; x < field.get_width(); x++) {
            Cell* cell = field.get_cell({x, y});
            bool wall = cell->is_blocked() && !cell->is_occupied();
            file << cell->get_difficulty() << " " << wall << " "<< cell->get_status_count();
            for (int i = 0; i < cell->get_status_count(); i++) {
                const IStatus* status = cell->get_status(i);
                file << " " << (int)status->get_type()<< " " << status->get_parameter();
            }

            file << "\n";
        }
    }
}

void SaveManager::save_robots(ostream& file, GameField& field) {
    auto robots = field.get_robots();
    file << "ROBOTS " << robots.size() << "\n";
    for (Robot* robot : robots) {
        const Position* pos = field.get_robot_position(robot);
        Robot::State state = robot->get_state();

        file << pos->get_x() << " " << pos->get_y() << "\n";

        file << state.max_hp << " " << state.hp << " " \
                << state.max_energy << " " << state.energy << " " \
                << state.attack << " " \
                << state.max_speed << " " << state.speed << " " \
                << state.rank << " " << state.exp << " " \
                << state.exp_next_rank << " " \
                << state.visibility << " " \
                << state.count_ability_upgrades << " " \
                << state.next_attack_bonus << " " \
                << (int)state.team << "\n";
        for (int level : state.abilities)
            file << level << " ";
        file << "\n";
        file << state.statuses.shield << " " << state.statuses.burning << " " << state.statuses.slowdown << " " << state.statuses.overload << "\n";
        file << state.inventory.has_value();

        if (state.inventory) {
            for (int count : state.inventory.value())
                file << " " << count;
        }
        file << "\n";
    }
}

void SaveManager::save_factories(ostream& file, GameField& field) {
    auto factories = field.get_factorys();
    file << "FACTORIES " << factories.size() << "\n";

    for (Factory* factory : factories) {
        const Position* pos = field.get_factory_position(factory);
        Factory::State state = factory->get_state();

        file << pos->get_x() << " " << pos->get_y() << "\n";

        file << state.max_hp << " " << state.hp << " " \
                << state.max_energy << " " << state.energy << " " \
                << state.energy_restore << " " \
                << state.spawn_cost << " " \
                << (int)state.team << "\n"; 
    }
}

void SaveManager::save(const string& filename, int mode, int level, GameController& game) {
    std::ofstream file(filename);

    if (!file)
        throw runtime_error("Error! Failed to open save file.");

    GameField& field = game.get_field();
    const Position* pos = field.get_robot_position(game.get_player());

    if (!pos)
        throw runtime_error("Error! Player not found.");

    file << "MODE " << mode << "\n";
    file << "LEVEL " << level << "\n";
    file << "SIZE " << field.get_width() << " " << field.get_height() << "\n";
    file << "PLAYER " << pos->get_x() << " " << pos->get_y() << "\n";

    save_cells(file, field);
    save_robots(file, field);
    save_factories(file, field);
    file.close();
    if (!file)
        throw runtime_error("Error! Failed to write save file.");
}

void SaveManager::expect(istream& file, const string& expected) {
    string word;

    if (!(file >> word) || word != expected)
        throw runtime_error("Error! Expected " + expected);
}

void SaveManager::load_cells(istream& file, GameField& field) {
    expect(file, "CELLS");
    StatusFactory factory;
    for (int y = 0; y < field.get_height(); y++) {
        for (int x = 0; x < field.get_width(); x++) {
            int difficulty, wall, count;
            if (!(file >> difficulty >> wall >> count) || difficulty <= 0 || (wall != 0 && wall != 1) || count < 0 || count > 2 || (wall && count > 0))
                throw runtime_error("Error! Incorrect cell data.");

            Cell* cell = field.get_cell({x, y});
            cell->set_difficulty(difficulty);
            if (wall)
                cell->wall();

            for (int i = 0; i < count; i++) {
                int type, parameter;
                if (!(file >> type >> parameter)  || type < 0 || type >= (int)StatusType::COUNT)
                    throw runtime_error("Error! Incorrect status data.");
                cell->add_status(factory.create_status((StatusType)type, parameter));
            }
        }
    }
}

void SaveManager::load_robots(istream& file, GameField& field) {
    expect(file, "ROBOTS");

    int count;
    if (!(file >> count) || count <= 0)
        throw runtime_error("Error! Incorrect robot count.");

    for (int i = 0; i < count; i++) {
        Robot::State state{};
        int x, y, team;

        if (!(file >> x >> y
            >> state.max_hp >> state.hp \
            >> state.max_energy >> state.energy \
            >> state.attack \
            >> state.max_speed >> state.speed \
            >> state.rank >> state.exp \
            >> state.exp_next_rank \
            >> state.visibility \
            >> state.count_ability_upgrades \
            >> state.next_attack_bonus >> team))
            throw runtime_error("Error! Incorrect robot data.");

        if (team != (int)Team::FRIEND && team != (int)Team::ENEMY)
            throw runtime_error("Error! Incorrect robot team.");

        state.team = (Team)team;

        for (int& level : state.abilities) {
            if (!(file >> level))
                throw runtime_error("Error! Incorrect ability data.");
        }

        int overload;
        if (!(file >> state.statuses.shield >> state.statuses.burning >> state.statuses.slowdown >> overload) || (overload != 0 && overload != 1))
            throw runtime_error("Error! Incorrect robot statuses.");
        state.statuses.overload = overload;

        int has_inventory;
        if (!(file >> has_inventory) || (has_inventory != 0 && has_inventory != 1))
            throw runtime_error("Error! Incorrect inventory data.");

        if (has_inventory) {
            state.inventory.emplace();
            for (int& count : state.inventory.value()) {
                if (!(file >> count))
                    throw runtime_error("Error! Incorrect item count.");
            }
        }

        Robot* robot = field.create_robot(state.max_hp,state.max_energy,state.attack,state.max_speed,state.rank,state.exp_next_rank,state.visibility,state.team,{x, y});
        if (!robot)
            throw runtime_error("Error! Failed to restore robot.");
        robot->restore_state(state);
    }
}

void SaveManager::load_factories(istream& file, GameField& field) {
    expect(file, "FACTORIES");
    int count;
    if (!(file >> count) || count < 0)
        throw runtime_error("Error! Incorrect factory count.");

    for (int i = 0; i < count; i++) {
        Factory::State state{};
        int x, y, team;

        if (!(file >> x >> y \
            >> state.max_hp >> state.hp \
            >> state.max_energy >> state.energy \
            >> state.energy_restore \
            >> state.spawn_cost >> team))
            throw runtime_error("Error! Incorrect factory data.");

        if (team != (int)Team::FRIEND && team != (int)Team::ENEMY)
            throw runtime_error("Error! Incorrect factory team.");

        state.team = (Team)team;

        Factory* factory = field.create_factory(state.max_hp, state.max_energy,state.energy_restore, state.spawn_cost,state.team, {x, y});
        if (!factory)
            throw runtime_error("Error! Failed to restore factory.");
        factory->restore_state(state.hp, state.energy);
    }
}

SaveManager::LoadedGame SaveManager::load(const string& filename) {
    ifstream file(filename);
    if (!file)
        throw runtime_error("Error! Failed to open save file.");

    int mode, level, width, height, x, y;
    expect(file, "MODE");
    if (!(file >> mode) || mode < 1 || mode > 3)
        throw runtime_error("Error! Incorrect game mode.");

    expect(file, "LEVEL");
    if (!(file >> level) || level < 1)
        throw runtime_error("Error! Incorrect level.");

    expect(file, "SIZE");
    if (!(file >> width >> height) || width < 5 || height < 5)
        throw runtime_error("Error! Incorrect field size.");

    expect(file, "PLAYER");
    if (!(file >> x >> y))
        throw runtime_error("Error! Incorrect player position.");

    GameField field(width, height);
    Position player_pos{x, y};

    if (!field.is_inside(player_pos))
        throw runtime_error("Error! Player outside field.");

    load_cells(file, field);
    load_robots(file, field);
    load_factories(file, field);

    string extra;
    if (file >> extra || file.bad() || !file.eof())
        throw runtime_error("Error! Incorrect end of save file.");

    auto controller = make_unique<GameController>(move(field), player_pos);
    return {mode, level, move(controller)};
}