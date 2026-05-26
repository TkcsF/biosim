#include "Simulation.h"
#include "Config.h"
#include <iostream>

int main() {
    Config cfg;

    std::cout << "BioSim starting...\n";

    Simulation sim(cfg);

    for (int gen = 0; gen < 1000000; ++gen) {
        std::cout << "Generation " << gen << "\n";
        sim.runGeneration(gen);
    }

    return 0;
}
