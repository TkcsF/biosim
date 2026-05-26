#include "Random.h"

RNG::RNG(int seed)
    : engine_(seed) {}

int RNG::nextInt(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);
    return dist(engine_);
}

float RNG::nextFloat() {
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);
    return dist(engine_);
}

bool RNG::nextBool(float probability) {
    return nextFloat() < probability;
}
