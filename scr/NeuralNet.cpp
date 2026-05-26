#include "NeuralNet.h"
#include <cmath>

void NeuralNet::compute(const Genome& g) {
    for (int a = 0; a < A_ACTION_COUNT; ++a) {
        float sum = 0.0f;
        for (int s = 0; s < S_SENSOR_COUNT; ++s) {
            int idx = a * S_SENSOR_COUNT + s;
            sum += g.weights[idx] * inputs[s];
        }
        outputs[a] = std::tanh(sum);
    }
}
