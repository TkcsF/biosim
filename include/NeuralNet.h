#pragma once
#include <array>
#include "Constants.h"
#include "Genome.h"

struct NeuralNet {
    std::array<float, S_SENSOR_COUNT> inputs;
    std::array<float, A_ACTION_COUNT> outputs;

    void compute(const Genome& g);
};
