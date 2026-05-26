#pragma once
#include <random>

class RNG {
public:
    RNG(int seed);
    int nextInt(int min, int max);
    float nextFloat();
    bool nextBool(float probability);

private:
    std::mt19937 engine_;
};
