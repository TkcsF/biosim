#pragma once
#include <vector>
#include <array>
#include "Config.h"
#include "Creature.h"
#include "Random.h"
#include "Constants.h"

class Simulation {
public:
    Simulation(const Config& cfg);

    void runGeneration(int gen);
    void runStep(int step);
    void computeSensors(int idx);
    void applyActions(int idx);
    void reproduce();

private:
    Config cfg_;
    RNG rng;

    std::vector<Creature> creatures_;
    std::vector<std::vector<int>> grid_; // -1 = empty, else creature index

    // Prefix grid
    std::vector<std::vector<int>> popGrid_;
    std::vector<std::vector<int>> prefix_;
    void buildPrefixGrid();
    int rectSum(int x1, int y1, int x2, int y2);

    // Neighbor cache
    std::vector<std::array<bool,4>> neighborCache_;
    void buildNeighborCache();

    // Helpers
    bool isInside(int x, int y) const;
    bool isEmpty(int x, int y) const;
    void moveCreature(int idx, int dx, int dy);

    // Rendering
    void renderFrame(int gen, int step);
};
