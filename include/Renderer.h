#pragma once
#include <vector>
#include <string>
#include "Config.h"
#include "Constants.h"

class Renderer {
public:
    Renderer(const Config& cfg);

    void clear();
    void drawCreature(int x, int y, unsigned char R, unsigned char G, unsigned char B);
    void savePNG(const std::string& path);

private:
    Config cfg_;
    std::vector<unsigned char> pixels_;

    std::vector<std::pair<int,int>> circleMask_;
    void buildCircleMask();
};
