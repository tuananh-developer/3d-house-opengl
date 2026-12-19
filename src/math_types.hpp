#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace aurelia {

constexpr float PI = 3.14159265358979323846f;

enum class LightingMode {
    Daylight = 0,
    Sunset = 1,
    Evening = 2
};

struct V3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct RenderContext {
    LightingMode mode = LightingMode::Daylight;
    float timeSec = 0.0f;
    float sunElevation = 0.75f;  // 0 = horizon, 1 = high
    bool shadowPass = false;
    bool wireframe = false;
    bool texturesEnabled = true;

    bool isNight() const { return mode == LightingMode::Evening; }
    bool isSunset() const { return mode == LightingMode::Sunset; }
    float warmLightStrength() const {
        if (mode == LightingMode::Evening) return 1.0f;
        if (mode == LightingMode::Sunset) return 0.72f;
        return 0.12f;
    }
};

inline float clamp01(float v) {
    return std::clamp(v, 0.0f, 1.0f);
}

inline float lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

inline float smoothstep(float t) {
    t = clamp01(t);
    return t * t * (3.0f - 2.0f * t);
}

inline float hash2D(int x, int y) {
    uint32_t ux = static_cast<uint32_t>(x);
    uint32_t uy = static_cast<uint32_t>(y);
    uint32_t n = ux * 374761393u + uy * 668265263u;
    n = (n ^ (n >> 13)) * 1274126177u;
    return static_cast<float>((n ^ (n >> 16)) & 0x7fffffffu) / 2147483647.0f;
}

inline float valueNoise2D(float x, float y) {
    int xi = static_cast<int>(std::floor(x));
    int yi = static_cast<int>(std::floor(y));
    float xf = x - static_cast<float>(xi);
    float yf = y - static_cast<float>(yi);
    float u = smoothstep(xf);
    float v = smoothstep(yf);
    float a = hash2D(xi, yi);
    float b = hash2D(xi + 1, yi);
    float c = hash2D(xi, yi + 1);
    float d = hash2D(xi + 1, yi + 1);
    return lerp(lerp(a, b, u), lerp(c, d, u), v);
}

inline float fbm2D(float x, float y, int octaves = 4) {
    float value = 0.0f;
    float amp = 0.5f;
    float freq = 1.0f;
    for (int i = 0; i < octaves; ++i) {
        value += amp * valueNoise2D(x * freq, y * freq);
        freq *= 2.02f;
        amp *= 0.5f;
    }
    return value;
}

}  // namespace aurelia
