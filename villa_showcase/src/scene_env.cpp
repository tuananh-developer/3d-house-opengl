#include "scene_env.hpp"
#include "primitives.hpp"
#include "textures.hpp"

#include <GL/glut.h>
#include <GL/glu.h>
#include <algorithm>
#include <cmath>

namespace aurelia {
namespace {

void skyColorAt(const RenderContext& ctx, float t, float& r, float& g, float& b) {
    static const float dayStops[4][3] = {
        {0.78f, 0.88f, 0.94f},
        {0.52f, 0.76f, 0.90f},
        {0.29f, 0.58f, 0.85f},
        {0.13f, 0.35f, 0.68f}
    };
    static const float sunsetStops[4][3] = {
        {0.98f, 0.62f, 0.34f},
        {0.90f, 0.43f, 0.42f},
        {0.44f, 0.28f, 0.50f},
        {0.11f, 0.13f, 0.29f}
    };
    static const float nightStops[4][3] = {
        {0.06f, 0.10f, 0.20f},
        {0.035f, 0.065f, 0.145f},
        {0.02f, 0.038f, 0.095f},
        {0.01f, 0.018f, 0.055f}
    };
    const float (*stops)[3] = dayStops;
    if (ctx.mode == LightingMode::Sunset) stops = sunsetStops;
    else if (ctx.mode == LightingMode::Evening) stops = nightStops;

    const float scaled = clamp01(t) * 3.0f;
    const int idx = std::min(2, static_cast<int>(scaled));
    const float smooth = smoothstep(scaled - static_cast<float>(idx));
    r = lerp(stops[idx][0], stops[idx + 1][0], smooth);
    g = lerp(stops[idx][1], stops[idx + 1][1], smooth);
    b = lerp(stops[idx][2], stops[idx + 1][2], smooth);
}

void softSkyEllipse(float cx, float cy, float rx, float ry,
                    float alpha, float red, float green, float blue) {
    const int segments = 56;
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(red, green, blue, alpha);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; ++i) {
        const float a = 2.0f * PI * static_cast<float>(i) / segments;
        glColor4f(red, green, blue, 0.0f);
        glVertex2f(cx + std::cos(a) * rx, cy + std::sin(a) * ry);
    }
    glEnd();
}

void softCloudBank(float cx, float cy, float rx, float ry, float strength,
                   float lr, float lg, float lb, float sr, float sg, float sb) {
    softSkyEllipse(cx + rx * 0.04f, cy - ry * 0.28f, rx * 0.98f, ry * 0.76f,
                   strength * 0.28f, sr, sg, sb);
    softSkyEllipse(cx - rx * 0.30f, cy + ry * 0.02f, rx * 0.58f, ry * 0.74f,
                   strength * 0.65f, lr, lg, lb);
    softSkyEllipse(cx + rx * 0.18f, cy + ry * 0.13f, rx * 0.72f, ry * 0.82f,
                   strength * 0.58f, lr, lg, lb);
    softSkyEllipse(cx + rx * 0.48f, cy - ry * 0.02f, rx * 0.50f, ry * 0.62f,
                   strength * 0.40f, lr, lg, lb);
    softSkyEllipse(cx - rx * 0.02f, cy + ry * 0.62f, rx * 1.08f, ry * 0.20f,
                   strength * 0.24f, lr, lg, lb);
}

void drawSunOrMoon(const RenderContext& ctx, float width, float height) {
    auto drawSunBeams = [&](float sx, float sy, float len, float r, float g, float b, float alpha) {
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        for (int i = 0; i < 7; ++i) {
            float a = -PI * 0.85f + static_cast<float>(i) * 0.22f + std::sin(ctx.timeSec * 0.35f + i) * 0.03f;
            float spread = 0.06f + (i % 2) * 0.03f;
            glBegin(GL_TRIANGLES);
            glColor4f(r, g, b, alpha);
            glVertex2f(sx, sy);
            glColor4f(r, g, b, 0.0f);
            glVertex2f(sx + std::cos(a - spread) * len, sy + std::sin(a - spread) * len);
            glVertex2f(sx + std::cos(a + spread) * len, sy + std::sin(a + spread) * len);
            glEnd();
        }
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    };

    if (ctx.mode == LightingMode::Daylight) {
        const float sx = width * 0.79f;
        const float sy = height * 0.81f;
        drawSunBeams(sx, sy, width * 0.55f, 1.0f, 0.96f, 0.82f, 0.045f);
        softSkyEllipse(sx, sy, width * 0.15f, height * 0.20f, 0.11f, 1.0f, 0.94f, 0.76f);
        softSkyEllipse(sx, sy, width * 0.068f, height * 0.092f, 0.19f, 1.0f, 0.97f, 0.88f);
        softSkyEllipse(sx, sy, width * 0.021f, width * 0.021f, 0.74f, 1.0f, 0.99f, 0.94f);
    } else if (ctx.mode == LightingMode::Sunset) {
        const float sx = width * 0.76f;
        const float sy = height * 0.33f;
        drawSunBeams(sx, sy, width * 0.65f, 1.0f, 0.66f, 0.32f, 0.065f);
        softSkyEllipse(sx, sy, width * 0.26f, height * 0.30f, 0.24f, 1.0f, 0.52f, 0.20f);
        softSkyEllipse(sx, sy, width * 0.12f, height * 0.15f, 0.36f, 1.0f, 0.76f, 0.40f);
        softSkyEllipse(sx, sy, width * 0.034f, width * 0.034f, 0.92f, 1.0f, 0.94f, 0.76f);
    } else {
        glPointSize(2.0f);
        glBegin(GL_POINTS);
        for (int i = 0; i < 220; ++i) {
            float hx = hash2D(i, 11);
            float hy = hash2D(i, 37);
            float phase = hash2D(i, 73) * 6.28f;
            float twinkle = 0.42f + 0.58f * (0.5f + 0.5f * std::sin(ctx.timeSec * 1.9f + phase));
            float brightness = (0.35f + 0.65f * hash2D(i, 91)) * twinkle;
            float y = height * (0.26f + 0.72f * hy);
            glColor4f(0.88f, 0.93f, 1.0f, brightness);
            glVertex2f(width * hx, y);
        }
        glEnd();
        const float mx = width * 0.80f;
        const float my = height * 0.79f;
        softSkyEllipse(mx, my, width * 0.12f, height * 0.16f, 0.13f, 0.56f, 0.70f, 0.95f);
        softSkyEllipse(mx, my, width * 0.048f, height * 0.064f, 0.24f, 0.80f, 0.88f, 1.0f);
        softSkyEllipse(mx, my, width * 0.020f, width * 0.020f, 0.94f, 0.96f, 0.98f, 1.0f);
    }
}

void drawDistantHills(const RenderContext& ctx) {
    const float outerR = 138.0f;
    const float innerR = 76.0f;
    const int segs = 72;

    float hillR = 0.23f, hillG = 0.39f, hillB = 0.24f;
    float ridgeR = 0.18f, ridgeG = 0.33f, ridgeB = 0.27f;
    if (ctx.mode == LightingMode::Sunset) {
        hillR = 0.25f; hillG = 0.19f; hillB = 0.24f;
        ridgeR = 0.21f; ridgeG = 0.15f; ridgeB = 0.25f;
    } else if (ctx.mode == LightingMode::Evening) {
        hillR = 0.04f; hillG = 0.07f; hillB = 0.105f;
        ridgeR = 0.03f; ridgeG = 0.05f; ridgeB = 0.09f;
    }

    auto hillHeight = [](float angle, float radiusFactor) {
        float h1 = 4.6f + 3.8f * std::sin(angle * 3.0f + 0.5f) + 2.3f * std::cos(angle * 5.0f - 0.8f);
        float h2 = 1.9f * std::sin(angle * 9.0f + 1.3f);
        return std::max(0.7f, (h1 + h2) * radiusFactor);
    };

    for (int i = 0; i < segs; ++i) {
        float a0 = 2.0f * PI * static_cast<float>(i) / segs;
        float a1 = 2.0f * PI * static_cast<float>(i + 1) / segs;
        float h0 = hillHeight(a0, 1.0f);
        float h1 = hillHeight(a1, 1.0f);
        V3 p0{std::cos(a0) * innerR, -0.18f, std::sin(a0) * innerR};
        V3 p1{std::cos(a1) * innerR, -0.18f, std::sin(a1) * innerR};
        V3 p2{std::cos(a1) * outerR, h1, std::sin(a1) * outerR};
        V3 p3{std::cos(a0) * outerR, h0, std::sin(a0) * outerR};
        float nx = -std::cos((a0 + a1) * 0.5f) * 0.4f;
        float nz = -std::sin((a0 + a1) * 0.5f) * 0.4f;
        quad(ctx, p0, p1, p2, p3, nx, 0.9f, nz, hillR, hillG, hillB, 8.0f);

        float fh0 = hillHeight(a0 + 0.4f, 1.60f) + 2.8f;
        float fh1 = hillHeight(a1 + 0.4f, 1.60f) + 2.8f;
        V3 q0{std::cos(a0) * outerR, h0 - 0.5f, std::sin(a0) * outerR};
        V3 q1{std::cos(a1) * outerR, h1 - 0.5f, std::sin(a1) * outerR};
        V3 q2{std::cos(a1) * (outerR + 30.0f), fh1, std::sin(a1) * (outerR + 30.0f)};
        V3 q3{std::cos(a0) * (outerR + 30.0f), fh0, std::sin(a0) * (outerR + 30.0f)};
        quad(ctx, q0, q1, q2, q3, nx, 0.8f, nz, ridgeR, ridgeG, ridgeB, 6.0f);
    }
}

void drawShrub(const RenderContext& ctx, float x, float z, float scale = 1.0f) {
    sphere(ctx, x, 0.42f * scale, z, 0.72f * scale, 0.48f * scale, 0.68f * scale,
           0.13f, 0.39f, 0.17f, 18.0f);
    sphere(ctx, x - 0.40f * scale, 0.34f * scale, z + 0.08f,
           0.48f * scale, 0.38f * scale, 0.45f * scale, 0.16f, 0.46f, 0.21f, 18.0f);
    sphere(ctx, x + 0.42f * scale, 0.36f * scale, z - 0.10f,
           0.48f * scale, 0.40f * scale, 0.48f * scale, 0.09f, 0.31f, 0.14f, 18.0f);
}

void drawCypress(const RenderContext& ctx, float x, float z, float scale = 1.0f) {
    taperedCylinder(ctx, x, 0.0f, z, 0.15f * scale, 0.06f * scale, 1.2f * scale,
                    0.30f, 0.19f, 0.11f, 12);
    const float sway = std::sin(ctx.timeSec * 1.15f + x * 0.4f + z * 0.3f) * 0.09f * scale;
    taperedCylinder(ctx, x, 0.90f * scale, z, 0.56f * scale, 0.28f * scale, 2.5f * scale,
                    0.075f, 0.24f, 0.11f, 16, 16.0f);
    taperedCylinder(ctx, x + sway * 0.5f, 2.85f * scale, z, 0.34f * scale, 0.04f * scale, 2.3f * scale,
                    0.095f, 0.29f, 0.13f, 14, 16.0f);
}

void drawCanopyTree(const RenderContext& ctx, float x, float z, float scale = 1.0f) {
    taperedCylinder(ctx, x, 0.0f, z, 0.22f * scale, 0.14f * scale, 2.65f * scale,
                    0.31f, 0.18f, 0.09f, 14);
    const float sway = std::sin(ctx.timeSec * 1.1f + x * 0.3f) * 0.06f * scale;
    sphere(ctx, x + sway, 2.95f * scale, z, 1.08f * scale, 1.0f * scale, 0.98f * scale,
           0.09f, 0.28f, 0.13f, 20.0f);
    sphere(ctx, x - 0.64f * scale + sway, 2.56f * scale, z + 0.14f,
           0.74f * scale, 0.72f * scale, 0.74f * scale, 0.12f, 0.43f, 0.18f, 20.0f);
    sphere(ctx, x + 0.60f * scale + sway, 2.58f * scale, z - 0.16f,
           0.76f * scale, 0.76f * scale, 0.74f * scale, 0.10f, 0.38f, 0.16f, 20.0f);
    sphere(ctx, x + sway * 1.2f, 3.55f * scale, z - 0.08f,
           0.74f * scale, 0.70f * scale, 0.70f * scale, 0.17f, 0.49f, 0.21f, 20.0f);
}

void drawPalm(const RenderContext& ctx, float x, float z, float scale = 1.0f) {
    const int trunkSegs = 7;
    const float segH = (4.45f * scale) / trunkSegs;
    const float curveDir = (x < 0.0f) ? 1.0f : -1.0f;
    float cx = x, cy = 0.0f, cz = z;
    float wind = std::sin(ctx.timeSec * 1.4f + x * 0.35f + z * 0.25f) * 0.16f * scale;

    for (int s = 0; s < trunkSegs; ++s) {
        float t = static_cast<float>(s) / trunkSegs;
        float r0 = lerp(0.22f, 0.12f, t) * scale;
        float r1 = lerp(0.22f, 0.12f, t + 1.0f / trunkSegs) * scale;
        float nx = x + curveDir * 0.46f * scale * (t * t) + wind * (t * t);
        taperedCylinder(ctx, cx, cy, cz, r0, r1, segH * 1.03f,
                        (s % 2 == 0) ? 0.46f : 0.40f, 0.29f, 0.15f, 12);
        cx = nx;
        cy += segH;
    }
    sphere(ctx, cx, cy, cz, 0.25f * scale, 0.23f * scale, 0.25f * scale, 0.24f, 0.36f, 0.14f, 16);

    const int frondCount = 12;
    for (int i = 0; i < frondCount; ++i) {
        float a = 2.0f * PI * static_cast<float>(i) / frondCount + (i % 2) * 0.12f;
        float tierLift = (i % 2 == 0) ? 0.74f : 0.40f;
        float dx = std::cos(a), dz = std::sin(a);
        float fSway = std::sin(ctx.timeSec * 1.8f + i * 0.8f + x * 0.2f) * 0.14f * scale;

        V3 p0{cx, cy + 0.08f * scale, cz};
        V3 p1{cx + dx * 1.15f * scale, cy + (0.68f * tierLift + fSway * 0.4f) * scale, cz + dz * 1.15f * scale};
        V3 p2{cx + dx * 2.25f * scale, cy + (0.42f * tierLift + fSway) * scale, cz + dz * 2.25f * scale};
        V3 p3{cx + dx * 2.95f * scale, cy + (-0.30f + fSway * 1.3f) * scale, cz + dz * 2.95f * scale};

        V3 side{-dz * 0.36f * scale, 0.0f, dx * 0.36f * scale};
        V3 sideTip{-dz * 0.10f * scale, 0.0f, dx * 0.10f * scale};

        quad(ctx, p0, {p1.x + side.x, p1.y, p1.z + side.z},
             {p2.x + side.x * 0.8f, p2.y, p2.z + side.z * 0.8f}, p1,
             0, 1, 0, 0.16f, 0.47f, 0.20f, 22);
        quad(ctx, p0, p1, {p2.x - side.x * 0.8f, p2.y, p2.z - side.z * 0.8f},
             {p1.x - side.x, p1.y, p1.z - side.z},
             0, 1, 0, 0.14f, 0.43f, 0.18f, 22);
        triangle(ctx, p2, {p2.x + side.x * 0.7f, p2.y, p2.z + side.z * 0.7f},
                 {p3.x + sideTip.x, p3.y, p3.z + sideTip.z}, 0, 1, 0, 0.20f, 0.53f, 0.23f);
        triangle(ctx, p2, {p3.x - sideTip.x, p3.y, p3.z - sideTip.z},
                 {p2.x - side.x * 0.7f, p2.y, p2.z - side.z * 0.7f}, 0, 1, 0, 0.18f, 0.48f, 0.21f);
        line3(ctx, p0, p1, 1.5f, 0.34f, 0.48f, 0.20f);
        line3(ctx, p1, p2, 1.4f, 0.34f, 0.48f, 0.20f);
    }
}

void drawFlower(const RenderContext& ctx, float x, float yBase, float z,
                float r, float g, float b, float scale = 1.0f) {
    cylinder(ctx, x, yBase, z, 0.022f * scale, 0.44f * scale, 0.13f, 0.39f, 0.16f, 8);
    const float headY = yBase + 0.47f * scale;
    for (int i = 0; i < 5; ++i) {
        float a = 2.0f * PI * static_cast<float>(i) / 5.0f;
        sphere(ctx, x + std::cos(a) * 0.10f * scale, headY, z + std::sin(a) * 0.10f * scale,
               0.09f * scale, 0.065f * scale, 0.09f * scale, r, g, b, 34);
    }
    sphere(ctx, x, headY, z, 0.065f * scale, 0.065f * scale, 0.065f * scale, 1.0f, 0.78f, 0.18f, 45);
}

void drawEstateGateAndWalls(const RenderContext& ctx) {
    const auto& tex = getTextures();
    // Grand Perimeter walls enclosing the 76m x 60m billionaire compound
    texturedBox(ctx, tex.limestone, 0.4f, 0.0f, 0.72f, -27.5f, 75.4f, 1.44f, 0.46f, 0.78f, 0.76f, 0.70f, 28);
    box(ctx, 0.0f, 1.50f, -27.5f, 75.8f, 0.14f, 0.58f, 0.22f, 0.23f, 0.25f, 45);

    for (float sx : {-37.5f, 37.5f}) {
        texturedBox(ctx, tex.limestone, 0.4f, sx, 0.72f, 2.0f, 0.46f, 1.44f, 59.4f, 0.78f, 0.76f, 0.70f, 28);
        box(ctx, sx, 1.50f, 2.0f, 0.58f, 0.14f, 59.6f, 0.22f, 0.23f, 0.25f, 45);
    }

    // Front limestone plinth + black & gold wrought-iron estate railings along z = 31.5
    texturedBox(ctx, tex.limestone, 0.4f, -15.4f, 0.36f, 31.5f, 44.2f, 0.72f, 0.44f, 0.78f, 0.76f, 0.70f, 30);
    box(ctx, -15.4f, 1.66f, 31.5f, 43.8f, 0.06f, 0.06f, 0.10f, 0.11f, 0.12f, 75);
    box(ctx, -15.4f, 0.86f, 31.5f, 43.8f, 0.05f, 0.05f, 0.10f, 0.11f, 0.12f, 75);
    for (float x = -36.8f; x <= 6.4f; x += 0.64f) {
        box(ctx, x, 1.26f, 31.5f, 0.048f, 0.96f, 0.048f, 0.11f, 0.12f, 0.13f, 75);
        sphere(ctx, x, 1.76f, 31.5f, 0.032f, 0.058f, 0.032f, 0.88f, 0.70f, 0.28f, 100);
    }
    texturedBox(ctx, tex.limestone, 0.4f, 27.4f, 0.36f, 31.5f, 20.2f, 0.72f, 0.44f, 0.78f, 0.76f, 0.70f, 30);
    box(ctx, 27.4f, 1.66f, 31.5f, 19.8f, 0.06f, 0.06f, 0.10f, 0.11f, 0.12f, 75);
    box(ctx, 27.4f, 0.86f, 31.5f, 19.8f, 0.05f, 0.05f, 0.10f, 0.11f, 0.12f, 75);
    for (float x = 17.6f; x <= 37.0f; x += 0.64f) {
        box(ctx, x, 1.26f, 31.5f, 0.048f, 0.96f, 0.048f, 0.11f, 0.12f, 0.13f, 75);
        sphere(ctx, x, 1.76f, 31.5f, 0.032f, 0.058f, 0.032f, 0.88f, 0.70f, 0.28f, 100);
    }

    // Twin Guardhouse Gate Pavilions & Monumental Entry Gate Piers (opening x = 7.4 .. 16.6, z = 31.5)
    const float glow = ctx.warmLightStrength();
    for (float gx : {6.8f, 17.2f}) {
        texturedBox(ctx, tex.limestone, 0.5f, gx, 1.85f, 31.5f, 1.35f, 3.70f, 1.35f, 0.82f, 0.80f, 0.74f, 40);
        box(ctx, gx, 3.78f, 31.5f, 1.62f, 0.24f, 1.62f, 0.72f, 0.70f, 0.64f, 50);
        box(ctx, gx, 2.25f, 32.22f, 0.52f, 0.52f, 0.06f, 0.88f, 0.70f, 0.30f, 105);
        box(ctx, gx, 4.16f, 31.5f, 0.44f, 0.48f, 0.44f, 0.16f, 0.14f, 0.11f, 80);
        box(ctx, gx, 4.46f, 31.5f, 0.58f, 0.12f, 0.58f, 0.14f, 0.12f, 0.10f, 80);
        glowSphere(ctx, gx, 4.16f, 31.5f, 0.17f, 1.0f, 0.70f, 0.32f, 2.6f, 0.38f * glow);
        drawLightBeamCone(ctx, gx, 1.42f, 31.5f, 1.35f, 0.16f, 2.60f, 1.0f, 0.72f, 0.36f, 0.14f * glow);
    }
    // Flanking Guardhouse Kiosks
    for (float kx : {4.2f, 19.8f}) {
        texturedBox(ctx, tex.limestone, 0.5f, kx, 1.45f, 30.8f, 2.8f, 2.90f, 2.6f, 0.80f, 0.78f, 0.72f, 38);
        texturedBox(ctx, tex.roofSlate, 0.6f, kx, 3.05f, 30.8f, 3.3f, 0.36f, 3.1f, 0.14f, 0.15f, 0.17f, 52);
        box(ctx, kx, 1.65f, 32.12f, 1.6f, 1.1f, 0.06f, 0.96f, 0.78f, 0.44f, 60,
            0.55f * glow, 0.38f * glow, 0.16f * glow);
    }
    // Open swinging ornate black & gold wrought-iron gate leaves
    for (int side : {-1, 1}) {
        float hingeX = (side < 0) ? 7.55f : 16.45f;
        glPushMatrix();
        glTranslatef(hingeX, 0.0f, 31.5f);
        glRotatef(side < 0 ? -74.0f : 74.0f, 0.0f, 1.0f, 0.0f);
        float dir = (side < 0) ? 1.0f : -1.0f;
        box(ctx, dir * 2.05f, 2.35f, 0.0f, 4.10f, 0.09f, 0.08f, 0.10f, 0.11f, 0.12f, 85);
        box(ctx, dir * 2.05f, 0.30f, 0.0f, 4.10f, 0.09f, 0.08f, 0.10f, 0.11f, 0.12f, 85);
        for (int b = 0; b < 15; ++b) {
            float bx = dir * (0.18f + b * 0.27f);
            float archH = 2.15f + 0.52f * std::sin(PI * b / 14.0f);
            box(ctx, bx, 0.30f + archH * 0.5f, 0.0f, 0.052f, archH, 0.052f, 0.12f, 0.13f, 0.14f, 85);
            sphere(ctx, bx, 0.30f + archH + 0.06f, 0.0f, 0.045f, 0.08f, 0.045f, 0.88f, 0.70f, 0.28f, 105);
        }
        glPopMatrix();
    }
}

void drawMotorCourtFountain(const RenderContext& ctx) {
    // Grand Monumental Circular Limestone & Gold 3-Tier Fountain at (6.8, 21.4)
    const float fx = 6.8f, fz = 21.4f;
    taperedCylinder(ctx, fx, 0.0f, fz, 3.45f, 3.35f, 0.34f, 0.78f, 0.76f, 0.70f, 36, 40);
    cylinder(ctx, fx, 0.28f, fz, 3.05f, 0.07f, 0.06f, 0.35f, 0.48f, 36, 102);
    taperedCylinder(ctx, fx, 0.34f, fz, 0.58f, 0.36f, 1.38f, 0.82f, 0.80f, 0.74f, 24, 48);
    taperedCylinder(ctx, fx, 1.54f, fz, 0.78f, 1.65f, 0.34f, 0.82f, 0.80f, 0.74f, 28, 48);
    taperedCylinder(ctx, fx, 1.84f, fz, 0.34f, 0.22f, 0.96f, 0.84f, 0.82f, 0.76f, 22, 48);
    taperedCylinder(ctx, fx, 2.66f, fz, 0.44f, 0.94f, 0.26f, 0.84f, 0.82f, 0.76f, 24, 48);
    sphere(ctx, fx, 3.16f, fz, 0.25f, 0.34f, 0.25f, 0.92f, 0.76f, 0.34f, 108);

    if (!ctx.shadowPass) {
        const float glow = ctx.warmLightStrength();
        for (int i = 0; i < 14; ++i) {
            float a = 2.0f * PI * static_cast<float>(i) / 14.0f;
            float px = fx + std::cos(a) * 3.18f;
            float pz = fz + std::sin(a) * 3.18f;
            drawFlower(ctx, px, 0.18f, pz, (i % 2) ? 0.96f : 0.98f, (i % 2) ? 0.28f : 0.78f, 0.54f, 0.72f);
            if (i % 2 == 0) {
                glowSphere(ctx, fx + std::cos(a) * 1.95f, 0.38f, fz + std::sin(a) * 1.95f,
                           0.08f, 0.35f, 0.86f, 1.0f, 2.4f, 0.34f * glow);
            }
        }
    }
}

void drawSunDeckAndCabana(const RenderContext& ctx) {
    const auto& tex = getTextures();
    const float glow = ctx.warmLightStrength();

    // Expansive Teak Resort Promenade along the pool (x: -31.2 .. -23.4, z: 9.2 .. 18.6)
    texturedBox(ctx, tex.wood, 0.55f, -27.3f, 0.08f, 13.9f, 7.8f, 0.16f, 9.6f, 0.68f, 0.46f, 0.28f, 36);

    // TWO 4-Post Luxury Resort Cabana Daybeds
    for (float cz : {11.4f, 16.4f}) {
        const float cx = -28.6f;
        texturedBox(ctx, tex.wood, 0.8f, cx, 0.26f, cz, 2.8f, 0.16f, 2.6f, 0.52f, 0.32f, 0.17f, 38);
        box(ctx, cx, 0.42f, cz, 2.55f, 0.18f, 2.35f, 0.96f, 0.94f, 0.89f, 16);
        for (float px : {cx - 1.3f, cx + 1.3f}) {
            for (float pz : {cz - 1.2f, cz + 1.2f}) {
                texturedBox(ctx, tex.wood, 0.8f, px, 1.44f, pz, 0.12f, 2.42f, 0.12f, 0.46f, 0.27f, 0.14f, 40);
                box(ctx, px + (px < cx ? 0.08f : -0.08f), 1.40f, pz, 0.22f, 2.15f, 0.22f, 0.96f, 0.95f, 0.91f, 14);
            }
        }
        box(ctx, cx, 2.66f, cz, 2.95f, 0.12f, 2.75f, 0.97f, 0.95f, 0.90f, 16);
        texturedBox(ctx, tex.wood, 0.8f, cx, 2.74f, cz, 3.05f, 0.08f, 2.85f, 0.48f, 0.29f, 0.15f, 40);
        glowSphere(ctx, cx, 2.50f, cz, 0.11f, 1.0f, 0.74f, 0.36f, 2.5f, 0.36f * glow);
    }

    // Four luxury sun loungers facing the pool (+X)
    for (float lz : {10.4f, 12.6f, 14.8f, 17.0f}) {
        texturedBox(ctx, tex.wood, 1.0f, -25.1f, 0.28f, lz, 2.05f, 0.10f, 0.84f, 0.58f, 0.36f, 0.20f, 35);
        box(ctx, -24.9f, 0.38f, lz, 1.45f, 0.11f, 0.76f, 0.95f, 0.93f, 0.88f, 18);
        glPushMatrix();
        glTranslatef(-25.6f, 0.42f, lz);
        glRotatef(-32.0f, 0.0f, 0.0f, 1.0f);
        box(ctx, -0.32f, 0.06f, 0.0f, 0.74f, 0.11f, 0.76f, 0.96f, 0.94f, 0.90f, 18);
        cylinder(ctx, -0.46f, 0.12f, -0.25f, 0.08f, 0.52f, 0.12f, 0.66f, 0.76f, 12);
        glPopMatrix();
    }

    // Two Cantilever Parasol Umbrellas shading the loungers
    for (float uz : {11.5f, 15.9f}) {
        cylinder(ctx, -26.8f, 0.16f, uz, 0.075f, 2.85f, 0.16f, 0.17f, 0.18f, 12, 65);
        box(ctx, -25.8f, 2.94f, uz, 2.1f, 0.07f, 0.07f, 0.18f, 0.19f, 0.20f, 65);
        taperedCylinder(ctx, -25.0f, 2.54f, uz, 2.05f, 0.10f, 0.46f, 0.97f, 0.95f, 0.90f, 8, 18);
    }
}

void drawTwinReflectingPondsAndBridge(const RenderContext& ctx) {
    const auto& tex = getTextures();
    // Grand Marble Ceremonial Bridge leading to the front steps (x = 0.35, z = 8.4 .. 17.2)
    texturedBox(ctx, tex.marble, 0.6f, 0.35f, 0.11f, 12.8f, 3.20f, 0.18f, 9.0f, 0.92f, 0.90f, 0.85f, 75);
    box(ctx, -1.20f, 0.24f, 12.8f, 0.12f, 0.10f, 8.9f, 0.86f, 0.70f, 0.32f, 95);
    box(ctx, 1.90f, 0.24f, 12.8f, 0.12f, 0.10f, 8.9f, 0.86f, 0.70f, 0.32f, 95);

    // Twin flanking reflecting pool basins + Spiral Topiary Urns along bridge
    for (float px : {-2.65f, 3.35f}) {
        box(ctx, px, 0.03f, 12.8f, 2.6f, 0.06f, 9.0f, 0.62f, 0.60f, 0.54f, 36);
        texturedBox(ctx, tex.poolTile, 0.8f, px, 0.055f, 12.8f, 2.35f, 0.03f, 8.6f, 0.12f, 0.38f, 0.48f, 85);
    }
    for (float bx : {-1.45f, 2.15f}) {
        for (float bz : {8.9f, 16.7f}) {
            taperedCylinder(ctx, bx, 0.04f, bz, 0.24f, 0.32f, 0.52f, 0.80f, 0.78f, 0.72f, 14, 42);
            // 3-tier sculpted spiral topiary ball
            sphere(ctx, bx, 0.74f, bz, 0.28f, 0.26f, 0.28f, 0.11f, 0.37f, 0.15f, 22);
            sphere(ctx, bx, 1.08f, bz, 0.21f, 0.20f, 0.21f, 0.13f, 0.43f, 0.18f, 22);
            sphere(ctx, bx, 1.36f, bz, 0.13f, 0.16f, 0.13f, 0.16f, 0.49f, 0.21f, 22);
        }
    }
}

void drawPoolOpaqueAndWaterfall(const RenderContext& ctx) {
    const auto& tex = getTextures();
    // Olympic-Scale Two-Tier Wet-Edge Infinity Pool (x: -22.2 .. -5.4, z: 9.2 .. 16.8) -> 16.8m x 7.6m!
    texturedBox(ctx, tex.limestone, 0.45f, -13.8f, 0.14f, 13.0f, 17.6f, 0.28f, 8.3f, 0.76f, 0.74f, 0.68f, 40);
    texturedBox(ctx, tex.poolTile, 0.55f, -13.8f, 0.23f, 13.0f, 16.7f, 0.08f, 7.5f, 0.14f, 0.58f, 0.70f, 92);

    // Lower Infinity Catch Basin along front edge (z: 16.9 .. 18.1)
    texturedBox(ctx, tex.limestone, 0.45f, -13.8f, 0.04f, 17.55f, 17.6f, 0.08f, 1.30f, 0.68f, 0.66f, 0.60f, 36);
    texturedBox(ctx, tex.poolTile, 0.6f, -13.8f, 0.07f, 17.55f, 16.8f, 0.04f, 1.00f, 0.12f, 0.48f, 0.60f, 90);

    // Three Stone Fire-Bowl Pedestals across the infinity pool front edge
    for (float bx : {-22.2f, -13.8f, -5.4f}) {
        texturedBox(ctx, tex.limestone, 0.5f, bx, 0.62f, 17.0f, 0.76f, 1.24f, 0.76f, 0.78f, 0.76f, 0.70f, 40);
        taperedCylinder(ctx, bx, 1.24f, 17.0f, 0.26f, 0.56f, 0.28f, 0.22f, 0.20f, 0.19f, 16, 65);
        glowSphere(ctx, bx, 1.54f, 17.0f, 0.19f, 1.0f, 0.50f, 0.14f, 2.3f, 0.38f * (0.4f + 0.6f * ctx.warmLightStrength()));
    }

    // Elevated Circular Jacuzzi / Spa at (-23.6, 8.6)
    taperedCylinder(ctx, -23.6f, 0.0f, 8.6f, 2.05f, 1.98f, 0.76f, 0.74f, 0.72f, 0.66f, 28, 40);
    cylinder(ctx, -23.6f, 0.64f, 8.6f, 1.72f, 0.06f, 0.08f, 0.44f, 0.56f, 28, 92);

    // Wide Slate Waterfall Feature Wall behind pool (-14.8, 7.9, 5.2m wide!)
    texturedBox(ctx, tex.roofSlate, 0.55f, -14.8f, 1.50f, 7.90f, 5.2f, 3.00f, 0.62f, 0.34f, 0.36f, 0.38f, 44);
    box(ctx, -14.8f, 3.08f, 7.90f, 5.50f, 0.24f, 0.86f, 0.14f, 0.15f, 0.16f, 58);
    for (float px : {-17.75f, -11.85f}) {
        texturedBox(ctx, tex.limestone, 0.5f, px, 0.82f, 7.90f, 0.74f, 1.64f, 0.74f, 0.76f, 0.74f, 0.68f, 38);
        drawShrub(ctx, px, 7.90f, 0.65f);
    }
}

void drawAnimatedPoolWaterAndParticles(const RenderContext& ctx) {
    const auto& tex = getTextures();
    const float minX = -22.10f, maxX = -5.50f;
    const float minZ = 9.25f, maxZ = 16.75f;
    const int nx = 44, nz = 26;
    const float baseY = 0.305f;
    const float t = ctx.timeSec;

    auto waveY = [t](float x, float z) {
        return 0.022f * std::sin(x * 2.1f + t * 2.6f) * std::cos(z * 1.9f - t * 2.1f)
             + 0.012f * std::sin((x + z) * 3.4f - t * 3.4f);
    };

    float wr = 0.08f, wg = 0.60f, wb = 0.74f, wa = 0.78f;
    if (ctx.mode == LightingMode::Sunset) {
        wr = 0.22f; wg = 0.48f; wb = 0.65f; wa = 0.80f;
    } else if (ctx.mode == LightingMode::Evening) {
        wr = 0.05f; wg = 0.46f; wb = 0.64f; wa = 0.82f;
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    setMaterial(ctx, wr, wg, wb, 120.0f,
                ctx.isNight() ? 0.02f : 0.0f,
                ctx.isNight() ? 0.18f : 0.03f,
                ctx.isNight() ? 0.26f : 0.04f, wa);

    if (ctx.texturesEnabled && tex.caustic != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, tex.caustic);
    }

    const float uShift = std::fmod(t * 0.05f, 1.0f);
    const float vShift = std::fmod(t * 0.035f, 1.0f);
    for (int iz = 0; iz < nz; ++iz) {
        float z0 = lerp(minZ, maxZ, static_cast<float>(iz) / nz);
        float z1 = lerp(minZ, maxZ, static_cast<float>(iz + 1) / nz);
        glBegin(GL_QUAD_STRIP);
        for (int ix = 0; ix <= nx; ++ix) {
            float x = lerp(minX, maxX, static_cast<float>(ix) / nx);
            float y0 = baseY + waveY(x, z0);
            float y1 = baseY + waveY(x, z1);
            float dx = (waveY(x + 0.08f, z0) - waveY(x - 0.08f, z0)) / 0.16f;
            float dz = (waveY(x, z0 + 0.08f) - waveY(x, z0 - 0.08f)) / 0.16f;
            glNormal3f(-dx * 2.2f, 1.0f, -dz * 2.2f);
            glTexCoord2f((x - minX) * 0.28f + uShift, (z0 - minZ) * 0.28f + vShift);
            glVertex3f(x, y0, z0);

            dx = (waveY(x + 0.08f, z1) - waveY(x - 0.08f, z1)) / 0.16f;
            dz = (waveY(x, z1 + 0.08f) - waveY(x, z1 - 0.08f)) / 0.16f;
            glNormal3f(-dx * 2.2f, 1.0f, -dz * 2.2f);
            glTexCoord2f((x - minX) * 0.28f + uShift, (z1 - minZ) * 0.28f + vShift);
            glVertex3f(x, y1, z1);
        }
        glEnd();
    }
    if (ctx.texturesEnabled && tex.caustic != 0) {
        glBindTexture(GL_TEXTURE_2D, 0);
        glDisable(GL_TEXTURE_2D);
    }

    // Wet-edge infinity waterfall sheet spilling down the front face of the pool
    texturedQuad(ctx, tex.caustic, uShift, -t * 1.1f, 4.0f + uShift, 1.0f - t * 1.1f,
                 {-22.0f, 0.29f, 16.92f}, {-5.6f, 0.29f, 16.92f},
                 {-5.6f, 0.08f, 17.04f}, {-22.0f, 0.08f, 17.04f},
                 0.0f, 0.15f, 0.98f, 0.45f, 0.86f, 0.96f, 115.0f, 0.72f);

    // Twin front reflecting ponds water
    for (float px : {-2.65f, 3.35f}) {
        texturedQuad(ctx, tex.caustic, uShift, vShift, 1.2f + uShift, 2.8f + vShift,
                     {px - 1.15f, 0.075f, 17.1f}, {px + 1.15f, 0.075f, 17.1f},
                     {px + 1.15f, 0.075f, 8.5f}, {px - 1.15f, 0.075f, 8.5f},
                     0, 1, 0, wr * 0.9f, wg * 0.95f, wb, 115.0f, 0.74f);
    }

    // Elevated Spa water surface + spillover sheet
    setMaterial(ctx, 0.18f, 0.74f, 0.88f, 118.0f, 0.02f, 0.14f, 0.20f, 0.82f);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 1, 0);
    glVertex3f(-23.6f, 0.72f + 0.015f * std::sin(t * 5.0f), 8.6f);
    for (int i = 0; i <= 24; ++i) {
        float a = 2.0f * PI * static_cast<float>(i) / 24.0f;
        float h = 0.715f + 0.012f * std::sin(a * 4.0f + t * 5.5f);
        glVertex3f(-23.6f + std::cos(a) * 1.71f, h, 8.6f + std::sin(a) * 1.71f);
    }
    glEnd();
    quad(ctx, {-22.4f, 0.72f, 9.25f}, {-21.5f, 0.72f, 9.25f},
         {-21.5f, 0.30f, 9.45f}, {-22.4f, 0.30f, 9.45f},
         0.0f, 0.28f, 0.96f, 0.42f, 0.86f, 0.95f, 110.0f, 0.74f);

    // Main Slate Wall Cascading Waterfall (5.2m wide)
    texturedQuad(ctx, tex.caustic, 0.0f, -t * 1.4f, 1.8f, 1.8f - t * 1.4f,
                 {-17.15f, 2.94f, 8.24f}, {-12.45f, 2.94f, 8.24f},
                 {-12.45f, 0.30f, 9.26f}, {-17.15f, 0.30f, 9.26f},
                 0.0f, 0.30f, 0.95f, 0.48f, 0.88f, 0.98f, 115.0f, 0.76f);

    glDisable(GL_LIGHTING);
    for (int i = 0; i < 28; ++i) {
        float lane = static_cast<float>(i % 14) / 13.0f;
        float x = lerp(-17.05f, -12.55f, lane);
        float phase = std::fmod(t * 1.35f + hash2D(i, 5), 1.0f);
        float yTop = lerp(2.88f, 0.44f, phase);
        float zTop = lerp(8.26f, 9.20f, phase);
        glLineWidth(1.6f);
        glColor4f(0.84f, 0.96f, 1.0f, 0.72f * (1.0f - phase * 0.4f));
        glBegin(GL_LINES);
        glVertex3f(x, yTop, zTop);
        glVertex3f(x, std::max(0.30f, yTop - 0.36f), zTop + 0.12f);
        glEnd();
    }
    for (int i = 0; i < 18; ++i) {
        float phase = std::fmod(t * 2.1f + i * 0.055f, 1.0f);
        float sx = lerp(-17.05f, -12.55f, hash2D(i, 19));
        float sy = 0.32f + std::sin(phase * PI) * 0.30f;
        float sz = 9.28f + phase * 0.40f;
        glColor4f(0.90f, 0.98f, 1.0f, (1.0f - phase) * 0.55f);
        glPushMatrix();
        glTranslatef(sx, sy, sz);
        glutSolidSphere(0.065f + 0.065f * phase, 8, 6);
        glPopMatrix();
    }

    // Animated Fire-Bowl Flames across pool front edge
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    for (float bx : {-22.2f, -13.8f, -5.4f}) {
        for (int i = 0; i < 5; ++i) {
            float phase = t * 5.6f + static_cast<float>(i) * 1.3f + bx;
            float ox = std::sin(phase * 1.4f) * 0.12f;
            float oz = std::cos(phase * 1.2f) * 0.12f;
            float h = 0.36f + 0.20f * (0.5f + 0.5f * std::sin(phase * 2.2f));
            glColor4f(1.0f, 0.48f + (i % 2) * 0.16f, 0.08f, 0.74f);
            glPushMatrix();
            glTranslatef(bx + ox, 1.52f, 17.0f + oz);
            glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
            glutSolidCone(0.12f, h, 8, 2);
            glPopMatrix();
        }
    }

    // Motor-court Imperial Fountain Animated Water Arcs
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    const float fx = 6.8f, fz = 21.4f;
    for (int i = 0; i < 14; ++i) {
        float a = 2.0f * PI * static_cast<float>(i) / 14.0f + t * 0.18f;
        float phase = std::fmod(t * 1.45f + i * 0.071f, 1.0f);
        float px = fx + std::cos(a) * (0.34f + phase * 1.28f);
        float pz = fz + std::sin(a) * (0.34f + phase * 1.28f);
        float py = 3.16f + 0.58f * std::sin(phase * PI) - phase * 1.55f;
        glColor4f(0.84f, 0.96f, 1.0f, 0.68f);
        glPushMatrix();
        glTranslatef(px, py, pz);
        glutSolidSphere(0.052f, 6, 5);
        glPopMatrix();
    }

    glEnable(GL_LIGHTING);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    // Floating glowing lotus lanterns on the twin reflecting ponds + rising Jacuzzi spa mist
    if (ctx.warmLightStrength() > 0.15f) {
        const float lGlow = ctx.warmLightStrength();
        for (float px : {-2.65f, 3.35f}) {
            for (int k = 0; k < 3; ++k) {
                float lz = 10.2f + k * 2.5f + std::sin(t * 0.8f + k + px) * 0.28f;
                float lx = px + std::cos(t * 0.7f + k) * 0.32f;
                glowSphere(ctx, lx, 0.12f, lz, 0.075f, 1.0f, 0.74f, 0.38f, 2.4f, 0.34f * lGlow);
            }
        }
    }
    // Soft rising mist puffs above heated circular Jacuzzi Spa (-23.6, 0.76, 8.6)
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    for (int i = 0; i < 6; ++i) {
        float phase = std::fmod(t * 0.45f + static_cast<float>(i) * 0.166f, 1.0f);
        float a = 2.0f * PI * static_cast<float>(i) / 6.0f + t * 0.25f;
        float mx = -23.6f + std::cos(a) * (0.45f + phase * 0.55f);
        float mz = 8.6f + std::sin(a) * (0.45f + phase * 0.55f);
        float my = 0.76f + phase * 0.95f;
        glColor4f(0.92f, 0.97f, 1.0f, (1.0f - phase) * 0.16f);
        glPushMatrix();
        glTranslatef(mx, my, mz);
        glutSolidSphere(0.18f + 0.22f * phase, 8, 6);
        glPopMatrix();
    }
    glEnable(GL_LIGHTING);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    const float poolGlow = ctx.isNight() ? 0.64f : (ctx.isSunset() ? 0.40f : 0.14f);
    for (float lx : {-19.5f, -15.6f, -11.8f, -8.0f}) {
        glowSphere(ctx, lx, 0.28f, 16.6f, 0.12f, 0.22f, 0.86f, 1.0f, 3.0f, poolGlow);
    }
    glowSphere(ctx, -23.6f, 0.68f, 8.6f, 0.11f, 0.26f, 0.88f, 1.0f, 2.5f, poolGlow);
}

void drawKoiPondOpaque(const RenderContext& ctx) {
    const auto& tex = getTextures();
    constexpr float cx = -14.70f;
    constexpr float cz = -10.30f;

    // A separate inset slate basin on a broad travertine plinth.
    texturedBox(ctx, tex.limestone, 0.55f, cx, 0.10f, cz,
                7.85f, 0.24f, 5.90f, 0.66f, 0.64f, 0.58f, 40);
    texturedBox(ctx, tex.roofSlate, 0.65f, cx, 0.24f, cz,
                7.15f, 0.16f, 5.20f, 0.17f, 0.21f, 0.23f, 72);

    // Raised coping and champagne-bronze waterline reveal.
    texturedBox(ctx, tex.limestone, 0.52f, cx, 0.48f, cz - 2.58f,
                7.75f, 0.38f, 0.34f, 0.82f, 0.79f, 0.72f, 58);
    texturedBox(ctx, tex.limestone, 0.52f, cx, 0.48f, cz + 2.58f,
                7.75f, 0.38f, 0.34f, 0.82f, 0.79f, 0.72f, 58);
    texturedBox(ctx, tex.limestone, 0.52f, cx - 3.72f, 0.48f, cz,
                0.34f, 0.38f, 5.20f, 0.82f, 0.79f, 0.72f, 58);
    texturedBox(ctx, tex.limestone, 0.52f, cx + 3.72f, 0.48f, cz,
                0.34f, 0.38f, 5.20f, 0.82f, 0.79f, 0.72f, 58);
    box(ctx, cx, 0.32f, cz - 2.36f, 6.95f, 0.045f, 0.045f, 0.66f, 0.48f, 0.23f, 95);
    box(ctx, cx, 0.32f, cz + 2.36f, 6.95f, 0.045f, 0.045f, 0.66f, 0.48f, 0.23f, 95);
    box(ctx, cx - 3.46f, 0.32f, cz, 0.045f, 0.045f, 4.72f, 0.66f, 0.48f, 0.23f, 95);
    box(ctx, cx + 3.46f, 0.32f, cz, 0.045f, 0.045f, 4.72f, 0.66f, 0.48f, 0.23f, 95);

    // Natural boulders, lily pads and lotus blossoms.
    for (const auto& p : {V3{-17.70f, 0.34f, -12.10f}, V3{-11.80f, 0.34f, -8.55f},
                           V3{-18.00f, 0.34f, -8.80f}, V3{-11.45f, 0.34f, -12.05f}}) {
        sphere(ctx, p.x, p.y, p.z, 0.48f, 0.24f, 0.40f, 0.36f, 0.39f, 0.35f, 24);
    }
    const float pads[][2] = {
        {-16.70f, -9.15f}, {-12.65f, -11.70f}, {-16.85f, -11.90f}, {-12.20f, -9.20f}
    };
    for (int i = 0; i < 4; ++i) {
        sphere(ctx, pads[i][0], 0.445f, pads[i][1], 0.40f, 0.025f, 0.29f,
               0.15f, 0.42f, 0.23f, 24);
        sphere(ctx, pads[i][0] + 0.06f, 0.49f, pads[i][1] + 0.03f,
               0.10f, 0.045f, 0.10f, 0.98f, 0.72f, 0.78f, 35);
    }

    // Stepping-stone approach from the back of the guest wing.
    for (int i = 0; i < 4; ++i) {
        float px = -16.15f + i * 0.98f;
        texturedBox(ctx, tex.limestone, 0.8f, px, 0.12f, -6.95f,
                    0.78f, 0.22f, 0.58f, 0.72f, 0.70f, 0.63f, 42);
    }

    // Japanese stone lantern on the garden edge.
    texturedBox(ctx, tex.limestone, 0.6f, -19.15f, 0.18f, -8.45f,
                0.76f, 0.36f, 0.76f, 0.72f, 0.70f, 0.63f, 42);
    taperedCylinder(ctx, -19.15f, 0.35f, -8.45f, 0.20f, 0.14f, 1.15f,
                    0.66f, 0.64f, 0.58f, 16, 35);
    box(ctx, -19.15f, 1.45f, -8.45f, 0.72f, 0.24f, 0.72f, 0.68f, 0.66f, 0.60f, 36);
    box(ctx, -19.15f, 1.62f, -8.45f, 0.88f, 0.10f, 0.88f, 0.64f, 0.62f, 0.57f, 38);
    taperedCylinder(ctx, -19.15f, 1.67f, -8.45f, 0.48f, 0.08f, 0.28f,
                    0.62f, 0.60f, 0.55f, 16, 35);
    if (!ctx.shadowPass && ctx.warmLightStrength() > 0.08f) {
        glowSphere(ctx, -19.15f, 1.42f, -8.45f, 0.11f,
                   1.0f, 0.70f, 0.32f, 3.0f, 0.38f * ctx.warmLightStrength());
    }

    // Low planting and discreet path lights around the water garden.
    drawShrub(ctx, -19.05f, -11.00f, 0.62f);
    drawShrub(ctx, -10.35f, -8.65f, 0.56f);
    drawFlower(ctx, -18.75f, 0.0f, -12.55f, 0.95f, 0.66f, 0.32f, 0.82f);
    drawFlower(ctx, -10.75f, 0.0f, -12.45f, 0.96f, 0.78f, 0.58f, 0.78f);
    const float glow = ctx.warmLightStrength();
    for (float lx : {-17.45f, -11.95f}) {
        box(ctx, lx, 0.28f, -7.25f, 0.18f, 0.56f, 0.18f, 0.18f, 0.20f, 0.21f, 52);
        glowSphere(ctx, lx, 0.50f, -7.25f, 0.075f,
                   1.0f, 0.72f, 0.38f, 2.6f, 0.26f * glow);
    }
}


struct KoiSection {
    float x;
    float ry;
    float rz;
};

void koiBodyRadii(float x, float& ry, float& rz) {
    static constexpr KoiSection profile[] = {
        {-0.98f, 0.012f, 0.018f}, {-0.86f, 0.060f, 0.080f},
        {-0.67f, 0.118f, 0.145f}, {-0.43f, 0.170f, 0.205f},
        {-0.14f, 0.207f, 0.247f}, { 0.16f, 0.218f, 0.260f},
        { 0.39f, 0.198f, 0.232f}, { 0.57f, 0.148f, 0.178f},
        { 0.71f, 0.078f, 0.098f}, { 0.79f, 0.018f, 0.028f}
    };
    constexpr int count = static_cast<int>(sizeof(profile) / sizeof(profile[0]));
    x = std::clamp(x, profile[0].x, profile[count - 1].x);
    int index = 0;
    while (index < count - 2 && x > profile[index + 1].x) ++index;
    const float t0 = (x - profile[index].x) /
                     (profile[index + 1].x - profile[index].x);
    const float t = t0 * t0 * (3.0f - 2.0f * t0);
    ry = profile[index].ry + (profile[index + 1].ry - profile[index].ry) * t;
    rz = profile[index].rz + (profile[index + 1].rz - profile[index].rz) * t;
}

float koiBodyFlex(float x, float swimPhase) {
    const float tailInfluence = std::clamp((0.18f - x) / 1.12f, 0.0f, 1.0f);
    return std::sin(swimPhase * 8.0f + (x + 0.78f) * 2.7f) *
           0.050f * tailInfluence * tailInfluence;
}

void koiSurfacePoint(float x, float angle, float swimPhase, float lift,
                     float& y, float& z, float& ny, float& nz) {
    float ry = 0.0f, rz = 0.0f;
    koiBodyRadii(x, ry, rz);
    const float cs = std::cos(angle);
    const float sn = std::sin(angle);
    y = (ry + lift) * cs;
    z = (rz + lift) * sn + koiBodyFlex(x, swimPhase);
    ny = cs / std::max(0.018f, ry);
    nz = sn / std::max(0.018f, rz);
    const float inv = 1.0f / std::sqrt(ny * ny + nz * nz);
    ny *= inv;
    nz *= inv;
}

void drawKoiBody(const RenderContext& ctx, float r, float g, float b, float swimPhase) {
    constexpr int longitudinalSteps = 62;
    constexpr int radialSteps = 44;
    constexpr float firstX = -0.98f;
    constexpr float lastX = 0.79f;
    setMaterial(ctx, r, g, b, 112.0f);
    for (int i = 0; i < longitudinalSteps; ++i) {
        const float x0 = firstX + (lastX - firstX) *
                         static_cast<float>(i) / longitudinalSteps;
        const float x1 = firstX + (lastX - firstX) *
                         static_cast<float>(i + 1) / longitudinalSteps;
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= radialSteps; ++j) {
            const float angle = 2.0f * PI * static_cast<float>(j) / radialSteps;
            for (int end = 0; end < 2; ++end) {
                const float x = end == 0 ? x0 : x1;
                float y = 0.0f, z = 0.0f, ny = 0.0f, nz = 0.0f;
                koiSurfacePoint(x, angle, swimPhase, 0.0f, y, z, ny, nz);
                glNormal3f(0.0f, ny, nz);
                glVertex3f(x, y, z);
            }
        }
        glEnd();
    }
}

void drawKoiPatternPatch(const RenderContext& ctx, float swimPhase,
                         float centreX, float halfLength,
                         float centreAngle, float halfAngle,
                         float r, float g, float b) {
    constexpr int lengthSteps = 18;
    constexpr int angleSteps = 12;
    setMaterial(ctx, r, g, b, 105.0f);
    for (int i = 0; i < lengthSteps; ++i) {
        const float u0 = -1.0f + 2.0f * static_cast<float>(i) / lengthSteps;
        const float u1 = -1.0f + 2.0f * static_cast<float>(i + 1) / lengthSteps;
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= angleSteps; ++j) {
            const float v = -1.0f + 2.0f * static_cast<float>(j) / angleSteps;
            for (int end = 0; end < 2; ++end) {
                const float u = end == 0 ? u0 : u1;
                const float taper = std::sqrt(std::max(0.0f, 1.0f - u * u));
                const float waviness = 1.0f + 0.045f * std::sin(7.0f * u + 2.4f * v);
                const float x = centreX + u * halfLength;
                const float angle = centreAngle + v * halfAngle * taper * waviness;
                float y = 0.0f, z = 0.0f, ny = 0.0f, nz = 0.0f;
                koiSurfacePoint(x, angle, swimPhase, 0.006f, y, z, ny, nz);
                glNormal3f(0.0f, ny, nz);
                glVertex3f(x, y, z);
            }
        }
        glEnd();
    }
}

void drawKoiTail(const RenderContext& ctx, float phase,
                 float r, float g, float b) {
    // Koi have a compact, shallow forked caudal fin, not the tall fan of an angelfish.
    glPushMatrix();
    glTranslatef(-0.79f, 0.0f, 0.0f);
    glRotatef(std::sin(phase) * 17.0f, 0.0f, 1.0f, 0.0f);
    setMaterial(ctx, r * 0.92f, g * 0.90f, b * 0.88f, 72.0f);
    for (int lobe : {-1, 1}) {
        glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(-0.01f, 0.0f, 0.012f);
        for (int i = 0; i <= 18; ++i) {
            const float t = static_cast<float>(i) / 18.0f;
            const float s = std::sin(t * PI * 0.5f);
            const float x = -0.025f - 0.34f * s;
            const float y = static_cast<float>(lobe) * (0.018f + 0.235f * s);
            const float z = 0.012f + 0.012f * std::sin(t * PI);
            glVertex3f(x, y, z);
        }
        glEnd();
        for (int i = 3; i <= 15; i += 3) {
            const float t = static_cast<float>(i) / 18.0f;
            const float s = std::sin(t * PI * 0.5f);
            line3(ctx, {0.0f, 0.0f, 0.021f},
                  {-0.025f - 0.34f * s,
                   static_cast<float>(lobe) * (0.018f + 0.235f * s),
                   0.025f},
                  0.7f, 0.94f, 0.82f, 0.65f);
        }
    }
    glPopMatrix();
}

void drawKoiDorsalAndAnalFins(const RenderContext& ctx,
                              float r, float g, float b) {
    setMaterial(ctx, std::min(1.0f, r * 1.08f + 0.06f),
                std::min(1.0f, g * 1.04f + 0.05f),
                std::min(1.0f, b * 1.03f + 0.04f), 62.0f);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-0.15f, 0.18f, 0.0f);
    glVertex3f(-0.43f, 0.135f, 0.0f);
    glVertex3f(-0.34f, 0.245f, 0.0f);
    glVertex3f(-0.19f, 0.315f, 0.0f);
    glVertex3f(-0.02f, 0.295f, 0.0f);
    glVertex3f(0.14f, 0.205f, 0.0f);
    glVertex3f(0.19f, 0.17f, 0.0f);
    glEnd();
    for (int i = 0; i <= 6; ++i) {
        const float t = static_cast<float>(i) / 6.0f;
        line3(ctx, {-0.15f, 0.18f, 0.004f},
              {-0.40f + 0.56f * t, 0.15f + 0.16f * std::sin(t * PI), 0.006f},
              0.8f, 0.96f, 0.79f, 0.60f);
    }

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-0.42f, -0.135f, 0.0f);
    glVertex3f(-0.60f, -0.11f, 0.0f);
    glVertex3f(-0.53f, -0.20f, 0.0f);
    glVertex3f(-0.40f, -0.225f, 0.0f);
    glVertex3f(-0.28f, -0.17f, 0.0f);
    glEnd();
}

void drawKoiPectoralFin(const RenderContext& ctx, int side,
                        float finPhase, float r, float g, float b) {
    // Small swept pectoral paddle tucked against the shoulder, with restrained strokes.
    glPushMatrix();
    glTranslatef(0.10f, -0.060f, static_cast<float>(side) * 0.172f);
    glRotatef(std::sin(finPhase * 0.78f + side * 0.8f) * 13.0f,
              1.0f, 0.0f, 0.0f);
    setMaterial(ctx, std::min(1.0f, r * 0.88f + 0.08f),
                std::min(1.0f, g * 0.84f + 0.07f),
                std::min(1.0f, b * 0.80f + 0.06f), 58.0f, 0.0f, 0.0f, 0.0f, 0.94f);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(-0.075f, -0.018f, static_cast<float>(side) * 0.045f);
    glVertex3f(-0.20f, -0.060f, static_cast<float>(side) * 0.155f);
    glVertex3f(-0.29f, -0.095f, static_cast<float>(side) * 0.205f);
    glVertex3f(-0.22f, -0.055f, static_cast<float>(side) * 0.145f);
    glVertex3f(-0.09f, 0.012f, static_cast<float>(side) * 0.065f);
    glEnd();
    for (int i = 1; i <= 3; ++i) {
        const float t = static_cast<float>(i) / 4.0f;
        line3(ctx, {0.0f, 0.002f, 0.006f},
              {-0.29f * t, -0.095f * t, static_cast<float>(side) * 0.205f * t},
              0.65f, 0.96f, 0.84f, 0.68f);
    }
    glPopMatrix();
}

void drawKoiPelvicFins(const RenderContext& ctx, float finPhase,
                       float r, float g, float b) {
    for (int side : {-1, 1}) {
        glPushMatrix();
        glTranslatef(-0.24f, -0.145f, static_cast<float>(side) * 0.105f);
        glRotatef(std::sin(finPhase * 0.64f + side) * 9.0f, 1.0f, 0.0f, 0.0f);
        setMaterial(ctx, r * 0.82f + 0.10f, g * 0.82f + 0.08f,
                    b * 0.82f + 0.06f, 50.0f);
        glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(0.0f, 0.0f, 0.0f);
        glVertex3f(-0.09f, -0.015f, side * 0.035f);
        glVertex3f(-0.19f, -0.055f, side * 0.085f);
        glVertex3f(-0.12f, -0.065f, side * 0.065f);
        glEnd();
        glPopMatrix();
    }
}

void drawKoiGillArcs(const RenderContext& ctx, float phase) {
    // One short gill cover seam on either side; avoid repeated bands around the head.
    for (int side : {-1, 1}) {
        V3 previous{};
        for (int j = 0; j <= 7; ++j) {
            const float t = static_cast<float>(j) / 7.0f;
            const float a = static_cast<float>(side) * (0.46f + 0.46f * t);
            const float x = 0.43f - 0.035f * std::sin(t * PI);
            float y = 0.0f, z = 0.0f, ny = 0.0f, nz = 0.0f;
            koiSurfacePoint(x, a, phase, 0.010f, y, z, ny, nz);
            V3 current{x, y, z};
            if (j > 0) line3(ctx, previous, current, 0.65f, 0.48f, 0.33f, 0.25f);
            previous = current;
        }
    }
}

void drawKoiFish(const RenderContext& ctx, int variety, float scale, float phase) {
    const float finPhase = phase * 8.0f;
    float r = 0.94f, g = 0.88f, b = 0.73f;
    if (variety == 2) { r = 0.105f; g = 0.125f; b = 0.135f; }
    if (variety == 3) { r = 0.82f; g = 0.53f; b = 0.13f; }
    if (variety == 4) { r = 0.94f; g = 0.90f; b = 0.79f; }

    glPushMatrix();
    glScalef(scale, scale, scale);
    drawKoiTail(ctx, finPhase, r, g, b);
    drawKoiBody(ctx, r, g, b, phase);

    // Pattern plates are real surface patches, not protruding ellipsoid blobs.
    if (variety == 0) {  // Kohaku
        drawKoiPatternPatch(ctx, phase, 0.39f, 0.17f, 0.02f, 0.86f, 0.79f, 0.12f, 0.075f);
        drawKoiPatternPatch(ctx, phase, -0.19f, 0.20f, -0.02f, 0.82f, 0.84f, 0.16f, 0.09f);
    } else if (variety == 1) {  // Sanke
        drawKoiPatternPatch(ctx, phase, 0.34f, 0.16f, 0.02f, 0.82f, 0.82f, 0.13f, 0.075f);
        drawKoiPatternPatch(ctx, phase, -0.33f, 0.17f, -0.04f, 0.80f, 0.82f, 0.15f, 0.085f);
        drawKoiPatternPatch(ctx, phase, 0.00f, 0.085f, 1.30f, 0.35f, 0.10f, 0.12f, 0.12f);
        drawKoiPatternPatch(ctx, phase, 0.00f, 0.085f, -1.30f, 0.35f, 0.10f, 0.12f, 0.12f);
    } else if (variety == 2) {  // Showa
        drawKoiPatternPatch(ctx, phase, 0.39f, 0.18f, 0.0f, 0.88f, 0.90f, 0.84f, 0.69f);
        drawKoiPatternPatch(ctx, phase, -0.24f, 0.20f, 0.0f, 0.86f, 0.88f, 0.12f, 0.075f);
        drawKoiPatternPatch(ctx, phase, -0.60f, 0.11f, 0.0f, 0.72f, 0.91f, 0.87f, 0.72f);
    } else if (variety == 4) {  // Tancho
        drawKoiPatternPatch(ctx, phase, 0.43f, 0.105f, 0.0f, 0.88f, 0.78f, 0.08f, 0.075f);
    }

    drawKoiDorsalAndAnalFins(ctx, r, g, b);
    drawKoiPectoralFin(ctx, -1, finPhase, r, g, b);
    drawKoiPectoralFin(ctx, 1, finPhase, r, g, b);
    drawKoiPelvicFins(ctx, finPhase, r, g, b);
    drawKoiGillArcs(ctx, phase);

    // A compact, clearly defined head: eyes sit on both flanks, with barbels and a small mouth.
    for (int side : {-1, 1}) {
        sphere(ctx, 0.535f, 0.083f, static_cast<float>(side) * 0.145f,
               0.060f, 0.052f, 0.034f, 0.94f, 0.83f, 0.65f, 90.0f);
        sphere(ctx, 0.548f, 0.088f, static_cast<float>(side) * 0.168f,
               0.030f, 0.031f, 0.022f, 0.025f, 0.022f, 0.018f, 115.0f);
        sphere(ctx, 0.556f, 0.101f, static_cast<float>(side) * 0.182f,
               0.010f, 0.010f, 0.008f, 1.0f, 0.96f, 0.87f, 120.0f);
        line3(ctx, {0.655f, -0.018f, static_cast<float>(side) * 0.045f},
              {0.765f, -0.048f, static_cast<float>(side) * 0.075f},
              1.15f, 0.36f, 0.25f, 0.19f);
    }
    glPopMatrix();
}

void drawKoiPondWaterAndFish(const RenderContext& ctx) {
    if (ctx.shadowPass) return;
    const auto& tex = getTextures();
    constexpr float cx = -14.70f, cz = -10.30f;
    constexpr float offsets[5] = {0.1f, 1.8f, 3.3f, 4.55f, 5.4f};
    constexpr float scales[5] = {1.08f, 0.91f, 1.00f, 0.86f, 0.96f};

    // Koi stay mostly below the waterline; only their backs graze the surface.
    for (int i = 0; i < 5; ++i) {
        const float speed = 0.39f + 0.045f * static_cast<float>(i % 3);
        const float phase = ctx.timeSec * speed + offsets[i];
        const float rx = 2.03f - 0.14f * static_cast<float>(i % 2);
        const float rz = 1.30f - 0.10f * static_cast<float>(i % 3);
        const float x = cx + std::cos(phase) * rx;
        const float z = cz + std::sin(phase * 0.91f + i * 0.13f) * rz;
        const float dx = -std::sin(phase) * rx * speed;
        const float dz = std::cos(phase * 0.91f + i * 0.13f) * rz * 0.91f * speed;
        // OpenGL's positive X axis rotates toward negative Z around +Y.
        // Negating atan2 keeps each fish pointed along its actual swimming tangent.
        const float heading = -std::atan2(dz, dx) * 180.0f / PI;
        glPushMatrix();
        glTranslatef(x, 0.218f + std::sin(ctx.timeSec * 1.55f + i) * 0.012f, z);
        glRotatef(heading, 0.0f, 1.0f, 0.0f);
        glRotatef(std::sin(phase * 2.0f + i) * 2.0f, 0.0f, 0.0f, 1.0f);
        drawKoiFish(ctx, i, scales[i], phase);
        glPopMatrix();
    }

    // No decorative halos or torus rings around the fish; keep the pond surface clean.

    // Transparent moving caustics over the fish make them read as submerged.
    const float drift = std::fmod(ctx.timeSec * 0.055f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    texturedQuad(ctx, tex.caustic, drift, drift * 0.65f, 3.0f + drift, 2.0f + drift,
                 {cx - 3.43f, 0.415f, cz - 2.38f},
                 {cx + 3.43f, 0.415f, cz - 2.38f},
                 {cx + 3.43f, 0.415f, cz + 2.38f},
                 {cx - 3.43f, 0.415f, cz + 2.38f},
                 0.0f, 1.0f, 0.0f, 0.12f, 0.49f, 0.54f, 118.0f, 0.17f);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void drawTennisCourtAndGazebo(const RenderContext& ctx) {
    const auto& tex = getTextures();
    const float glow = ctx.warmLightStrength();

    // --- REAR-EAST CHAMPIONSHIP TENNIS COURT (x: 15.5 .. 33.5, z: -24.5 .. -11.0) ---
    const float tx = 24.5f, tz = -17.75f;
    // Outer stone apron & tournament blue-emerald hardcourt surface
    texturedBox(ctx, tex.limestone, 0.45f, tx, 0.03f, tz, 18.8f, 0.06f, 13.8f, 0.66f, 0.64f, 0.58f, 30);
    box(ctx, tx, 0.065f, tz, 17.6f, 0.03f, 12.6f, 0.14f, 0.36f, 0.52f, 24);
    box(ctx, tx, 0.078f, tz, 14.6f, 0.02f, 8.6f, 0.16f, 0.46f, 0.34f, 22);
    // Crisp white tournament court lines
    box(ctx, tx, 0.092f, tz - 4.25f, 14.6f, 0.015f, 0.09f, 0.96f, 0.96f, 0.96f, 30);
    box(ctx, tx, 0.092f, tz + 4.25f, 14.6f, 0.015f, 0.09f, 0.96f, 0.96f, 0.96f, 30);
    box(ctx, tx, 0.092f, tz - 3.25f, 14.6f, 0.015f, 0.07f, 0.96f, 0.96f, 0.96f, 30);
    box(ctx, tx, 0.092f, tz + 3.25f, 14.6f, 0.015f, 0.07f, 0.96f, 0.96f, 0.96f, 30);
    box(ctx, tx - 7.30f, 0.092f, tz, 0.09f, 0.015f, 8.55f, 0.96f, 0.96f, 0.96f, 30);
    box(ctx, tx + 7.30f, 0.092f, tz, 0.09f, 0.015f, 8.55f, 0.96f, 0.96f, 0.96f, 30);
    box(ctx, tx - 3.95f, 0.092f, tz, 0.07f, 0.015f, 6.55f, 0.96f, 0.96f, 0.96f, 30);
    box(ctx, tx + 3.95f, 0.092f, tz, 0.07f, 0.015f, 6.55f, 0.96f, 0.96f, 0.96f, 30);
    box(ctx, tx, 0.092f, tz, 7.90f, 0.015f, 0.07f, 0.96f, 0.96f, 0.96f, 30);
    // Center tennis net & posts
    cylinder(ctx, tx, 0.08f, tz - 4.55f, 0.06f, 1.05f, 0.14f, 0.15f, 0.16f, 10, 70);
    cylinder(ctx, tx, 0.08f, tz + 4.55f, 0.06f, 1.05f, 0.14f, 0.15f, 0.16f, 10, 70);
    box(ctx, tx, 0.98f, tz, 0.05f, 0.09f, 9.10f, 0.96f, 0.96f, 0.96f, 30);
    box(ctx, tx, 0.56f, tz, 0.03f, 0.80f, 9.05f, 0.16f, 0.18f, 0.20f, 18);
    // Court perimeter posts & 4 stadium floodlights
    for (float fx : {tx - 9.0f, tx + 9.0f}) {
        for (float fz : {tz - 6.4f, tz + 6.4f}) {
            cylinder(ctx, fx, 0.06f, fz, 0.09f, 5.20f, 0.16f, 0.17f, 0.19f, 10, 68);
            box(ctx, fx, 5.28f, fz, 0.55f, 0.24f, 0.36f, 0.20f, 0.21f, 0.23f, 75);
            glowSphere(ctx, fx, 5.14f, fz, 0.14f, 0.96f, 0.98f, 1.0f, 2.5f, 0.35f * glow);
        }
    }

    // --- REAR-CENTER CLASSICAL OCTAGONAL MARBLE GAZEBO (x = 0.0, z = -21.2) ---
    const float gx = 0.0f, gz = -21.2f;
    taperedCylinder(ctx, gx, 0.0f, gz, 3.35f, 3.25f, 0.24f, 0.82f, 0.80f, 0.74f, 8, 45);
    taperedCylinder(ctx, gx, 0.24f, gz, 3.05f, 2.98f, 0.18f, 0.92f, 0.89f, 0.84f, 8, 75);
    for (int i = 0; i < 8; ++i) {
        float a = 2.0f * PI * static_cast<float>(i) / 8.0f + PI / 8.0f;
        float px = gx + std::cos(a) * 2.55f;
        float pz = gz + std::sin(a) * 2.55f;
        taperedCylinder(ctx, px, 0.42f, pz, 0.18f, 0.14f, 2.95f, 0.88f, 0.86f, 0.80f, 14, 52);
        box(ctx, px, 3.42f, pz, 0.44f, 0.16f, 0.44f, 0.86f, 0.83f, 0.76f, 55);
    }
    // Domed slate & champagne-gold gazebo roof + warm lantern
    taperedCylinder(ctx, gx, 3.50f, gz, 3.35f, 2.75f, 0.45f, 0.16f, 0.17f, 0.19f, 8, 55);
    taperedCylinder(ctx, gx, 3.95f, gz, 2.75f, 0.28f, 1.35f, 0.18f, 0.19f, 0.22f, 8, 60);
    sphere(ctx, gx, 5.42f, gz, 0.22f, 0.34f, 0.22f, 0.90f, 0.72f, 0.30f, 105);
    glowSphere(ctx, gx, 3.12f, gz, 0.18f, 1.0f, 0.78f, 0.42f, 2.8f, 0.38f * glow);
    // Cascading Bougainvillea floral clusters & foliage garlands draped along the gazebo eaves
    if (!ctx.shadowPass) {
        for (int i = 0; i < 16; ++i) {
            float a = 2.0f * PI * static_cast<float>(i) / 16.0f;
            float bx = gx + std::cos(a) * 2.95f;
            float bz = gz + std::sin(a) * 2.95f;
            sphere(ctx, bx, 3.42f, bz, 0.36f, 0.26f, 0.36f, 0.14f, 0.42f, 0.18f, 18);
            sphere(ctx, bx + std::cos(a) * 0.12f, 3.36f, bz + std::sin(a) * 0.12f,
                   0.24f, 0.22f, 0.24f,
                   (i % 2) ? 0.92f : 0.86f, (i % 2) ? 0.18f : 0.28f, (i % 2) ? 0.52f : 0.68f, 26);
        }
    }
    // Stone pathway connecting rear terrace to gazebo
    texturedBox(ctx, tex.limestone, 0.5f, 0.0f, 0.04f, -16.6f, 2.6f, 0.08f, 4.8f, 0.80f, 0.78f, 0.72f, 36);
}

void drawGardenAccents(const RenderContext& ctx) {
    const float colours[][3] = {
        {0.96f, 0.24f, 0.40f}, {0.96f, 0.58f, 0.14f}, {0.70f, 0.34f, 0.90f},
        {0.98f, 0.78f, 0.86f}, {0.98f, 0.92f, 0.58f}, {0.24f, 0.65f, 0.95f}
    };
    for (int i = 0; i < 8; ++i) {
        float z = 8.6f + i * 1.10f;
        const float* c = colours[i % 6];
        drawFlower(ctx, -4.15f, 0.0f, z, c[0], c[1], c[2], 0.84f);
        drawFlower(ctx, 4.85f, 0.0f, z, c[(i + 2) % 6], c[(i + 1) % 6], c[2], 0.84f);
    }
    for (int i = 0; i < 24; ++i) {
        float x = -22.0f + i * 0.72f;
        const float* c = colours[i % 6];
        drawFlower(ctx, x, 0.0f, 18.8f, c[0], c[1], c[2], 0.82f);
    }
    for (int i = 0; i < 24; ++i) {
        float x = -30.0f + i * 2.55f;
        const float* c = colours[(i + 1) % 6];
        drawShrub(ctx, x, -25.8f, 0.68f);
        drawFlower(ctx, x - 0.35f, 0.0f, -25.0f, c[0], c[1], c[2], 0.82f);
        drawFlower(ctx, x + 0.35f, 0.0f, -25.0f, c[2], c[0], c[1], 0.82f);
    }

    const float glow = ctx.warmLightStrength();
    const float bollardCoords[][2] = {
        {-1.55f, 9.5f}, {-1.55f, 13.5f}, {-1.55f, 17.0f},
        {2.25f, 9.5f}, {2.25f, 13.5f}, {2.25f, 17.0f},
        {7.4f, 26.5f}, {7.4f, 29.5f}, {16.6f, 26.5f}, {16.6f, 29.5f},
        {27.8f, 15.0f}, {27.8f, 9.0f}
    };
    for (const auto& pt : bollardCoords) {
        box(ctx, pt[0], 0.44f, pt[1], 0.25f, 0.88f, 0.25f, 0.20f, 0.21f, 0.22f, 40);
        box(ctx, pt[0], 0.92f, pt[1], 0.34f, 0.08f, 0.34f, 0.86f, 0.68f, 0.30f, 85);
        glowSphere(ctx, pt[0], 0.82f, pt[1], 0.095f, 1.0f, 0.68f, 0.30f, 2.5f, 0.34f * glow);
    }
}

void drawTreesAndShrubs(const RenderContext& ctx) {
    // Grand Palm-Lined Boulevard & Compound Perimeter
    for (float pz : {23.0f, 27.5f}) {
        drawPalm(ctx, 5.2f, pz, 1.18f);
        drawPalm(ctx, 18.8f, pz, 1.18f);
    }
    drawPalm(ctx, -33.2f, 3.5f, 1.28f);
    drawPalm(ctx, 32.5f, 3.5f, 1.28f);
    drawPalm(ctx, -33.5f, 22.5f, 1.15f);
    drawPalm(ctx, 32.5f, 22.5f, 1.15f);
    drawPalm(ctx, -29.5f, -20.5f, 1.22f);
    drawPalm(ctx, 34.5f, -24.0f, 1.20f);

    // Tall Mediterranean Cypress Spires framing gates, corners & rear axis
    drawCypress(ctx, 2.8f, 29.8f, 1.18f);
    drawCypress(ctx, 21.2f, 29.8f, 1.18f);
    drawCypress(ctx, -34.8f, 29.2f, 1.28f);
    drawCypress(ctx, 34.8f, 29.2f, 1.28f);
    drawCypress(ctx, -34.5f, -25.2f, 1.38f);
    drawCypress(ctx, 34.8f, -25.5f, 1.38f);
    drawCypress(ctx, -5.8f, -21.2f, 1.20f);
    drawCypress(ctx, 5.8f, -21.2f, 1.20f);

    // Lush Canopy Shade Trees
    drawCanopyTree(ctx, -29.5f, -11.5f, 1.42f);
    drawCanopyTree(ctx, 31.5f, -5.5f, 1.35f);
    drawCanopyTree(ctx, -34.0f, 13.0f, 1.15f);
    drawCanopyTree(ctx, -24.5f, 24.5f, 1.25f);

    for (int i = 0; i < 12; ++i) {
        drawShrub(ctx, -32.5f + i * 2.8f, 29.8f, 0.78f);
    }
}

void drawAmbientCritters(const RenderContext& ctx) {
    if (ctx.shadowPass) return;
    if (ctx.mode == LightingMode::Daylight) {
        glDisable(GL_LIGHTING);
        for (int i = 0; i < 10; ++i) {
            float t = ctx.timeSec * 1.3f + i * 1.7f;
            float bx = -22.0f + i * 5.0f + std::sin(t * 0.9f) * 1.5f;
            float bz = 14.0f + std::cos(t * 0.7f) * 3.0f;
            float by = 1.25f + std::sin(t * 2.3f) * 0.25f;
            float flap = std::sin(ctx.timeSec * 16.0f + i) * 0.08f;
            glColor3f(i % 2 ? 0.98f : 0.45f, i % 2 ? 0.72f : 0.85f, i % 2 ? 0.22f : 0.98f);
            glBegin(GL_TRIANGLES);
            glVertex3f(bx, by, bz);
            glVertex3f(bx - 0.10f, by + 0.06f + flap, bz - 0.06f);
            glVertex3f(bx - 0.10f, by + 0.06f + flap, bz + 0.06f);
            glVertex3f(bx, by, bz);
            glVertex3f(bx + 0.10f, by + 0.06f + flap, bz + 0.06f);
            glVertex3f(bx + 0.10f, by + 0.06f + flap, bz - 0.06f);
            glEnd();
        }
        glEnable(GL_LIGHTING);
    } else {
        for (int i = 0; i < 28; ++i) {
            float t = ctx.timeSec * 0.75f + i * 2.1f;
            float fx = -28.0f + hash2D(i, 3) * 56.0f + std::sin(t) * 1.4f;
            float fz = -22.0f + hash2D(i, 7) * 48.0f + std::cos(t * 0.8f) * 1.4f;
            float fy = 0.85f + hash2D(i, 13) * 2.0f + std::sin(t * 1.7f) * 0.35f;
            float pulse = 0.35f + 0.65f * (0.5f + 0.5f * std::sin(ctx.timeSec * 3.1f + i * 1.4f));
            glowSphere(ctx, fx, fy, fz, 0.038f, 0.95f, 0.92f, 0.42f, 2.8f, 0.38f * pulse);
        }
    }
}

}  // namespace

void drawSkyAndBackdrop(const RenderContext& ctx) {
    GLint viewport[4] = {0, 0, 1440, 960};
    glGetIntegerv(GL_VIEWPORT, viewport);
    const float width = static_cast<float>(std::max(1, viewport[2]));
    const float height = static_cast<float>(std::max(1, viewport[3]));

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glShadeModel(GL_SMOOTH);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, width, 0.0, height);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glBegin(GL_QUAD_STRIP);
    for (int y = 0; y <= static_cast<int>(height); y += 6) {
        float r, g, b;
        skyColorAt(ctx, static_cast<float>(y) / height, r, g, b);
        glColor3f(r, g, b);
        glVertex2f(0.0f, static_cast<float>(y));
        glVertex2f(width, static_cast<float>(y));
    }
    glEnd();

    glBegin(GL_QUAD_STRIP);
    for (int y = 0; y <= static_cast<int>(height * 0.25f); y += 6) {
        const float t = static_cast<float>(y) / (height * 0.25f);
        const float a = (ctx.isNight() ? 0.06f : 0.16f) * (1.0f - t);
        if (ctx.isSunset()) glColor4f(0.98f, 0.68f, 0.42f, a);
        else if (ctx.isNight()) glColor4f(0.14f, 0.22f, 0.36f, a);
        else glColor4f(0.84f, 0.91f, 0.94f, a);
        glVertex2f(0.0f, static_cast<float>(y));
        glVertex2f(width, static_cast<float>(y));
    }
    glEnd();

    drawSunOrMoon(ctx, width, height);

    const float drift1 = std::fmod(ctx.timeSec * 4.5f, width * 1.3f) - width * 0.15f;
    const float drift2 = std::fmod(ctx.timeSec * 2.8f + width * 0.45f, width * 1.3f) - width * 0.15f;
    const float drift3 = std::fmod(ctx.timeSec * 3.5f + width * 0.85f, width * 1.3f) - width * 0.15f;

    if (ctx.mode == LightingMode::Daylight) {
        softCloudBank(drift1, height * 0.77f, width * 0.16f, height * 0.050f, 0.22f,
                      0.99f, 0.995f, 1.0f, 0.50f, 0.62f, 0.74f);
        softCloudBank(drift2, height * 0.88f, width * 0.12f, height * 0.036f, 0.16f,
                      0.99f, 0.995f, 1.0f, 0.52f, 0.64f, 0.76f);
        softCloudBank(drift3, height * 0.64f, width * 0.14f, height * 0.042f, 0.18f,
                      0.98f, 0.99f, 1.0f, 0.50f, 0.62f, 0.72f);
    } else if (ctx.mode == LightingMode::Sunset) {
        softCloudBank(drift1, height * 0.74f, width * 0.17f, height * 0.052f, 0.24f,
                      1.0f, 0.76f, 0.58f, 0.44f, 0.24f, 0.38f);
        softCloudBank(drift2, height * 0.85f, width * 0.13f, height * 0.038f, 0.18f,
                      0.98f, 0.68f, 0.56f, 0.36f, 0.20f, 0.34f);
        softCloudBank(drift3, height * 0.58f, width * 0.15f, height * 0.044f, 0.20f,
                      1.0f, 0.82f, 0.52f, 0.48f, 0.28f, 0.36f);
    } else {
        softCloudBank(drift1, height * 0.76f, width * 0.16f, height * 0.045f, 0.10f,
                      0.18f, 0.25f, 0.38f, 0.06f, 0.09f, 0.16f);
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

void drawEnvironmentOpaque(const RenderContext& ctx) {
    const auto& tex = getTextures();

    box(ctx, 0.0f, -0.35f, 0.0f, 280.0f, 0.30f, 280.0f,
        ctx.isNight() ? 0.05f : 0.15f,
        ctx.isNight() ? 0.11f : 0.29f,
        ctx.isNight() ? 0.06f : 0.14f, 10.0f);
    drawDistantHills(ctx);

    // Manicured estate lawn (76m x 60m, top at y = 0.0)
    texturedBox(ctx, tex.grass, 0.14f, 0.0f, -0.15f, 2.0f, 76.0f, 0.30f, 60.0f,
                0.22f, 0.49f, 0.20f, 14.0f);

    // Grand travertine motor court & sweeping boulevard driveway (top at y = 0.03)
    texturedBox(ctx, tex.paving, 0.24f, 11.4f, 0.015f, 16.0f, 33.0f, 0.03f, 21.0f,
                0.70f, 0.67f, 0.60f, 38.0f);
    texturedBox(ctx, tex.paving, 0.24f, 12.0f, 0.015f, 31.0f, 9.6f, 0.03f, 12.0f,
                0.66f, 0.63f, 0.56f, 34.0f);

    // Grand arrival landing
    texturedBox(ctx, tex.limestone, 0.5f, 0.35f, 0.04f, 7.0f, 10.8f, 0.08f, 3.8f,
                0.78f, 0.76f, 0.70f, 36.0f);
    drawTwinReflectingPondsAndBridge(ctx);

    drawEstateGateAndWalls(ctx);
    drawMotorCourtFountain(ctx);
    drawPoolOpaqueAndWaterfall(ctx);
    drawKoiPondOpaque(ctx);
    drawTennisCourtAndGazebo(ctx);
    drawSunDeckAndCabana(ctx);
    drawTreesAndShrubs(ctx);
    drawGardenAccents(ctx);
}

void drawEnvironmentShadowCasters(const RenderContext& ctx) {
    drawEstateGateAndWalls(ctx);
    drawMotorCourtFountain(ctx);
    drawPoolOpaqueAndWaterfall(ctx);
    drawKoiPondOpaque(ctx);
    drawTennisCourtAndGazebo(ctx);
    drawSunDeckAndCabana(ctx);
    drawTreesAndShrubs(ctx);
}

void drawEnvironmentTransparent(const RenderContext& ctx) {
    drawAnimatedPoolWaterAndParticles(ctx);
    drawKoiPondWaterAndFish(ctx);
    drawAmbientCritters(ctx);
}

}  // namespace aurelia
