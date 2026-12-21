#include "endless_levels.hpp"

bool EndlessLevels::has_level(int level) const {
    return level >= 1;
}

Robot* EndlessLevels::generate(GameField& field, mt19937& gen,int width, int height, int level) {
    RandomLevelGenerator generator(field, gen);
    return generator.generate(width, height, level);
}