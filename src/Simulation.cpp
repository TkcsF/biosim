#include "Simulation.h"
#include "Renderer.h"
#include "Logging.h"
#include "Utils.h"
#include <algorithm>
#include <filesystem>

Simulation::Simulation(const Config& cfg)
    : cfg_(cfg), rng(cfg.seed)
{
    grid_.assign(GRID_HEIGHT, std::vector<int>(GRID_WIDTH, -1));

    creatures_.resize(cfg_.population);

    for (int i = 0; i < cfg_.population; ++i) {
        Creature& c = creatures_[i];
        c.genome.randomize();

        while (true) {
            int x = rng.nextInt(0, GRID_WIDTH - 1);
            int y = rng.nextInt(0, GRID_HEIGHT - 1);
            if (grid_[y][x] == -1) {
                grid_[y][x] = i;
                c.x = x;
                c.y = y;
                break;
            }
        }
    }

    std::filesystem::create_directories(cfg_.outputDir);
    std::filesystem::create_directories(cfg_.tempFramesDir);
    std::filesystem::create_directories(cfg_.videosDir);
}

bool Simulation::isInside(int x, int y) const {
    return (x >= 0 && x < GRID_WIDTH && y >= 0 && y < GRID_HEIGHT);
}

bool Simulation::isEmpty(int x, int y) const {
    return grid_[y][x] == -1;
}

void Simulation::buildPrefixGrid() {
    popGrid_.assign(GRID_HEIGHT, std::vector<int>(GRID_WIDTH, 0));

    for (int y = 0; y < GRID_HEIGHT; ++y)
        for (int x = 0; x < GRID_WIDTH; ++x)
            popGrid_[y][x] = (grid_[y][x] != -1);

    prefix_.assign(GRID_HEIGHT, std::vector<int>(GRID_WIDTH, 0));

    for (int y = 0; y < GRID_HEIGHT; ++y) {
        int rowSum = 0;
        for (int x = 0; x < GRID_WIDTH; ++x) {
            rowSum += popGrid_[y][x];
            prefix_[y][x] = rowSum;
            if (y > 0)
                prefix_[y][x] += prefix_[y-1][x];
        }
    }
}

int Simulation::rectSum(int x1, int y1, int x2, int y2) {
    x1 = std::max(0, std::min(GRID_WIDTH-1, x1));
    y1 = std::max(0, std::min(GRID_HEIGHT-1, y1));
    x2 = std::max(0, std::min(GRID_WIDTH-1, x2));
    y2 = std::max(0, std::min(GRID_HEIGHT-1, y2));

    if (x1 > x2) std::swap(x1, x2);
    if (y1 > y2) std::swap(y1, y2);

    int A = prefix_[y2][x2];
    int B = (y1 > 0) ? prefix_[y1-1][x2] : 0;
    int C = (x1 > 0) ? prefix_[y2][x1-1] : 0;
    int D = (x1 > 0 && y1 > 0) ? prefix_[y1-1][x1-1] : 0;

    return A - B - C + D;
}

void Simulation::buildNeighborCache() {
    neighborCache_.assign(cfg_.population, {false,false,false,false});

    for (int i = 0; i < cfg_.population; ++i) {
        Creature& c = creatures_[i];
        int x = c.x;
        int y = c.y;

        neighborCache_[i][0] = (!isInside(x-1, y) || !isEmpty(x-1, y));
        neighborCache_[i][1] = (!isInside(x+1, y) || !isEmpty(x+1, y));
        neighborCache_[i][2] = (!isInside(x, y-1) || !isEmpty(x, y-1));
        neighborCache_[i][3] = (!isInside(x, y+1) || !isEmpty(x, y+1));
    }
}

void Simulation::computeSensors(int idx) {
    Creature& c = creatures_[idx];
    int x = c.x;
    int y = c.y;

    // Population density
    int R = 5;
    int sum = rectSum(x-R, y-R, x+R, y+R) - 1;
    float maxPop = float((2*R+1)*(2*R+1) - 1);
    c.sensors[S_POP_DENSITY] = sum / maxPop;

    // LR gradient
    int left  = rectSum(x-32, y, x-1, y);
    int right = rectSum(x+1, y, x+32, y);
    c.sensors[S_POP_LR] = float(right - left) / float(right + left + 1);

    // Forward gradient
    int fdx = c.lastMoveX;
    int fdy = c.lastMoveY;
    if (fdx == 0 && fdy == 0) fdy = -1;

    int fx1 = x + fdx;
    int fy1 = y + fdy;
    int fx2 = x + fdx * 32;
    int fy2 = y + fdy * 32;

    int bx1 = x - fdx;
    int by1 = y - fdy;
    int bx2 = x - fdx * 32;
    int by2 = y - fdy * 32;

    int fwd = rectSum(fx1, fy1, fx2, fy2);
    int back = rectSum(bx1, by1, bx2, by2);

    c.sensors[S_POP_FWD] = float(fwd - back) / float(fwd + back + 1);

    // Long-range population
    int L = c.longPopDist;
    int longPop = rectSum(x+fdx, y+fdy, x+fdx*L, y+fdy*L);
    c.sensors[S_POP_LONG_FWD] = float(longPop) / float(L);

    // Blockage LR
    bool leftBlocked  = neighborCache_[idx][0];
    bool rightBlocked = neighborCache_[idx][1];
    c.sensors[S_BLOCK_LR] = (rightBlocked ? 1.0f : 0.0f)
                           - (leftBlocked  ? 1.0f : 0.0f);

    // Blockage forward
    bool fwdBlocked = false;
    if (fdx == 1)  fwdBlocked = neighborCache_[idx][1];
    if (fdx == -1) fwdBlocked = neighborCache_[idx][0];
    if (fdy == -1) fwdBlocked = neighborCache_[idx][2];
    if (fdy == 1)  fwdBlocked = neighborCache_[idx][3];
    c.sensors[S_BLOCK_FWD] = fwdBlocked ? 1.0f : 0.0f;

    // Long-range blockage
    float lb = -1.0f;
    for (int d = 1; d <= L; ++d) {
        int xx = x + fdx * d;
        int yy = y + fdy * d;
        if (!isInside(xx, yy) || !isEmpty(xx, yy)) {
            lb = 1.0f - float(d - 1) / float(L);
            break;
        }
    }
    c.sensors[S_BLOCK_LONG_FWD] = lb;

    // Border distance
    int dist = std::min({x, GRID_WIDTH-1-x, y, GRID_HEIGHT-1-y});
    c.sensors[S_BORDER_DIST] = float(dist) / float(GRID_WIDTH/2);

    // Genetic similarity (to nearest neighbor)
    c.sensors[S_GENETIC_SIM] = 0.0f; // optional
}

void Simulation::moveCreature(int idx, int dx, int dy) {
    Creature& c = creatures_[idx];

    bool blocked = false;
    if (dx == 1)  blocked = neighborCache_[idx][1];
    if (dx == -1) blocked = neighborCache_[idx][0];
    if (dy == -1) blocked = neighborCache_[idx][2];
    if (dy == 1)  blocked = neighborCache_[idx][3];

    if (blocked) {
        c.setLastMove(0,0);
        return;
    }

    int nx = c.x + dx;
    int ny = c.y + dy;

    if (!isInside(nx, ny) || !isEmpty(nx, ny)) {
        c.setLastMove(0,0);
        return;
    }

    grid_[c.y][c.x] = -1;
    grid_[ny][nx] = idx;

    c.x = nx;
    c.y = ny;
    c.setLastMove(dx, dy);
}

void Simulation::applyActions(int idx) {
    Creature& c = creatures_[idx];
    auto& out = c.brain.outputs;

    // Move LR
    if (out[A_MOVE_LR] > 0.3f) moveCreature(idx, 1, 0);
    else if (out[A_MOVE_LR] < -0.3f) moveCreature(idx, -1, 0);

    // Move forward
    if (out[A_MOVE_FWD] > 0.3f) {
        int dx = c.lastMoveX;
        int dy = c.lastMoveY;
        if (dx == 0 && dy == 0) dy = -1;
        moveCreature(idx, dx, dy);
    }

    // Set LPD
    int newLPD = int((out[A_SET_LPD] + 1.0f) * 0.5f * (LPD_MAX - LPD_MIN)) + LPD_MIN;
    c.longPopDist = std::clamp(newLPD, LPD_MIN, LPD_MAX);
}

void Simulation::runStep(int step) {
    buildPrefixGrid();
    buildNeighborCache();

    for (int i = 0; i < cfg_.population; ++i) {
        computeSensors(i);
        creatures_[i].brain.compute(creatures_[i].genome);
        applyActions(i);
    }

    if (step % cfg_.captureEvery == 0)
        renderFrame(0, step);
}

void Simulation::runGeneration(int gen) {
    for (int step = 0; step < cfg_.stepsPerGeneration; ++step)
        runStep(step);

    reproduce();
}

void Simulation::reproduce() {
    // Simple elitism: keep best 10%
    int eliteCount = cfg_.population / 10;

    std::vector<std::pair<float,int>> scores;
    scores.reserve(cfg_.population);

    for (int i = 0; i < cfg_.population; ++i) {
        float score = creatures_[i].y; // simple fitness
        scores.push_back({score, i});
    }

    std::sort(scores.begin(), scores.end(),
              [](auto& a, auto& b){ return a.first > b.first; });

    std::vector<Creature> newPop(cfg_.population);

    for (int i = 0; i < eliteCount; ++i)
        newPop[i] = creatures_[scores[i].second];

    for (int i = eliteCount; i < cfg_.population; ++i) {
        int parent = scores[rng.nextInt(0, eliteCount-1)].second;
        newPop[i] = creatures_[parent];
        newPop[i].genome.mutate(0.05f);
    }

    creatures_ = newPop;

    // Reset grid
    grid_.assign(GRID_HEIGHT, std::vector<int>(GRID_WIDTH, -1));

    for (int i = 0; i < cfg_.population; ++i) {
        while (true) {
            int x = rng.nextInt(0, GRID_WIDTH - 1);
            int y = rng.nextInt(0, GRID_HEIGHT - 1);
            if (grid_[y][x] == -1) {
                grid_[y][x] = i;
                creatures_[i].x = x;
                creatures_[i].y = y;
                creatures_[i].setLastMove(0,0);
                break;
            }
        }
    }
}

void Simulation::renderFrame(int gen, int step) {
    static Renderer renderer(cfg_);
    renderer.clear();

    for (auto& c : creatures_) {
        renderer.drawCreature(c.x, c.y, 0, 255, 0);
    }

    std::string filename = cfg_.tempFramesDir + "/frame_" +
        zeroPadInt(step, 5) + ".png";

    renderer.savePNG(filename);
}
