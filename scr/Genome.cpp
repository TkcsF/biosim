#include "Genome.h"
#include "Random.h"
#include "Utils.h"
#include <cmath>

extern RNG rng;

void Genome::randomize() {
    for (auto& w : weights)
        w = rng.nextFloat() * 2.0f - 1.0f;
}

void Genome::mutate(float rate) {
    for (auto& w : weights) {
        if (rng.nextBool(rate)) {
            float delta = (rng.nextFloat() * 2.0f - 1.0f) * 0.2f;
            w += delta;
            if (w > 1.0f) w = 1.0f;
            if (w < -1.0f) w = -1.0f;
        }
    }
}

float Genome::similarity(const Genome& other) const {
    float sum = 0.0f;
    for (size_t i = 0; i < weights.size(); ++i) {
        float d = weights[i] - other.weights[i];
        sum += d * d;
    }
    return 1.0f / (1.0f + std::sqrt(sum));
}
