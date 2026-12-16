#include "textures.hpp"
#include "math_types.hpp"

#include <GL/glu.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace aurelia {
namespace {

ProceduralTextures gTextures;
bool gInitialized = false;

GLuint uploadTextureRGB(int width, int height, const std::vector<uint8_t>& rgb) {
    GLuint id = 0;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, width, height, GL_RGB, GL_UNSIGNED_BYTE, rgb.data());
    glBindTexture(GL_TEXTURE_2D, 0);
    return id;
}

void writePixel(std::vector<uint8_t>& buf, int w, int x, int y, float r, float g, float b) {
    const size_t idx = static_cast<size_t>((y * w + x) * 3);
    buf[idx + 0] = static_cast<uint8_t>(clamp01(r) * 255.0f);
    buf[idx + 1] = static_cast<uint8_t>(clamp01(g) * 255.0f);
    buf[idx + 2] = static_cast<uint8_t>(clamp01(b) * 255.0f);
}

GLuint makeLimestoneTexture() {
    const int S = 256;
    std::vector<uint8_t> buf(S * S * 3);
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            float u = static_cast<float>(x) / S;
            float v = static_cast<float>(y) / S;
            float n = fbm2D(u * 8.0f, v * 8.0f, 4);
            float vein = std::sin((u * 3.0f + n * 1.4f) * PI * 2.0f) * 0.5f + 0.5f;
            float base = 0.88f + 0.08f * n + 0.03f * vein;
            // Subtle ashlar stone block joints (4 rows x 2 cols per tile)
            int row = static_cast<int>(v * 4.0f);
            float rowPos = std::fmod(v * 4.0f, 1.0f);
            float colShift = (row % 2) * 0.5f;
            float colPos = std::fmod(u * 2.0f + colShift, 1.0f);
            if (rowPos < 0.028f || colPos < 0.018f) {
                base *= 0.87f;
            }
            // Slight per-block tone variation
            float blockHash = hash2D(static_cast<int>(u * 2.0f + colShift), row);
            base *= (0.96f + 0.06f * blockHash);
            writePixel(buf, S, x, y, base, base * 0.985f, base * 0.955f);
        }
    }
    return uploadTextureRGB(S, S, buf);
}

GLuint makeGrassTexture() {
    const int S = 256;
    std::vector<uint8_t> buf(S * S * 3);
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            float u = static_cast<float>(x) / S;
            float v = static_cast<float>(y) / S;
            float coarse = fbm2D(u * 10.0f, v * 10.0f, 4);
            float fine = valueNoise2D(u * 48.0f, v * 48.0f);
            // Subtle manicured lawn mowing stripes
            float stripe = 0.94f + 0.06f * std::sin(u * PI * 4.0f);
            float g = (0.76f + 0.16f * coarse + 0.08f * fine) * stripe;
            float r = g * 0.88f;
            float b = g * 0.82f;
            writePixel(buf, S, x, y, r, g, b);
        }
    }
    return uploadTextureRGB(S, S, buf);
}

GLuint makePavingTexture() {
    const int S = 256;
    std::vector<uint8_t> buf(S * S * 3);
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            float u = static_cast<float>(x) / S;
            float v = static_cast<float>(y) / S;
            int rows = 6, cols = 4;
            int row = static_cast<int>(v * rows);
            float rv = std::fmod(v * rows, 1.0f);
            float shift = (row % 2) * 0.5f;
            int col = static_cast<int>(std::floor(u * cols + shift));
            float cu = std::fmod(u * cols + shift, 1.0f);
            float grain = fbm2D(u * 14.0f, v * 14.0f, 3);
            float blockTone = 0.84f + 0.14f * hash2D(col, row);
            float val = blockTone * (0.88f + 0.12f * grain);
            if (rv < 0.065f || cu < 0.045f) {
                val = 0.56f + 0.08f * grain;  // Mortar joint
            }
            writePixel(buf, S, x, y, val * 1.02f, val * 0.99f, val * 0.93f);
        }
    }
    return uploadTextureRGB(S, S, buf);
}

GLuint makeWoodTexture() {
    const int S = 256;
    std::vector<uint8_t> buf(S * S * 3);
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            float u = static_cast<float>(x) / S;
            float v = static_cast<float>(y) / S;
            float n = fbm2D(u * 4.0f, v * 22.0f, 4);
            float rings = std::sin((v * 18.0f + n * 3.5f) * PI);
            float plank = std::fmod(u * 6.0f, 1.0f);
            float plankTone = 0.92f + 0.08f * hash2D(static_cast<int>(u * 6.0f), 7);
            float shade = (0.76f + 0.16f * (rings * 0.5f + 0.5f) + 0.06f * n) * plankTone;
            if (plank < 0.035f) shade *= 0.60f;
            writePixel(buf, S, x, y, shade, shade * 0.92f, shade * 0.82f);
        }
    }
    return uploadTextureRGB(S, S, buf);
}

GLuint makeRoofSlateTexture() {
    const int S = 256;
    std::vector<uint8_t> buf(S * S * 3);
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            float u = static_cast<float>(x) / S;
            float v = static_cast<float>(y) / S;
            int rows = 8, cols = 6;
            int row = static_cast<int>(v * rows);
            float rv = std::fmod(v * rows, 1.0f);
            float shift = (row % 2) * 0.5f;
            int col = static_cast<int>(std::floor(u * cols + shift));
            float cu = std::fmod(u * cols + shift, 1.0f);
            float grain = fbm2D(u * 18.0f, v * 18.0f, 3);
            float shade = (0.78f + 0.18f * hash2D(col, row)) * (0.86f + 0.14f * grain);
            if (rv < 0.06f || cu < 0.03f) shade *= 0.65f;
            writePixel(buf, S, x, y, shade * 0.92f, shade * 0.96f, shade * 1.02f);
        }
    }
    return uploadTextureRGB(S, S, buf);
}

GLuint makePoolTileTexture() {
    const int S = 256;
    std::vector<uint8_t> buf(S * S * 3);
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            float u = static_cast<float>(x) / S;
            float v = static_cast<float>(y) / S;
            const int grid = 12;
            int gx = static_cast<int>(u * grid);
            int gy = static_cast<int>(v * grid);
            float fu = std::fmod(u * grid, 1.0f);
            float fv = std::fmod(v * grid, 1.0f);
            float h = hash2D(gx, gy);
            float r = 0.16f + 0.12f * h;
            float g = 0.64f + 0.22f * h;
            float b = 0.80f + 0.18f * h;
            if (fu < 0.07f || fv < 0.07f) {
                r = 0.72f;
                g = 0.88f;
                b = 0.92f;
            }
            writePixel(buf, S, x, y, r, g, b);
        }
    }
    return uploadTextureRGB(S, S, buf);
}

GLuint makeCausticTexture() {
    const int S = 256;
    std::vector<uint8_t> buf(S * S * 3);
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            float u = static_cast<float>(x) / S;
            float v = static_cast<float>(y) / S;
            float w1 = std::abs(std::sin((u * 3.0f + std::sin(v * PI * 2.0f) * 0.35f) * PI * 2.0f));
            float w2 = std::abs(std::sin((v * 3.0f + std::cos(u * PI * 2.0f) * 0.35f) * PI * 2.0f));
            float net = std::pow(clamp01(1.0f - std::min(w1, w2)), 3.0f);
            float c = 0.62f + 0.38f * net;
            writePixel(buf, S, x, y, c * 0.72f, c * 0.96f, c);
        }
    }
    return uploadTextureRGB(S, S, buf);
}

GLuint makeMarbleTexture() {
    const int S = 256;
    std::vector<uint8_t> buf(S * S * 3);
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            float u = static_cast<float>(x) / S;
            float v = static_cast<float>(y) / S;
            float n = fbm2D(u * 5.0f, v * 5.0f, 4);
            float vein = std::pow(clamp01(1.0f - std::abs(std::sin((u * 2.0f + v * 1.5f + n * 1.8f) * PI))), 5.0f);
            float base = 0.94f - 0.16f * vein;
            writePixel(buf, S, x, y, base, base * 0.97f, base * 0.92f);
        }
    }
    return uploadTextureRGB(S, S, buf);
}

GLuint makeConcreteTexture() {
    const int S = 256;
    std::vector<uint8_t> buf(S * S * 3);
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            const float u = static_cast<float>(x) / S;
            const float v = static_cast<float>(y) / S;
            const float broad = fbm2D(u * 11.0f, v * 9.0f, 4);
            const float pores = valueNoise2D(u * 88.0f, v * 74.0f);
            const float formLines = 0.5f + 0.5f * std::sin(v * 170.0f + broad * 5.0f);
            const float shade = 0.76f + 0.075f * broad + 0.025f * pores + 0.012f * formLines;
            writePixel(buf, S, x, y, shade * 0.99f, shade, shade * 1.01f);
        }
    }
    return uploadTextureRGB(S, S, buf);
}

GLuint makeBrushedMetalTexture() {
    const int S = 256;
    std::vector<uint8_t> buf(S * S * 3);
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            const float u = static_cast<float>(x) / S;
            const float v = static_cast<float>(y) / S;
            const float grain = valueNoise2D(u * 190.0f, v * 12.0f);
            const float streak = 0.5f + 0.5f * std::sin(v * 240.0f + grain * 2.0f);
            const float shade = 0.48f + 0.16f * grain + 0.035f * streak;
            writePixel(buf, S, x, y, shade * 0.98f, shade, shade * 1.02f);
        }
    }
    return uploadTextureRGB(S, S, buf);
}

}  // namespace

void initTextures() {
    if (gInitialized) return;
    gTextures.limestone = makeLimestoneTexture();
    gTextures.grass = makeGrassTexture();
    gTextures.paving = makePavingTexture();
    gTextures.wood = makeWoodTexture();
    gTextures.roofSlate = makeRoofSlateTexture();
    gTextures.poolTile = makePoolTileTexture();
    gTextures.caustic = makeCausticTexture();
    gTextures.marble = makeMarbleTexture();
    gTextures.concrete = makeConcreteTexture();
    gTextures.brushedMetal = makeBrushedMetalTexture();
    gInitialized = true;
}

const ProceduralTextures& getTextures() {
    return gTextures;
}

}  // namespace aurelia
