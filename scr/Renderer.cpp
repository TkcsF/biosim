#include "Renderer.h"
#include "stb_image_write.h"

Renderer::Renderer(const Config& cfg)
    : cfg_(cfg)
{
    pixels_.resize(FRAME_WIDTH * FRAME_HEIGHT * 3, 255);
    buildCircleMask();
}

void Renderer::buildCircleMask() {
    int r = CREATURE_RADIUS;
    int r2 = r * r;

    for (int dy = -r; dy <= r; ++dy)
        for (int dx = -r; dx <= r; ++dx)
            if (dx*dx + dy*dy <= r2)
                circleMask_.push_back({dx, dy});
}

void Renderer::clear() {
    std::fill(pixels_.begin(), pixels_.end(), 255);
}

void Renderer::drawCreature(int x, int y, unsigned char R, unsigned char G, unsigned char B) {
    int px = x * CELL_PIXEL_SIZE + CELL_PIXEL_SIZE / 2;
    int py = y * CELL_PIXEL_SIZE + CELL_PIXEL_SIZE / 2;

    for (auto& p : circleMask_) {
        int xx = px + p.first;
        int yy = py + p.second;

        if ((unsigned)xx >= FRAME_WIDTH || (unsigned)yy >= FRAME_HEIGHT)
            continue;

        int idx = (yy * FRAME_WIDTH + xx) * 3;
        pixels_[idx] = R;
        pixels_[idx+1] = G;
        pixels_[idx+2] = B;
    }
}

void Renderer::savePNG(const std::string& path) {
    stbi_write_png(path.c_str(), FRAME_WIDTH, FRAME_HEIGHT, 3,
                   pixels_.data(), FRAME_WIDTH * 3);
}
