#pragma once
#include "random_level_generator.hpp"

template <int N>
class RandomLevels {
public:
    bool has_level(int level) const;
    Robot* generate(GameField& field, mt19937& gen,int width, int height, int level);
};