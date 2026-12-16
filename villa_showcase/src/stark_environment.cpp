#include "stark_environment.hpp"
#include "primitives.hpp"
#include "textures.hpp"
#include <GL/glut.h>
#include <cmath>

namespace aurelia {
namespace {
float coastWave(float x, float z, float t) {
    return 0.17f * std::sin(x * 0.13f + t * 0.72f) * std::cos(z * 0.075f - t * 0.48f)
         + 0.075f * std::sin((x + z) * 0.22f + t * 1.15f);
}

void drawCoastalCliff(const RenderContext& ctx) {
    constexpr int slices = 96;
    for (int layer = 0; layer < 8; ++layer) {
        const float topY = -static_cast<float>(layer) * 2.05f;
        const float bottomY = topY - 2.08f;
        for (int i = 0; i < slices; ++i) {
            const float x0 = -48.0f + 96.0f * i / slices;
            const float x1 = -48.0f + 96.0f * (i + 1) / slices;
            const float ridge0 = -17.6f - 0.42f * std::sin(x0 * 0.16f) - 0.22f * std::sin(x0 * 0.43f);
            const float ridge1 = -17.6f - 0.42f * std::sin(x1 * 0.16f) - 0.22f * std::sin(x1 * 0.43f);
            const float variation = hash2D(i, layer);
            const float base = (layer % 2 == 0 ? 0.42f : 0.34f) + 0.10f * variation;
            const float r = base, g = base * (0.72f + 0.08f * variation), b = g * 0.72f;
            quad(ctx,
                 {x1, topY, ridge1 - layer * 0.10f}, {x0, topY, ridge0 - layer * 0.10f},
                 {x0, bottomY, ridge0 - 0.34f - layer * 0.10f},
                 {x1, bottomY, ridge1 - 0.34f - layer * 0.10f},
                 0.0f, 0.10f, -0.99f, r, g, b, 7.0f);
        }
    }
    for (int i = 0; i < 26; ++i) {
        const float x = -42.0f + i * 3.25f;
        const float size = 1.1f + 1.3f * hash2D(i, 31);
        sphere(ctx, x, -15.0f + size * 0.36f, -19.2f - 0.7f * hash2D(i, 17),
               size * 1.45f, size * 0.84f, size * 0.72f,
               0.36f, 0.27f, 0.21f, 8.0f);
    }
}

void drawBluffTop(const RenderContext& ctx) {
    const auto& tex = getTextures();
    texturedBox(ctx, tex.grass, 0.18f, 0.0f, -0.34f, -1.5f,
                78.0f, 0.68f, 42.0f, 0.66f, 0.73f, 0.60f, 12.0f);
    texturedBox(ctx, tex.concrete, 0.28f, 0.0f, -0.01f, -13.6f,
                70.0f, 0.18f, 7.6f, 0.76f, 0.78f, 0.77f, 42.0f);
    texturedBox(ctx, tex.concrete, 0.24f, 0.0f, -0.015f, 13.6f,
                31.0f, 0.10f, 7.4f, 0.62f, 0.65f, 0.66f, 65.0f);
}

void drawCoastalPlanting(const RenderContext& ctx) {
    for (int i = 0; i < 7; ++i) {
        const float x = -27.0f + i * 9.0f;
        const float z = -13.0f + 0.8f * std::sin(i * 1.3f);
        taperedCylinder(ctx, x, 0.0f, z, 0.11f, 0.045f, 1.2f, 0.30f, 0.22f, 0.15f, 10, 12.0f);
        sphere(ctx, x, 1.35f, z, 0.72f, 0.55f, 0.76f, 0.12f, 0.30f, 0.17f, 12.0f);
        sphere(ctx, x - 0.48f, 1.10f, z + 0.18f, 0.43f, 0.36f, 0.48f, 0.16f, 0.38f, 0.20f, 12.0f);
    }
    for (int i = 0; i < 5; ++i) {
        const float x = (i % 2 == 0 ? -1.0f : 1.0f) * (23.0f + i * 1.5f);
        const float z = -3.0f + i * 4.2f;
        taperedCylinder(ctx, x, 0.0f, z, 0.19f, 0.11f, 4.2f, 0.38f, 0.25f, 0.16f, 12, 16.0f);
        sphere(ctx, x, 4.4f, z, 0.92f, 1.0f, 0.88f, 0.10f, 0.32f, 0.17f, 16.0f);
    }
}

void drawPacificSurface(const RenderContext& ctx) {
    if (ctx.shadowPass) return;
    constexpr int xSteps = 56, zSteps = 72;
    constexpr float xMin = -125.0f, xMax = 125.0f, zMin = -280.0f, zMax = -18.0f;
    const float t = ctx.timeSec;
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    for (int iz = 0; iz < zSteps; ++iz) {
        const float z0 = zMin + (zMax - zMin) * static_cast<float>(iz) / zSteps;
        const float z1 = zMin + (zMax - zMin) * static_cast<float>(iz + 1) / zSteps;
        const float depth = static_cast<float>(iz) / zSteps;
        glBegin(GL_QUAD_STRIP);
        for (int ix = 0; ix <= xSteps; ++ix) {
            const float x = xMin + (xMax - xMin) * static_cast<float>(ix) / xSteps;
            const float y0 = -15.3f + coastWave(x, z0, t);
            const float y1 = -15.3f + coastWave(x, z1, t);
            const float glint = 0.5f + 0.5f * std::sin(x * 0.42f + z0 * 0.16f + t * 2.0f);
            glColor4f(0.025f + 0.035f * depth + 0.035f * glint,
                      0.24f + 0.10f * depth + 0.08f * glint,
                      0.38f + 0.16f * depth + 0.09f * glint, 0.96f);
            glVertex3f(x, y0, z0);
            glVertex3f(x, y1, z1);
        }
        glEnd();
    }
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    for (int i = 0; i < 145; ++i) {
        const float x = -115.0f + hash2D(i, 1) * 230.0f;
        const float z = -24.0f - hash2D(i, 2) * 220.0f;
        const float length = 0.8f + hash2D(i, 3) * 5.0f;
        glColor4f(0.55f, 0.82f, 0.92f, 0.08f + 0.14f * hash2D(i, 4));
        glBegin(GL_LINES);
        glVertex3f(x, -15.0f + coastWave(x, z, t), z);
        glVertex3f(x + length, -15.0f + coastWave(x + length, z + 0.3f, t), z + 0.3f);
        glEnd();
    }
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    for (int i = 0; i < 34; ++i) {
        const float x = -34.0f + i * 2.05f;
        const float drift = std::sin(t * 1.4f + i * 0.8f) * 0.8f;
        glColor4f(0.80f, 0.93f, 0.98f, 0.26f);
        glBegin(GL_LINES);
        glVertex3f(x, -15.05f + coastWave(x, -21.2f - drift, t), -21.2f - drift);
        glVertex3f(x + 1.2f, -15.02f + coastWave(x + 1.2f, -21.6f - drift, t), -21.6f - drift);
        glEnd();
    }
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}
} // namespace

void drawStarkEnvironmentOpaque(const RenderContext& ctx) {
    drawBluffTop(ctx);
    drawCoastalCliff(ctx);
    drawCoastalPlanting(ctx);
}
void drawStarkEnvironmentShadowCasters(const RenderContext& ctx) {
    (void)ctx; // Coastal bluff is the receiver; the residence provides shadows.
}
void drawStarkEnvironmentTransparent(const RenderContext& ctx) {
    drawPacificSurface(ctx);
}
} // namespace aurelia
