#include "random_levels.hpp"

template <int N>
bool RandomLevels<N>::has_level(int level) const {
    return level >= 1 && level <= N;
}

template <int N>
Robot* RandomLevels<N>::generate(GameField& field, mt19937& gen, int width, int height, int level) {
    RandomLevelGenerator generator(field, gen);
    return generator.generate(width, height, level);
}

template class RandomLevels<5>;