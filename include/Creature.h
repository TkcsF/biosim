#pragma once
#include "Genome.h"
#include "NeuralNet.h"

struct Creature {
    int x = 0;
    int y = 0;

    int lastMoveX = 0;
    int lastMoveY = 0;

    int longPopDist = 8;
    float sensors[S_SENSOR_COUNT];

    Genome genome;
    NeuralNet brain;

    void setLastMove(int dx, int dy) {
        lastMoveX = dx;
        lastMoveY = dy;
    }
};
