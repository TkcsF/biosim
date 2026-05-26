#pragma once
#include <string>

struct Config {
    int population = 3000;
    int stepsPerGeneration = 300;
    int captureEvery = 1;

    std::string outputDir = "output";
    std::string tempFramesDir = "output/temp_frames";
    std::string videosDir = "output/videos";

    int seed = 123456;

    Config() = default;
};
