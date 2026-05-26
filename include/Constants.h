#pragma once

// Grid size
static const int GRID_WIDTH  = 128;
static const int GRID_HEIGHT = 128;

// Rendering
static const int CELL_PIXEL_SIZE = 8;
static const int FRAME_WIDTH  = GRID_WIDTH * CELL_PIXEL_SIZE;
static const int FRAME_HEIGHT = GRID_HEIGHT * CELL_PIXEL_SIZE;
static const int CREATURE_RADIUS = 6;

// Sensors
enum SensorIndex {
    S_POP_DENSITY,
    S_POP_LR,
    S_POP_FWD,
    S_POP_LONG_FWD,
    S_BLOCK_LR,
    S_BLOCK_FWD,
    S_BLOCK_LONG_FWD,
    S_BORDER_DIST,
    S_GENETIC_SIM,
    S_SENSOR_COUNT
};

// Actions
enum ActionIndex {
    A_MOVE_LR,
    A_MOVE_FWD,
    A_SET_LPD,
    A_OSCILLATOR,
    A_ACTION_COUNT
};

// Long-range population distance
static const int LPD_MIN = 4;
static const int LPD_MAX = 32;
