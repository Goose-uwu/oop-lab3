#include "fixed_levels.hpp"

FixedLevels::FixedLevels(const string& filename) {
    ifstream file(filename);

    if (!file.is_open())
        throw runtime_error("Cannot open levels file");

    int level_count;

    if (!(file >> level_count >> width >> height))
        throw runtime_error("Incorrect file header");

    if (level_count <= 0 || width <= 0 || height <= 0)
        throw runtime_error("Incorrect level parameters");

    for (int level = 0; level < level_count; level++) {
        vector<string> cells;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                string cell;
                if (!(file >> cell))
                    throw runtime_error("Not enough cells");
                cells.push_back(cell);
            }
        }
        levels.push_back(cells);
    }
    string extra;
    if (file >> extra)
        throw runtime_error("Unexpected data in levels file");
}

int FixedLevels::get_width() const {
    return width;
}

int FixedLevels::get_height() const {
    return height;
}

bool FixedLevels::has_level(int level) const {
    return level >= 1 && level <= (int)levels.size();
}

Robot* FixedLevels::generate(GameField& field, mt19937& gen, int width, int height, int level) {
    if (!has_level(level))
        throw runtime_error("Incorrect level number");

    if (width != this->width || height != this->height)
        throw runtime_error("Incorrect field size");

    Robot* player = nullptr;
    const vector<string>& cells = levels[level - 1];

    vector<Position> factories;
    vector<pair<Position, string>> statuses;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Position pos(x, y);
            const string& data = cells[y * width + x];
            std::size_t index;
            int difficulty = std::stoi(data, &index);
            string content = data.substr(index);
            Cell* cell = field.get_cell(pos);
            cell->set_difficulty(difficulty);
            if (content == "#") {
                cell->wall();
            } else if (content == "P") {
                if (player)
                    throw runtime_error("Multiple players");
                player = field.create_robot(100, 200, 20, 5, 1, 100, 5,Team::FRIEND, pos);
                if (!player)
                    throw runtime_error("Cannot create player");
                player->init_inventory();
            } else if (content == "E") {
                Robot* enemy = field.create_robot(60, 30, 10, 3, 1, 50, 0,Team::ENEMY, pos);
                if (!enemy)
                    throw runtime_error("Cannot create enemy");
                uniform_int_distribution<int> dist(0, 1);
                enemy->give_ability(dist(gen) == 0 ? AbilityType::HEAL : AbilityType::TELEPORT);
            } else if (content == "F") {
                factories.push_back(pos);
            } else if (content != ".") {
                if (content.empty() || content.size() > 2)
                    throw runtime_error("Incorrect cell content");
                statuses.emplace_back(pos, content);
            }
        }
    }
    
    for (const auto& pos : factories) {
        Factory* factory = field.create_factory(150, 100, 25, 100, Team::ENEMY, pos);
        if (!factory)
            throw runtime_error("Cannot place factory");
    }

    for (const auto& entry : statuses) {
        if (!field.is_free_cell(entry.first))
            throw runtime_error("Status on occupied cell");

        Cell* cell = field.get_cell(entry.first);
        for (char symbol : entry.second)
            cell->add_status(create_status(symbol));
    }

    if (!player)
        throw runtime_error("Player not found");
    return player;
}

unique_ptr<IStatus> FixedLevels::create_status(char symbol) const {
    StatusFactory factory;
    switch (symbol) {
        case 'H':
            return factory.create_status(StatusType::SHIELD, 20);
        case 'B':
            return factory.create_status(StatusType::BURNING, 3);
        case 'S':
            return factory.create_status(StatusType::SLOWDOWN, 1);
        case 'O':
            return factory.create_status(StatusType::OVERLOAD, 0);
        case 'h':
            return factory.create_status(StatusType::HEALTH_PICKUP, 20);
        case 'e':
            return factory.create_status(StatusType::ENERGY_PICKUP, 50);
        case 'a':
            return factory.create_status(StatusType::ATTACK_PICKUP, 10);
        default:
            throw runtime_error("Unknown status symbol");
    }
}