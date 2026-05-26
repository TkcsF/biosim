#pragma once
#include <array>
#include <cstdint>
#include "Constants.h"

struct Genome {
    std::array<float, S_SENSOR_COUNT * A_ACTION_COUNT> weights;

    void randomize();
    void mutate(float rate);
    float similarity(const Genome& other) const;
};
