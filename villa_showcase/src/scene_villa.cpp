#include "scene_villa.hpp"
#include "primitives.hpp"
#include "textures.hpp"

#include <GL/glut.h>
#include <GL/glu.h>
#include <algorithm>
#include <cmath>

namespace aurelia {
namespace {

void drawWindowMullions(const RenderContext& ctx, float x, float y, float z,
                        float w, float h, bool horizontalBars, bool rotatedY = false,
                        bool goldTrim = false) {
    glPushMatrix();
    glTranslatef(x, y, z);
    if (rotatedY) glRotatef(90.0f, 0.0f, 1.0f, 0.0f);

    const float frame = 0.085f;
    const float mr = goldTrim ? 0.72f : 0.11f;
    const float mg = goldTrim ? 0.58f : 0.10f;
    const float mb = goldTrim ? 0.26f : 0.095f;
    const float mShine = goldTrim ? 105.0f : 80.0f;

    box(ctx, -w * 0.5f, 0, 0, frame, h + frame, 0.14f, mr, mg, mb, mShine);
    box(ctx, w * 0.5f, 0, 0, frame, h + frame, 0.14f, mr, mg, mb, mShine);
    box(ctx, 0, -h * 0.5f, 0, w + frame, frame, 0.14f, mr, mg, mb, mShine);
    box(ctx, 0, h * 0.5f, 0, w + frame, frame, 0.14f, mr, mg, mb, mShine);

    const int divisions = std::max(1, static_cast<int>(w / 1.50f));
    for (int i = 1; i < divisions; ++i) {
        float mx = -w * 0.5f + w * static_cast<float>(i) / divisions;
        box(ctx, mx, 0, 0, 0.042f, h - 0.06f, 0.11f, 0.12f, 0.12f, 0.13f, 75);
    }
    if (horizontalBars) {
        box(ctx, 0, h * 0.16f, 0, w - 0.06f, 0.042f, 0.11f, 0.12f, 0.12f, 0.13f, 75);
    }
    glPopMatrix();
}

void drawGlassPaneTransparent(const RenderContext& ctx, float x, float y, float z,
                              float w, float h, bool rotatedY = false) {
    if (ctx.shadowPass) return;
    glPushMatrix();
    glTranslatef(x, y, z);
    if (rotatedY) glRotatef(90.0f, 0.0f, 1.0f, 0.0f);

    float gr = 0.28f, gg = 0.52f, gb = 0.66f, ga = 0.17f;
    if (ctx.isSunset()) {
        gr = 0.50f; gg = 0.44f; gb = 0.52f; ga = 0.14f;
    } else if (ctx.isNight()) {
        gr = 0.18f; gg = 0.30f; gb = 0.44f; ga = 0.12f;
    }
    quad(ctx, {-w * 0.5f, -h * 0.5f, 0.0f}, {w * 0.5f, -h * 0.5f, 0.0f},
         {w * 0.5f, h * 0.5f, 0.0f}, {-w * 0.5f, h * 0.5f, 0.0f},
         0, 0, 1, gr, gg, gb, 120.0f, ga);

    quad(ctx, {-w * 0.36f, -h * 0.45f, 0.01f}, {-w * 0.18f, -h * 0.45f, 0.01f},
         {w * 0.24f, h * 0.45f, 0.01f}, {w * 0.06f, h * 0.45f, 0.01f},
         0, 0, 1, 0.86f, 0.93f, 1.0f, 125.0f, 0.10f);
    glPopMatrix();
}

void drawIndoorPlant(const RenderContext& ctx, float x, float y, float z, float scale = 1.0f) {
    taperedCylinder(ctx, x, y, z, 0.16f * scale, 0.22f * scale, 0.42f * scale,
                    0.84f, 0.68f, 0.30f, 14, 95);
    cylinder(ctx, x, y + 0.40f * scale, z, 0.045f * scale, 0.72f * scale,
             0.32f, 0.18f, 0.09f, 10);
    sphere(ctx, x, y + 1.15f * scale, z, 0.38f * scale, 0.42f * scale, 0.38f * scale,
           0.13f, 0.42f, 0.18f, 22);
    sphere(ctx, x - 0.18f * scale, y + 0.96f * scale, z + 0.12f * scale,
           0.24f * scale, 0.26f * scale, 0.24f * scale, 0.16f, 0.48f, 0.21f, 22);
    sphere(ctx, x + 0.18f * scale, y + 1.00f * scale, z - 0.10f * scale,
           0.24f * scale, 0.26f * scale, 0.24f * scale, 0.11f, 0.36f, 0.15f, 22);
}

void drawBookshelf(const RenderContext& ctx, float x, float y, float z,
                   float w, float h, float d, bool alongZ, float emitScale) {
    const auto& tex = getTextures();
    texturedBox(ctx, tex.wood, 0.8f, x, y + h * 0.5f, z, w, h, d, 0.40f, 0.24f, 0.12f, 40);
    // Warm backlit shelves & colorful book spines
    const float bookCols[5][3] = {
        {0.78f, 0.24f, 0.22f}, {0.20f, 0.44f, 0.68f}, {0.86f, 0.70f, 0.30f},
        {0.22f, 0.52f, 0.36f}, {0.88f, 0.84f, 0.76f}
    };
    const int shelves = 4;
    for (int s = 0; s < shelves; ++s) {
        float sy = y + 0.32f + s * (h - 0.45f) / shelves;
        if (alongZ) {
            box(ctx, x - (x > 0 ? 0.08f : -0.08f), sy, z, 0.06f, 0.04f, d * 0.88f,
                1.0f, 0.78f, 0.44f, 60, 0.7f * emitScale, 0.5f * emitScale, 0.2f * emitScale);
            for (int b = 0; b < 7; ++b) {
                float bz = z - d * 0.36f + b * (d * 0.72f / 6.0f);
                const float* c = bookCols[(s * 3 + b) % 5];
                box(ctx, x - (x > 0 ? 0.12f : -0.12f), sy + 0.14f, bz, 0.14f, 0.24f, 0.09f,
                    c[0], c[1], c[2], 24);
            }
        } else {
            box(ctx, x, sy, z + 0.08f, w * 0.88f, 0.04f, 0.06f,
                1.0f, 0.78f, 0.44f, 60, 0.7f * emitScale, 0.5f * emitScale, 0.2f * emitScale);
            for (int b = 0; b < 7; ++b) {
                float bx = x - w * 0.36f + b * (w * 0.72f / 6.0f);
                const float* c = bookCols[(s * 3 + b) % 5];
                box(ctx, bx, sy + 0.14f, z + 0.12f, 0.09f, 0.24f, 0.14f,
                    c[0], c[1], c[2], 24);
            }
        }
    }
}

void drawInteriors(const RenderContext& ctx) {
    if (ctx.shadowPass) return;
    const auto& tex = getTextures();
    const float glow = ctx.warmLightStrength();
    const float emitScale = 0.34f + 0.66f * glow;

    // Level 1 veined marble floor
    texturedBox(ctx, tex.marble, 0.45f, 0.0f, 0.66f, 0.0f, 18.6f, 0.06f, 9.6f,
                0.91f, 0.88f, 0.83f, 90);

    // Level 2 floor slab with open central double-height atrium (x: -2.4 .. +2.7, z: -1.2 .. +4.6)
    texturedBox(ctx, tex.wood, 0.6f, -5.85f, 4.35f, -0.1f, 6.8f, 0.18f, 9.3f,
                0.62f, 0.42f, 0.24f, 45);
    texturedBox(ctx, tex.wood, 0.6f, 6.0f, 4.35f, -0.1f, 6.7f, 0.18f, 9.3f,
                0.62f, 0.42f, 0.24f, 45);
    texturedBox(ctx, tex.wood, 0.6f, 0.15f, 4.35f, -3.1f, 5.6f, 0.18f, 3.4f,
                0.62f, 0.42f, 0.24f, 45);

    // Level 3 floor slab (x: -7.6 .. +7.6, z: -4.0 .. +4.0, y = 7.45) with skylight atrium opening
    texturedBox(ctx, tex.marble, 0.5f, -4.9f, 7.45f, 0.0f, 5.2f, 0.18f, 8.2f,
                0.90f, 0.87f, 0.82f, 78);
    texturedBox(ctx, tex.marble, 0.5f, 5.0f, 7.45f, 0.0f, 5.2f, 0.18f, 8.2f,
                0.90f, 0.87f, 0.82f, 78);
    texturedBox(ctx, tex.marble, 0.5f, 0.1f, 7.45f, -2.5f, 5.0f, 0.18f, 3.2f,
                0.90f, 0.87f, 0.82f, 78);

    // Added west residential pavilion: independent floor plates, not a scaled copy.
    texturedBox(ctx, tex.marble, 0.48f, -14.55f, 0.72f, -0.55f, 9.15f, 0.14f, 10.0f,
                0.91f, 0.88f, 0.83f, 82);
    texturedBox(ctx, tex.wood, 0.58f, -14.55f, 4.55f, -0.55f, 9.05f, 0.18f, 10.0f,
                0.62f, 0.42f, 0.24f, 46);

    // Conservatory lounge in the new ground-floor wing.
    box(ctx, -14.55f, 0.82f, -0.55f, 6.2f, 0.035f, 5.4f, 0.76f, 0.69f, 0.58f, 12);
    box(ctx, -14.55f, 1.06f, -1.65f, 4.7f, 0.42f, 1.12f, 0.91f, 0.88f, 0.83f, 18);
    box(ctx, -14.55f, 1.37f, -2.08f, 4.7f, 0.48f, 0.20f, 0.86f, 0.82f, 0.76f, 18);
    box(ctx, -17.2f, 1.06f, -0.20f, 0.92f, 0.42f, 2.35f, 0.89f, 0.85f, 0.79f, 18);
    box(ctx, -11.9f, 1.06f, -0.20f, 0.92f, 0.42f, 2.35f, 0.89f, 0.85f, 0.79f, 18);
    texturedBox(ctx, tex.marble, 0.85f, -14.55f, 1.10f, 0.15f, 2.25f, 0.10f, 1.42f,
                0.93f, 0.91f, 0.87f, 82);
    box(ctx, -14.55f, 0.92f, 0.15f, 1.55f, 0.25f, 0.82f, 0.85f, 0.68f, 0.30f, 90);
    drawIndoorPlant(ctx, -18.25f, 0.75f, 3.25f, 1.0f);
    drawIndoorPlant(ctx, -10.85f, 0.75f, -4.15f, 1.0f);

    // Upper west wing: private guest suite with a king bed and a wardrobe wall.
    box(ctx, -14.55f, 4.90f, -0.65f, 3.25f, 0.46f, 3.55f, 0.94f, 0.92f, 0.88f, 18);
    box(ctx, -14.55f, 5.16f, -0.05f, 3.30f, 0.10f, 2.20f, 0.82f, 0.72f, 0.56f, 20);
    box(ctx, -14.55f, 5.30f, -2.35f, 3.25f, 0.34f, 0.12f, 0.78f, 0.68f, 0.56f, 28);
    for (float px : {-16.25f, -12.85f}) {
        box(ctx, px, 5.95f, -2.05f, 0.10f, 1.55f, 0.10f, 0.34f, 0.20f, 0.10f, 60);
        glowSphere(ctx, px, 5.48f, -2.05f, 0.09f, 1.0f, 0.76f, 0.42f, 2.2f, 0.24f * emitScale);
    }
    box(ctx, -18.55f, 5.72f, -0.55f, 0.42f, 2.25f, 5.2f, 0.36f, 0.22f, 0.13f, 52);
    for (int s = 0; s < 4; ++s) {
        box(ctx, -18.30f, 4.92f + s * 0.50f, -0.55f, 0.05f, 0.04f, 4.8f,
            0.94f, 0.72f, 0.40f, 72, 0.28f * emitScale, 0.16f * emitScale, 0.06f * emitScale);
    }

    // --- WEST PAVILION INTERIOR: layered conservatory lounge and custom lighting ---
    texturedBox(ctx, tex.wood, 0.8f, -14.55f, 0.805f, -0.55f,
                7.55f, 0.035f, 7.85f, 0.57f, 0.37f, 0.22f, 38);
    for (float px : {-17.15f, -11.95f}) {
        box(ctx, px, 1.02f, 1.20f, 1.35f, 0.28f, 1.08f, 0.16f, 0.42f, 0.40f, 22);
        box(ctx, px, 1.34f, 1.55f, 1.30f, 0.62f, 0.18f, 0.14f, 0.36f, 0.34f, 22);
        box(ctx, px - 0.62f, 1.08f, 1.20f, 0.14f, 0.28f, 1.05f, 0.43f, 0.27f, 0.15f, 52);
        box(ctx, px + 0.62f, 1.08f, 1.20f, 0.14f, 0.28f, 1.05f, 0.43f, 0.27f, 0.15f, 52);
    }
    taperedCylinder(ctx, -14.55f, 0.88f, 1.05f, 0.18f, 0.24f, 0.68f,
                    0.42f, 0.28f, 0.16f, 16, 58);
    texturedBox(ctx, tex.marble, 0.9f, -14.55f, 1.60f, 1.05f,
                1.62f, 0.10f, 0.92f, 0.95f, 0.93f, 0.88f, 92);

    // A layered ring chandelier gives the double-height lounge a warm focal point.
    cylinder(ctx, -14.55f, 2.80f, -0.55f, 0.035f, 1.22f, 0.76f, 0.58f, 0.30f, 12, 95);
    torusRing(ctx, -14.55f, 2.63f, -0.55f, 0.035f, 0.66f, 0.86f, 0.68f, 0.34f, 12, 34, 100);
    torusRing(ctx, -14.55f, 2.35f, -0.55f, 0.03f, 0.40f, 0.90f, 0.78f, 0.50f, 12, 30, 100);
    for (int i = 0; i < 8; ++i) {
        float a = 2.0f * PI * i / 8.0f;
        glowSphere(ctx, -14.55f + std::cos(a) * 0.62f, 2.58f,
                   -0.55f + std::sin(a) * 0.62f, 0.075f,
                   1.0f, 0.78f, 0.46f, 2.6f, 0.28f * emitScale);
    }

    // Fluted timber screen and an illuminated stone art niche at the private corridor.
    texturedBox(ctx, tex.wood, 0.75f, -10.12f, 2.22f, -0.55f,
                0.16f, 2.82f, 5.55f, 0.38f, 0.22f, 0.12f, 52);
    for (int i = 0; i < 16; ++i) {
        float pz = -3.15f + i * 0.35f;
        box(ctx, -10.015f, 2.22f, pz, 0.04f, 2.72f, 0.055f, 0.62f, 0.42f, 0.24f, 65);
    }
    texturedBox(ctx, tex.marble, 0.85f, -10.0f, 2.40f, -0.55f,
                0.10f, 1.70f, 2.05f, 0.74f, 0.72f, 0.65f, 72);
    box(ctx, -9.88f, 1.18f, -0.55f, 0.42f, 0.12f, 2.65f, 0.42f, 0.27f, 0.15f, 65);
    glowSphere(ctx, -9.78f, 2.08f, -0.55f, 0.18f, 0.92f, 0.68f, 0.34f, 2.5f, 0.24f * emitScale);

    // --- GUEST SUITE: statement headboard, bedside lamps and a marble spa bath ---
    texturedBox(ctx, tex.wood, 0.72f, -14.55f, 5.90f, -3.36f,
                5.90f, 1.88f, 0.16f, 0.42f, 0.26f, 0.14f, 46);
    for (int i = 0; i < 17; ++i) {
        float px = -17.35f + i * 0.35f;
        box(ctx, px, 5.90f, -3.255f, 0.035f, 1.76f, 0.025f, 0.60f, 0.39f, 0.22f, 58);
    }
    for (float px : {-16.65f, -12.45f}) {
        texturedBox(ctx, tex.wood, 0.8f, px, 5.10f, -0.45f,
                    0.72f, 0.70f, 0.72f, 0.40f, 0.24f, 0.13f, 45);
        texturedBox(ctx, tex.marble, 0.9f, px, 5.48f, -0.45f,
                    0.82f, 0.08f, 0.82f, 0.94f, 0.91f, 0.84f, 82);
        cylinder(ctx, px, 5.54f, -0.45f, 0.035f, 0.30f, 0.82f, 0.66f, 0.35f, 10, 85);
        glowSphere(ctx, px, 5.90f, -0.45f, 0.10f, 1.0f, 0.76f, 0.42f, 2.6f, 0.28f * emitScale);
    }

    // Curved freestanding soaking tub, brass mixer and floating marble vanity.
    taperedCylinder(ctx, -11.75f, 4.50f, 2.35f, 0.80f, 0.88f, 0.58f,
                    0.82f, 0.81f, 0.76f, 32, 72);
    sphere(ctx, -11.75f, 5.04f, 2.35f, 0.73f, 0.045f, 0.78f,
           0.34f, 0.65f, 0.70f, 100);
    cylinder(ctx, -12.95f, 4.55f, 2.20f, 0.035f, 0.90f, 0.78f, 0.60f, 0.28f, 12, 100);
    texturedBox(ctx, tex.wood, 0.8f, -18.30f, 5.05f, 2.40f,
                1.20f, 0.82f, 3.55f, 0.42f, 0.25f, 0.14f, 48);
    texturedBox(ctx, tex.marble, 0.9f, -18.30f, 5.50f, 2.40f,
                1.35f, 0.10f, 3.65f, 0.93f, 0.91f, 0.86f, 84);
    for (float pz : {1.35f, 3.35f}) {
        sphere(ctx, -18.30f, 5.58f, pz, 0.38f, 0.06f, 0.44f, 0.92f, 0.94f, 0.92f, 100);
        glowSphere(ctx, -18.0f, 5.95f, pz, 0.07f, 1.0f, 0.78f, 0.46f, 2.3f, 0.24f * emitScale);
    }

    // A quiet reading chaise beside the full-height glazing.
    box(ctx, -12.05f, 4.90f, 3.55f, 1.75f, 0.28f, 0.82f, 0.18f, 0.36f, 0.38f, 18);
    box(ctx, -12.05f, 5.15f, 3.78f, 1.75f, 0.42f, 0.18f, 0.14f, 0.30f, 0.32f, 18);
    cylinder(ctx, -10.95f, 4.82f, 3.15f, 0.035f, 0.58f, 0.80f, 0.62f, 0.34f, 12, 90);
    sphere(ctx, -10.95f, 5.42f, 3.15f, 0.48f, 0.06f, 0.48f, 0.93f, 0.90f, 0.82f, 85);

    // Warm glowing ceiling coves across all 3 levels
    for (float cy : {4.16f, 7.25f}) {
        box(ctx, -5.8f, cy, 0.0f, 5.0f, 0.05f, 6.0f,
            0.96f, 0.78f, 0.50f, 40, 0.82f * emitScale, 0.52f * emitScale, 0.20f * emitScale);
        box(ctx, 5.9f, cy, 0.0f, 5.0f, 0.05f, 6.0f,
            0.96f, 0.78f, 0.50f, 40, 0.82f * emitScale, 0.52f * emitScale, 0.20f * emitScale);
    }
    // Level 3 Penthouse warm timber ceiling cove
    box(ctx, 0.0f, 10.35f, 0.0f, 13.6f, 0.05f, 6.6f,
        0.98f, 0.80f, 0.48f, 45, 0.88f * emitScale, 0.56f * emitScale, 0.22f * emitScale);

    // --- GRAND FOYER: Imperial Split Staircase, Railings, Centerpiece & 5-Tier Chandelier ---
    for (int s = 0; s < 8; ++s) {
        float t = static_cast<float>(s) / 7.0f;
        float sy = 0.78f + t * 1.65f;
        float sz = 0.6f - t * 2.1f;
        texturedBox(ctx, tex.marble, 0.8f, 0.35f, sy, sz,
                    1.90f, 0.14f, 0.44f, 0.93f, 0.90f, 0.85f, 75);
        // Champagne-gold balusters along lower flight
        cylinder(ctx, -0.56f, sy + 0.07f, sz, 0.022f, 0.84f, 0.88f, 0.70f, 0.28f, 8, 105);
        cylinder(ctx, 1.26f, sy + 0.07f, sz, 0.022f, 0.84f, 0.88f, 0.70f, 0.28f, 8, 105);
    }
    // Sloped gold handrails for lower flight
    line3(ctx, {-0.56f, 1.68f, 0.60f}, {-0.56f, 3.34f, -1.50f}, 3.0f, 0.90f, 0.72f, 0.30f);
    line3(ctx, {1.26f, 1.68f, 0.60f}, {1.26f, 3.34f, -1.50f}, 3.0f, 0.90f, 0.72f, 0.30f);

    texturedBox(ctx, tex.marble, 0.8f, 0.35f, 2.48f, -1.75f, 3.6f, 0.16f, 1.4f, 0.93f, 0.90f, 0.85f, 75);
    for (int side : {-1, 1}) {
        for (int s = 0; s < 7; ++s) {
            float t = static_cast<float>(s) / 6.0f;
            float sx = 0.35f + side * (1.25f + t * 1.45f);
            float sy = 2.66f + t * 1.62f;
            texturedBox(ctx, tex.marble, 0.8f, sx, sy, -1.75f, 0.38f, 0.14f, 1.20f,
                        0.93f, 0.90f, 0.85f, 75);
            cylinder(ctx, sx, sy + 0.07f, -1.18f, 0.02f, 0.80f, 0.88f, 0.70f, 0.28f, 8, 105);
        }
    }
    // Level 2 & Level 3 Atrium Mezzanine Gold Balustrades + Level 3 Sky-Bridge
    box(ctx, 0.15f, 5.18f, -1.42f, 5.5f, 0.06f, 0.07f, 0.88f, 0.70f, 0.28f, 105);
    for (int i = 0; i <= 10; ++i) {
        box(ctx, -2.5f + i * 0.53f, 4.80f, -1.42f, 0.04f, 0.74f, 0.04f, 0.86f, 0.68f, 0.28f, 100);
    }
    texturedBox(ctx, tex.marble, 0.6f, 0.10f, 7.45f, -0.85f, 4.8f, 0.16f, 1.35f, 0.92f, 0.89f, 0.84f, 82);
    box(ctx, 0.10f, 8.24f, -0.22f, 4.7f, 0.055f, 0.065f, 0.88f, 0.70f, 0.28f, 105);

    // Round Marble Foyer Centerpiece Table + Floral Urn under Chandelier
    taperedCylinder(ctx, 0.35f, 0.69f, 2.65f, 0.34f, 0.22f, 0.76f, 0.90f, 0.87f, 0.82f, 18, 75);
    cylinder(ctx, 0.35f, 1.44f, 2.65f, 0.78f, 0.08f, 0.94f, 0.91f, 0.86f, 22, 85);
    taperedCylinder(ctx, 0.35f, 1.52f, 2.65f, 0.12f, 0.22f, 0.34f, 0.88f, 0.70f, 0.28f, 14, 105);
    sphere(ctx, 0.35f, 1.98f, 2.65f, 0.32f, 0.26f, 0.32f, 0.96f, 0.84f, 0.86f, 24);
    drawIndoorPlant(ctx, -1.95f, 0.69f, 3.55f, 1.05f);
    drawIndoorPlant(ctx, 2.65f, 0.69f, 3.55f, 1.05f);

    // Monumental 5-Tier Cascading Crystal & Gold Chandelier (y = 4.3 .. 10.2)
    cylinder(ctx, 0.35f, 4.25f, 1.6f, 0.035f, 6.05f, 0.86f, 0.70f, 0.28f, 12, 105);
    const float tiers[5][2] = {{8.35f, 1.18f}, {7.45f, 0.98f}, {6.45f, 0.78f}, {5.45f, 0.56f}, {4.55f, 0.34f}};
    for (int tIdx = 0; tIdx < 5; ++tIdx) {
        float ty = tiers[tIdx][0];
        float tr = tiers[tIdx][1];
        torusRing(ctx, 0.35f, ty, 1.6f, 0.035f, tr, 0.88f, 0.74f, 0.32f, 10, 26, 105);
        int bulbs = 12 - tIdx * 2;
        for (int i = 0; i < bulbs; ++i) {
            float a = 2.0f * PI * static_cast<float>(i) / bulbs + tIdx * 0.3f;
            float bx = 0.35f + std::cos(a) * tr;
            float bz = 1.6f + std::sin(a) * tr;
            glowSphere(ctx, bx, ty + 0.06f, bz, 0.065f, 1.0f, 0.88f, 0.56f, 2.7f, 0.30f * (0.4f + 0.6f * glow));
            // Crystal drop prism below each bulb
            cylinder(ctx, bx, ty - 0.18f, bz, 0.014f, 0.16f, 0.92f, 0.96f, 1.0f, 6, 120);
        }
    }

    // --- LEVEL 1 LEFT GRAND LIVING SALON: Fireplace Media Wall, U-Sofa, Armchairs & Piano ---
    // Marble fireplace chimney breast + glowing hearth + framed art/TV on left wall
    texturedBox(ctx, tex.marble, 0.6f, -8.85f, 2.40f, -0.6f, 0.58f, 3.45f, 2.4f, 0.92f, 0.89f, 0.84f, 80);
    box(ctx, -8.52f, 1.15f, -0.6f, 0.14f, 0.62f, 1.35f,
        0.95f, 0.42f, 0.10f, 40, 0.95f * emitScale, 0.40f * emitScale, 0.08f);  // Glowing fireplace hearth
    box(ctx, -8.52f, 2.55f, -0.6f, 0.08f, 1.15f, 1.85f, 0.08f, 0.10f, 0.14f, 95);  // Sleek cinema TV
    drawBookshelf(ctx, -8.95f, 0.70f, -2.9f, 0.38f, 2.9f, 1.6f, true, emitScale);
    drawBookshelf(ctx, -8.95f, 0.70f, 1.7f, 0.38f, 2.9f, 1.6f, true, emitScale);

    // U-shaped Cream Velvet Sofa + Emerald Accent Armchairs + Brass/Marble Coffee Table
    box(ctx, -5.6f, 0.70f, -0.3f, 5.2f, 0.03f, 5.4f, 0.74f, 0.68f, 0.58f, 10);  // Luxury woven rug
    box(ctx, -5.8f, 0.92f, -2.3f, 3.6f, 0.42f, 1.05f, 0.90f, 0.87f, 0.81f, 16);
    box(ctx, -5.8f, 1.30f, -2.72f, 3.6f, 0.56f, 0.26f, 0.88f, 0.84f, 0.77f, 16);
    box(ctx, -7.2f, 0.92f, -0.6f, 1.05f, 0.42f, 2.65f, 0.90f, 0.87f, 0.81f, 16);
    box(ctx, -4.4f, 0.92f, -0.6f, 1.05f, 0.42f, 2.65f, 0.90f, 0.87f, 0.81f, 16);
    // Colorful designer throw pillows
    box(ctx, -6.7f, 1.24f, -2.4f, 0.42f, 0.34f, 0.18f, 0.14f, 0.48f, 0.54f, 14);
    box(ctx, -5.7f, 1.24f, -2.4f, 0.42f, 0.34f, 0.18f, 0.86f, 0.60f, 0.22f, 14);
    box(ctx, -4.7f, 1.24f, -2.4f, 0.42f, 0.34f, 0.18f, 0.72f, 0.22f, 0.30f, 14);
    // Two emerald-velvet accent armchairs facing coffee table
    for (float ax : {-6.5f, -4.8f}) {
        box(ctx, ax, 0.92f, 1.35f, 0.95f, 0.42f, 0.92f, 0.12f, 0.44f, 0.36f, 22);
        box(ctx, ax, 1.26f, 1.72f, 0.95f, 0.48f, 0.20f, 0.10f, 0.38f, 0.30f, 22);
    }
    // Marble & brass coffee table with floral bowl
    texturedBox(ctx, tex.marble, 1.0f, -5.8f, 1.04f, -0.5f, 1.95f, 0.09f, 1.15f, 0.94f, 0.92f, 0.88f, 85);
    box(ctx, -5.8f, 0.84f, -0.5f, 1.45f, 0.30f, 0.75f, 0.86f, 0.68f, 0.28f, 95);
    sphere(ctx, -5.8f, 1.22f, -0.5f, 0.20f, 0.16f, 0.20f, 0.94f, 0.36f, 0.48f, 24);

    // Glossy Black Baby Grand Piano with open lid, music stand, brass strings & leather bench
    box(ctx, -4.3f, 1.36f, 3.05f, 1.55f, 0.22f, 1.95f, 0.04f, 0.045f, 0.055f, 115);
    glPushMatrix();
    glTranslatef(-4.95f, 1.48f, 3.05f);
    glRotatef(28.0f, 0.0f, 0.0f, 1.0f);
    box(ctx, 0.68f, 0.04f, 0.0f, 1.36f, 0.05f, 1.78f, 0.04f, 0.045f, 0.055f, 115);  // Open piano lid
    glPopMatrix();
    box(ctx, -4.3f, 1.48f, 2.95f, 1.15f, 0.04f, 1.40f, 0.86f, 0.68f, 0.26f, 100);  // Brass soundboard
    box(ctx, -4.3f, 1.24f, 3.82f, 1.36f, 0.06f, 0.34f, 0.96f, 0.95f, 0.90f, 60);   // Piano keys
    box(ctx, -4.3f, 1.58f, 3.62f, 0.54f, 0.30f, 0.04f, 0.96f, 0.95f, 0.90f, 30);   // Sheet music stand
    box(ctx, -4.3f, 1.08f, 4.38f, 0.95f, 0.10f, 0.42f, 0.24f, 0.14f, 0.08f, 45);   // Piano bench
    for (float lx : {-4.90f, -3.70f}) {
        cylinder(ctx, lx, 0.68f, 2.30f, 0.04f, 0.60f, 0.06f, 0.06f, 0.07f, 8, 90);
        cylinder(ctx, lx, 0.68f, 3.70f, 0.04f, 0.60f, 0.06f, 0.06f, 0.07f, 8, 90);
    }
    // Gold & Crystal Bar Cart beside the Piano + End Tables with Table Lamps beside Sofa
    box(ctx, -2.75f, 1.05f, 3.65f, 0.85f, 0.04f, 0.52f, 0.88f, 0.70f, 0.28f, 105);
    box(ctx, -2.75f, 1.42f, 3.65f, 0.85f, 0.04f, 0.52f, 0.88f, 0.70f, 0.28f, 105);
    cylinder(ctx, -2.90f, 1.46f, 3.65f, 0.06f, 0.24f, 0.24f, 0.52f, 0.62f, 10, 115);
    cylinder(ctx, -2.60f, 1.46f, 3.65f, 0.055f, 0.28f, 0.76f, 0.24f, 0.12f, 10, 115);
    for (float ex : {-8.05f, -3.55f}) {
        texturedBox(ctx, tex.marble, 0.9f, ex, 0.96f, -2.25f, 0.62f, 0.56f, 0.62f, 0.92f, 0.89f, 0.84f, 82);
        cylinder(ctx, ex, 1.26f, -2.25f, 0.05f, 0.34f, 0.88f, 0.70f, 0.28f, 10, 98);
        glowSphere(ctx, ex, 1.66f, -2.25f, 0.14f, 1.0f, 0.82f, 0.48f, 2.3f, 0.28f * emitScale);
    }
    // Framed Golden Abstract Art on Living Salon Rear Wall
    box(ctx, -5.8f, 2.55f, -4.60f, 2.65f, 1.45f, 0.08f, 0.88f, 0.70f, 0.28f, 100);
    box(ctx, -5.8f, 2.55f, -4.54f, 2.42f, 1.24f, 0.03f, 0.84f, 0.48f, 0.26f, 32);
    cylinder(ctx, -7.8f, 0.70f, 2.6f, 0.04f, 2.05f, 0.86f, 0.68f, 0.28f, 10, 95);
    glowSphere(ctx, -7.6f, 2.78f, 2.4f, 0.22f, 1.0f, 0.84f, 0.52f, 2.4f, 0.28f * (0.4f + 0.6f * glow));
    drawIndoorPlant(ctx, -8.4f, 0.70f, 3.9f, 1.15f);

    // --- LEVEL 1 RIGHT FORMAL BANQUET DINING + SHOW KITCHEN ISLAND + WINE WALL ---
    // Formal dining table with 8 chairs, tableware & candelabra (z = +1.8)
    texturedBox(ctx, tex.wood, 0.9f, 5.8f, 1.44f, 1.9f, 3.8f, 0.10f, 1.45f, 0.42f, 0.24f, 0.12f, 60);
    for (int i = 0; i < 4; ++i) {
        float cx = 4.35f + i * 0.95f;
        box(ctx, cx, 1.12f, 0.88f, 0.48f, 0.12f, 0.48f, 0.82f, 0.78f, 0.70f, 18);
        box(ctx, cx, 1.44f, 0.66f, 0.48f, 0.58f, 0.08f, 0.82f, 0.78f, 0.70f, 18);
        box(ctx, cx, 1.12f, 2.92f, 0.48f, 0.12f, 0.48f, 0.82f, 0.78f, 0.70f, 18);
        box(ctx, cx, 1.44f, 3.14f, 0.48f, 0.58f, 0.08f, 0.82f, 0.78f, 0.70f, 18);
        // White porcelain plates & gold table accents
        cylinder(ctx, cx, 1.49f, 1.45f, 0.16f, 0.03f, 0.98f, 0.97f, 0.95f, 14, 80);
        cylinder(ctx, cx, 1.49f, 2.35f, 0.16f, 0.03f, 0.98f, 0.97f, 0.95f, 14, 80);
    }
    // Golden candelabra centerpiece on dining table
    cylinder(ctx, 5.8f, 1.50f, 1.9f, 0.08f, 0.42f, 0.90f, 0.72f, 0.28f, 12, 105);
    glowSphere(ctx, 5.55f, 1.98f, 1.9f, 0.055f, 1.0f, 0.78f, 0.36f, 2.0f, 0.24f * emitScale);
    glowSphere(ctx, 5.80f, 2.05f, 1.9f, 0.06f, 1.0f, 0.80f, 0.40f, 2.0f, 0.26f * emitScale);
    glowSphere(ctx, 6.05f, 1.98f, 1.9f, 0.055f, 1.0f, 0.78f, 0.36f, 2.0f, 0.24f * emitScale);
    box(ctx, 5.8f, 3.10f, 1.9f, 2.9f, 0.08f, 0.16f,
        0.95f, 0.78f, 0.44f, 95, 0.85f * emitScale, 0.60f * emitScale, 0.25f * emitScale);

    // Marble Waterfall Kitchen Island + Bar Stools + Hanging Pot Rack + Illuminated Wine Wall
    texturedBox(ctx, tex.marble, 0.7f, 5.8f, 1.18f, -1.65f, 4.2f, 0.98f, 1.15f, 0.94f, 0.92f, 0.88f, 88);
    // Hanging brass pot & glass rack over kitchen island
    box(ctx, 5.8f, 3.18f, -1.65f, 2.4f, 0.05f, 0.75f, 0.88f, 0.70f, 0.28f, 105);
    for (float px : {5.0f, 5.8f, 6.6f}) {
        cylinder(ctx, px, 2.92f, -1.65f, 0.14f, 0.16f, 0.78f, 0.44f, 0.20f, 12, 100);
    }
    for (int i = 0; i < 4; ++i) {
        float sx = 4.35f + i * 0.96f;
        cylinder(ctx, sx, 0.68f, -0.78f, 0.05f, 0.68f, 0.86f, 0.68f, 0.28f, 10, 95);
        cylinder(ctx, sx, 1.36f, -0.78f, 0.24f, 0.10f, 0.24f, 0.18f, 0.14f, 14, 30);
    }
    texturedBox(ctx, tex.wood, 0.7f, 5.8f, 2.25f, -4.15f, 5.4f, 3.10f, 0.70f, 0.36f, 0.22f, 0.12f, 45);
    // Backlit Wine Display Cellar with bottle rows on Right Wall (x = 8.9)
    drawBookshelf(ctx, 8.95f, 0.70f, 0.6f, 0.38f, 3.0f, 3.4f, true, emitScale);
    for (int wy = 0; wy < 3; ++wy) {
        for (int wz = 0; wz < 6; ++wz) {
            cylinder(ctx, 8.75f, 1.15f + wy * 0.72f, -0.55f + wz * 0.46f, 0.045f, 0.26f,
                     (wz % 2) ? 0.10f : 0.42f, (wz % 2) ? 0.34f : 0.08f, 0.12f, 8, 105);
        }
    }
    drawIndoorPlant(ctx, 8.4f, 0.70f, 3.9f, 1.10f);

    // --- LEVEL 2 LEFT MASTER SUITE: Canopy Bed, Wardrobe, Vanity & Balcony Daybed ---
    texturedBox(ctx, tex.wood, 0.8f, -6.0f, 5.75f, -3.55f, 3.8f, 2.20f, 0.18f, 0.48f, 0.30f, 0.16f, 45);
    box(ctx, -6.0f, 4.78f, -2.0f, 2.6f, 0.56f, 2.7f, 0.94f, 0.92f, 0.88f, 16);  // King mattress
    box(ctx, -6.0f, 5.08f, -1.45f, 2.66f, 0.10f, 1.45f, 0.82f, 0.74f, 0.58f, 16); // Champagne duvet
    // Four-poster canopy frame
    for (float px : {-7.3f, -4.7f}) {
        for (float pz : {-3.35f, -0.65f}) {
            box(ctx, px, 5.75f, pz, 0.09f, 2.55f, 0.09f, 0.34f, 0.20f, 0.10f, 55);
        }
    }
    box(ctx, -6.0f, 6.98f, -2.0f, 2.7f, 0.08f, 2.8f, 0.34f, 0.20f, 0.10f, 55);
    box(ctx, -6.0f, 4.72f, -0.25f, 2.1f, 0.42f, 0.55f, 0.86f, 0.82f, 0.74f, 18);  // Bed-end bench
    glowSphere(ctx, -7.65f, 5.22f, -3.0f, 0.15f, 1.0f, 0.78f, 0.42f, 2.2f, 0.28f * (0.4f + 0.6f * glow));
    glowSphere(ctx, -4.35f, 5.22f, -3.0f, 0.15f, 1.0f, 0.78f, 0.42f, 2.2f, 0.28f * (0.4f + 0.6f * glow));
    // Wardrobe, vanity desk with backlit round brass mirror, chaise & balcony daybed
    drawBookshelf(ctx, -8.85f, 4.45f, 1.6f, 0.42f, 2.5f, 3.0f, true, emitScale);
    texturedBox(ctx, tex.wood, 0.8f, -6.4f, 4.86f, 3.45f, 1.65f, 0.68f, 0.55f, 0.46f, 0.28f, 0.15f, 48);
    torusRing(ctx, -6.4f, 5.75f, 3.68f, 0.03f, 0.46f, 0.88f, 0.70f, 0.28f, 10, 24, 105);
    box(ctx, -4.8f, 4.82f, 2.6f, 1.45f, 0.46f, 0.95f, 0.20f, 0.42f, 0.48f, 20);  // Chaise lounge
    box(ctx, -6.0f, 4.55f, 5.85f, 2.2f, 0.32f, 1.05f, 0.94f, 0.92f, 0.87f, 16); // Balcony daybed
    drawIndoorPlant(ctx, -8.3f, 4.45f, 3.8f, 0.95f);

    // --- LEVEL 2 RIGHT EXECUTIVE STUDY, LIBRARY & BILLIARD LOUNGE ---
    drawBookshelf(ctx, 8.85f, 4.45f, 0.2f, 0.42f, 2.6f, 5.8f, true, emitScale);
    // Billiard table with green felt & racked balls (z = +1.5)
    texturedBox(ctx, tex.wood, 0.8f, 5.8f, 5.10f, 1.6f, 2.8f, 0.22f, 1.55f, 0.36f, 0.20f, 0.10f, 58);
    box(ctx, 5.8f, 5.23f, 1.6f, 2.50f, 0.04f, 1.28f, 0.08f, 0.46f, 0.24f, 18);
    for (float lx : {4.65f, 6.95f}) {
        cylinder(ctx, lx, 4.44f, 1.0f, 0.08f, 0.62f, 0.32f, 0.18f, 0.09f, 10, 45);
        cylinder(ctx, lx, 4.44f, 2.2f, 0.08f, 0.62f, 0.32f, 0.18f, 0.09f, 10, 45);
    }
    box(ctx, 5.8f, 6.50f, 1.6f, 2.2f, 0.08f, 0.28f,
        0.95f, 0.78f, 0.44f, 95, 0.82f * emitScale, 0.58f * emitScale, 0.22f * emitScale);
    // Executive walnut desk + cognac chesterfield sofa (z = -2.4)
    texturedBox(ctx, tex.wood, 0.8f, 6.4f, 5.20f, -2.5f, 2.2f, 0.10f, 1.05f, 0.44f, 0.25f, 0.12f, 55);
    box(ctx, 6.4f, 4.82f, -2.5f, 1.9f, 0.68f, 0.85f, 0.26f, 0.16f, 0.10f, 35);
    box(ctx, 6.4f, 5.55f, -2.65f, 0.85f, 0.50f, 0.06f, 0.14f, 0.20f, 0.28f, 90);  // Monitor
    box(ctx, 4.2f, 4.88f, -2.4f, 1.85f, 0.48f, 0.95f, 0.56f, 0.28f, 0.14f, 24);  // Cognac leather sofa
    box(ctx, 6.05f, 4.55f, 5.85f, 2.2f, 0.32f, 1.05f, 0.94f, 0.92f, 0.87f, 16); // Balcony daybed

    // --- LEVEL 3 PENTHOUSE SKY LOUNGE, HOME CINEMA & ONYX COCKTAIL BAR ---
    // Left Penthouse Cinema & Velvet Sky Lounge + Brass Ring Chandelier
    box(ctx, -4.6f, 7.56f, 0.4f, 4.4f, 0.03f, 4.4f, 0.72f, 0.68f, 0.62f, 10);
    box(ctx, -4.6f, 7.82f, 1.2f, 3.2f, 0.44f, 1.08f, 0.22f, 0.34f, 0.46f, 20);  // Navy velvet sofa
    box(ctx, -5.8f, 7.82f, 0.0f, 1.05f, 0.44f, 2.20f, 0.22f, 0.34f, 0.46f, 20);
    texturedBox(ctx, tex.marble, 0.9f, -4.4f, 7.94f, -0.1f, 1.55f, 0.08f, 0.95f, 0.93f, 0.91f, 0.88f, 85);
    torusRing(ctx, -4.6f, 9.85f, 0.4f, 0.035f, 0.78f, 0.88f, 0.70f, 0.28f, 10, 26, 105);
    for (int i = 0; i < 6; ++i) {
        float a = 2.0f * PI * static_cast<float>(i) / 6.0f;
        glowSphere(ctx, -4.6f + std::cos(a) * 0.78f, 9.78f, 0.4f + std::sin(a) * 0.78f,
                   0.065f, 1.0f, 0.84f, 0.50f, 2.2f, 0.28f * emitScale);
    }
    box(ctx, -4.5f, 8.85f, -3.45f, 3.6f, 1.85f, 0.10f, 0.07f, 0.09f, 0.13f, 95);  // Panoramic cinema wall screen
    drawIndoorPlant(ctx, -6.7f, 7.55f, 2.9f, 1.00f);

    // --- LEVEL 4 IMPERIAL BELVEDERE SKY-OBSERVATORY LOUNGE (y: 11.16 .. 13.15) ---
    cylinder(ctx, 0.0f, 11.18f, 0.0f, 2.35f, 0.03f, 0.74f, 0.66f, 0.54f, 24, 12);
    cylinder(ctx, 0.0f, 11.20f, 0.0f, 0.10f, 0.56f, 0.88f, 0.70f, 0.28f, 12, 100);
    cylinder(ctx, 0.0f, 11.76f, 0.0f, 0.72f, 0.07f, 0.94f, 0.91f, 0.86f, 20, 88);
    for (int i = 0; i < 4; ++i) {
        float a = PI * 0.25f + PI * 0.5f * static_cast<float>(i);
        float lx = std::cos(a) * 1.45f;
        float lz = std::sin(a) * 1.45f;
        box(ctx, lx, 11.42f, lz, 0.78f, 0.36f, 0.78f, 0.94f, 0.92f, 0.87f, 20);
    }
    // Brass Astronomical Telescope on Tripod looking out toward the horizon
    for (int i = 0; i < 3; ++i) {
        float a = 2.0f * PI * static_cast<float>(i) / 3.0f;
        line3(ctx, {2.35f, 12.18f, 1.15f},
              {2.35f + std::cos(a) * 0.36f, 11.18f, 1.15f + std::sin(a) * 0.36f},
              2.2f, 0.36f, 0.24f, 0.14f);
    }
    glPushMatrix();
    glTranslatef(2.35f, 12.22f, 1.15f);
    glRotatef(26.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(-22.0f, 1.0f, 0.0f, 0.0f);
    taperedCylinder(ctx, 0.0f, 0.0f, 0.0f, 0.09f, 0.05f, 0.95f, 0.90f, 0.74f, 0.30f, 12, 110);
    glPopMatrix();

    // Right Penthouse Illuminated Amber Onyx Cocktail Bar & Bistro Tables
    box(ctx, 4.8f, 8.08f, -0.8f, 3.0f, 1.02f, 0.88f,
        0.96f, 0.72f, 0.30f, 85, 0.72f * emitScale, 0.46f * emitScale, 0.14f * emitScale);
    texturedBox(ctx, tex.marble, 0.8f, 4.8f, 8.62f, -0.8f, 3.15f, 0.09f, 1.02f, 0.95f, 0.93f, 0.89f, 95);
    for (int i = 0; i < 4; ++i) {
        float bx = 3.65f + i * 0.76f;
        cylinder(ctx, bx, 7.55f, -0.05f, 0.045f, 0.74f, 0.88f, 0.70f, 0.28f, 10, 95);
        cylinder(ctx, bx, 8.28f, -0.05f, 0.22f, 0.09f, 0.88f, 0.84f, 0.76f, 14, 24);
    }
    drawBookshelf(ctx, 4.8f, 7.55f, -3.45f, 3.4f, 2.4f, 0.40f, false, emitScale);  // Backlit liquor bottle display
    // Two high-top cocktail tables near front glass
    for (float tx : {3.6f, 5.8f}) {
        cylinder(ctx, tx, 7.55f, 2.3f, 0.05f, 0.92f, 0.88f, 0.70f, 0.28f, 10, 95);
        cylinder(ctx, tx, 8.46f, 2.3f, 0.46f, 0.06f, 0.94f, 0.92f, 0.88f, 16, 85);
    }
    glowSphere(ctx, 4.8f, 9.72f, -0.8f, 0.16f, 1.0f, 0.80f, 0.45f, 2.4f, 0.32f * (0.4f + 0.6f * glow));

    // --- CINEMATIC FINISH PASS: tactile furniture, curated objects and layered light ---

    // Master suite: layered linen, tailored pillows, bedside stone and a quiet art wall.
    box(ctx, -6.0f, 5.155f, -1.46f, 2.50f, 0.035f, 1.55f, 0.76f, 0.68f, 0.54f, 32);
    for (float px : {-6.83f, -6.0f, -5.17f}) {
        box(ctx, px, 5.225f, -2.92f, 0.68f, 0.115f, 0.42f,
            0.97f, 0.94f, 0.88f, 26);
        box(ctx, px, 5.205f, -2.67f, 0.62f, 0.055f, 0.10f,
            0.82f, 0.73f, 0.57f, 28);
    }
    for (float px : {-7.78f, -4.22f}) {
        texturedBox(ctx, tex.wood, 0.75f, px, 4.72f, -3.03f,
                    0.70f, 0.52f, 0.72f, 0.38f, 0.23f, 0.13f, 48);
        texturedBox(ctx, tex.marble, 0.75f, px, 5.00f, -3.03f,
                    0.76f, 0.055f, 0.78f, 0.94f, 0.91f, 0.83f, 88);
        box(ctx, px, 5.035f, -3.03f, 0.12f, 0.025f, 0.12f,
            0.88f, 0.67f, 0.31f, 92);
    }
    box(ctx, -6.0f, 6.25f, -4.57f, 2.25f, 1.22f, 0.10f,
        0.18f, 0.15f, 0.13f, 62);
    box(ctx, -6.0f, 6.25f, -4.505f, 2.08f, 1.05f, 0.025f,
        0.12f, 0.30f, 0.34f, 36, 0.015f, 0.035f, 0.040f);
    box(ctx, -6.0f, 5.66f, -4.48f, 2.48f, 0.045f, 0.05f,
        0.84f, 0.66f, 0.34f, 82);

    // Living salon: stitched cushions, brass feet and a styled coffee-table vignette.
    for (float px : {-7.05f, -6.0f, -4.95f}) {
        box(ctx, px, 1.205f, -2.28f, 0.90f, 0.075f, 0.80f,
            0.96f, 0.93f, 0.87f, 24);
    }
    for (float px : {-7.32f, -4.28f}) {
        for (float pz : {-2.72f, -0.10f}) {
            cylinder(ctx, px, 0.70f, pz, 0.045f, 0.20f,
                     0.42f, 0.31f, 0.20f, 10, 72);
        }
    }
    box(ctx, -5.80f, 1.105f, -0.50f, 1.34f, 0.018f, 0.72f,
        0.20f, 0.33f, 0.35f, 48);
    box(ctx, -5.80f, 1.125f, -0.50f, 0.92f, 0.022f, 0.56f,
        0.91f, 0.84f, 0.68f, 70);
    sphere(ctx, -5.80f, 1.20f, -0.50f, 0.11f, 0.045f, 0.11f,
           0.86f, 0.20f, 0.25f, 70);

    // Dining room: real glass silhouettes, linen runners and a composed centrepiece.
    box(ctx, 5.80f, 1.505f, 1.90f, 3.45f, 0.018f, 0.22f,
        0.82f, 0.68f, 0.42f, 65);
    for (int i = 0; i < 4; ++i) {
        const float gx = 4.35f + i * 0.95f;
        for (float gz : {1.12f, 2.66f}) {
            cylinder(ctx, gx, 1.535f, gz, 0.018f, 0.16f,
                     0.77f, 0.84f, 0.86f, 10, 95);
            sphere(ctx, gx, 1.70f, gz, 0.075f, 0.095f, 0.075f,
                   0.72f, 0.86f, 0.88f, 105);
            cylinder(ctx, gx, 1.54f, gz, 0.050f, 0.012f,
                     0.83f, 0.70f, 0.40f, 12, 92);
        }
    }
    for (int i = 0; i < 3; ++i) {
        sphere(ctx, 5.35f + i * 0.42f, 1.62f, 1.90f,
               0.12f, 0.09f, 0.12f,
               0.88f, 0.28f + 0.12f * i, 0.24f, 52);
    }
    // A warm linear pendant floats above the formal dining table.
    cylinder(ctx, 5.80f, 2.72f, 1.90f, 0.025f, 0.78f,
             0.77f, 0.59f, 0.31f, 10, 95);
    box(ctx, 5.80f, 3.08f, 1.90f, 2.65f, 0.10f, 0.38f,
        0.13f, 0.14f, 0.16f, 92);
    box(ctx, 5.80f, 3.015f, 1.90f, 2.42f, 0.025f, 0.20f,
        0.98f, 0.77f, 0.42f, 68, 0.70f * emitScale, 0.43f * emitScale, 0.14f * emitScale);

    // Show kitchen: inset induction hob, dark sink, sculpted brass tap and task strip.
    box(ctx, 5.80f, 1.682f, -1.68f, 0.92f, 0.022f, 0.68f,
        0.13f, 0.15f, 0.17f, 105);
    for (int i = 0; i < 3; ++i) {
        torusRing(ctx, 5.54f + i * 0.25f, 1.699f, -1.72f,
                  0.070f, 0.084f, 0.52f, 0.55f, 0.57f, 10, 20, 98);
    }
    box(ctx, 6.70f, 1.685f, -1.67f, 0.72f, 0.018f, 0.48f,
        0.12f, 0.15f, 0.17f, 95);
    cylinder(ctx, 6.38f, 1.70f, -1.92f, 0.035f, 0.42f,
             0.78f, 0.62f, 0.32f, 12, 105);
    torusRing(ctx, 6.38f, 2.10f, -1.82f, 0.025f, 0.16f,
              0.78f, 0.62f, 0.32f, 10, 20, 105);
    box(ctx, 5.80f, 2.72f, -1.65f, 3.10f, 0.045f, 0.05f,
        1.0f, 0.76f, 0.39f, 70, 0.62f * emitScale, 0.39f * emitScale, 0.13f * emitScale);

    // Billiard salon: six inset pockets, a proper racked set and a three-light canopy.
    for (float px : {4.48f, 5.80f, 7.12f}) {
        for (float pz : {0.86f, 2.34f}) {
            torusRing(ctx, px, 5.285f, pz, 0.043f, 0.078f,
                      0.09f, 0.10f, 0.11f, 10, 20, 58);
        }
    }
    const float ballColours[10][3] = {
        {0.96f, 0.80f, 0.12f}, {0.12f, 0.26f, 0.72f}, {0.82f, 0.12f, 0.14f},
        {0.43f, 0.16f, 0.55f}, {0.95f, 0.44f, 0.08f}, {0.10f, 0.46f, 0.28f},
        {0.52f, 0.12f, 0.16f}, {0.10f, 0.12f, 0.15f}, {0.88f, 0.82f, 0.68f},
        {0.95f, 0.95f, 0.93f}
    };
    int ballIndex = 0;
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col <= row; ++col) {
            const float bx = 6.10f + row * 0.15f;
            const float bz = 1.60f + (static_cast<float>(col) - row * 0.5f) * 0.14f;
            const float* c = ballColours[ballIndex++];
            sphere(ctx, bx, 5.325f, bz, 0.058f, 0.058f, 0.058f,
                   c[0], c[1], c[2], 112.0f);
        }
    }
    sphere(ctx, 4.95f, 5.325f, 1.60f, 0.058f, 0.058f, 0.058f,
           0.98f, 0.98f, 0.96f, 115.0f);
    line3(ctx, {4.30f, 5.52f, 0.55f}, {5.25f, 5.42f, 1.20f},
          2.2f, 0.62f, 0.42f, 0.22f);
    for (float lx : {4.90f, 5.80f, 6.70f}) {
        cylinder(ctx, lx, 6.60f, 1.60f, 0.018f, 0.62f,
                 0.64f, 0.48f, 0.26f, 10, 90);
        taperedCylinder(ctx, lx, 6.40f, 1.60f, 0.25f, 0.34f, 0.18f,
                        0.12f, 0.14f, 0.16f, 18, 82);
        glowSphere(ctx, lx, 6.30f, 1.60f, 0.07f,
                   0.72f, 0.94f, 0.72f, 2.3f, 0.28f * emitScale);
    }

    // Executive study: a real desk setup with twin displays, keyboard, chair and brass task lamp.
    box(ctx, 6.40f, 5.55f, -2.34f, 0.055f, 0.08f, 0.06f,
        0.76f, 0.60f, 0.32f, 90);
    box(ctx, 6.25f, 5.29f, -2.13f, 0.76f, 0.025f, 0.24f,
        0.10f, 0.11f, 0.12f, 48);
    for (int i = 0; i < 12; ++i) {
        box(ctx, 5.90f + i * 0.06f, 5.306f, -2.13f,
            0.025f, 0.006f, 0.14f, 0.72f, 0.74f, 0.76f, 56);
    }
    sphere(ctx, 6.92f, 5.31f, -2.16f, 0.075f, 0.028f, 0.055f,
           0.20f, 0.22f, 0.24f, 60);
    box(ctx, 5.52f, 5.35f, -2.63f, 0.64f, 0.42f, 0.055f,
        0.06f, 0.08f, 0.10f, 102);
    box(ctx, 5.52f, 5.35f, -2.595f, 0.55f, 0.31f, 0.018f,
        0.12f, 0.28f, 0.34f, 95, 0.02f, 0.08f, 0.12f);
    box(ctx, 6.35f, 4.88f, -1.42f, 0.88f, 0.18f, 0.80f,
        0.12f, 0.13f, 0.15f, 52);
    box(ctx, 6.35f, 5.30f, -1.78f, 0.82f, 0.64f, 0.14f,
        0.16f, 0.18f, 0.21f, 70);
    for (float px : {6.0f, 6.70f}) {
        cylinder(ctx, px, 4.55f, -1.42f, 0.035f, 0.48f,
                 0.12f, 0.13f, 0.15f, 10, 65);
    }
    cylinder(ctx, 7.40f, 5.25f, -2.20f, 0.025f, 0.55f,
             0.78f, 0.60f, 0.31f, 10, 95);
    line3(ctx, {7.40f, 5.78f, -2.20f}, {7.10f, 5.92f, -2.20f},
          2.0f, 0.82f, 0.64f, 0.34f);
    glowSphere(ctx, 7.08f, 5.92f, -2.20f, 0.065f,
               1.0f, 0.80f, 0.48f, 2.1f, 0.24f * emitScale);

    // Penthouse cinema: framed micro-LED wall, acoustic fins, subwoofers and plush seat pads.
    box(ctx, -4.50f, 8.85f, -3.535f, 3.82f, 2.05f, 0.08f,
        0.16f, 0.17f, 0.19f, 105);
    box(ctx, -4.50f, 8.85f, -3.485f, 3.62f, 1.86f, 0.025f,
        0.035f, 0.055f, 0.075f, 118, 0.015f, 0.045f, 0.075f);
    box(ctx, -4.50f, 7.585f, 1.13f, 3.10f, 0.065f, 0.98f,
        0.16f, 0.25f, 0.34f, 35);
    for (float px : {-5.55f, -4.50f, -3.45f}) {
        box(ctx, px, 8.085f, 1.12f, 0.92f, 0.075f, 0.82f,
            0.30f, 0.42f, 0.53f, 26);
        box(ctx, px, 8.20f, 1.57f, 0.88f, 0.48f, 0.16f,
            0.18f, 0.29f, 0.40f, 30);
        box(ctx, px - 0.43f, 8.02f, 1.10f, 0.08f, 0.30f, 0.72f,
            0.11f, 0.17f, 0.23f, 50);
        box(ctx, px + 0.43f, 8.02f, 1.10f, 0.08f, 0.30f, 0.72f,
            0.11f, 0.17f, 0.23f, 50);
    }
    for (int i = 0; i < 18; ++i) {
        const float px = -6.65f + i * 0.25f;
        box(ctx, px, 8.80f, -3.36f, 0.035f, 1.72f, 0.035f,
            0.25f, 0.19f, 0.14f, 52);
    }
    for (float px : {-6.72f, -2.28f}) {
        box(ctx, px, 8.80f, -3.25f, 0.24f, 1.05f, 0.30f,
            0.035f, 0.045f, 0.055f, 90);
        sphere(ctx, px, 8.98f, -3.08f, 0.075f, 0.075f, 0.035f,
               0.10f, 0.12f, 0.14f, 80);
        sphere(ctx, px, 8.58f, -3.08f, 0.12f, 0.12f, 0.04f,
               0.08f, 0.10f, 0.12f, 80);
    }
    box(ctx, -4.50f, 7.58f, -0.10f, 4.10f, 0.025f, 0.05f,
        0.90f, 0.66f, 0.30f, 70, 0.55f * emitScale, 0.31f * emitScale, 0.09f * emitScale);

    // Cocktail bar: illuminated bottle plinths, decanters and glassware on the onyx counter.
    for (int i = 0; i < 4; ++i) {
        const float bx = 3.62f + i * 0.76f;
        cylinder(ctx, bx, 8.68f, -0.52f, 0.018f, 0.12f,
                 0.72f, 0.56f, 0.31f, 10, 100);
        sphere(ctx, bx, 8.86f, -0.52f, 0.075f, 0.13f, 0.075f,
               0.37f + i * 0.06f, 0.18f, 0.08f, 100);
        cylinder(ctx, bx, 8.98f, -0.52f, 0.025f, 0.10f,
                 0.72f, 0.56f, 0.31f, 10, 100);
    }
    for (float bx : {4.12f, 5.45f}) {
        cylinder(ctx, bx, 8.70f, 2.30f, 0.014f, 0.16f,
                 0.80f, 0.87f, 0.89f, 10, 105);
        sphere(ctx, bx, 8.86f, 2.30f, 0.085f, 0.10f, 0.085f,
               0.78f, 0.88f, 0.90f, 110);
    }

    // A gallery-like finish for the central landing: sculptural plinths and framed art.
    for (int side : {-1, 1}) {
        const float px = static_cast<float>(side) * 8.70f;
        box(ctx, px, 1.12f, 3.55f, 0.66f, 0.16f, 0.66f,
            0.18f, 0.19f, 0.20f, 72);
        taperedCylinder(ctx, px, 1.20f, 3.55f, 0.13f, 0.19f, 0.74f,
                        0.82f, 0.66f, 0.40f, 16, 95);
        sphere(ctx, px, 2.12f, 3.55f, 0.20f, 0.31f, 0.20f,
               0.74f, 0.60f, 0.43f, 100);
        glowSphere(ctx, px, 2.48f, 3.55f, 0.055f,
                   1.0f, 0.78f, 0.42f, 2.1f, 0.22f * emitScale);
    }
}

void drawArchedEntry(const RenderContext& ctx) {
    const auto& tex = getTextures();
    const float cx = 0.35f, base = 0.65f, spring = 5.45f, z = 5.15f;
    const float glow = ctx.warmLightStrength();

    // Monumental triple-height limestone portal frame
    texturedBox(ctx, tex.limestone, 0.5f, cx, 4.42f, 4.85f, 6.8f, 8.05f, 0.72f, 0.36f, 0.37f, 0.38f, 48);

    // Larger walnut pivot doors keep their real-world proportions while the portal grows.
    texturedBox(ctx, tex.wood, 0.8f, cx - 0.84f, 2.78f, z + 0.18f, 1.60f, 4.24f, 0.20f, 0.44f, 0.24f, 0.11f, 60);
    texturedBox(ctx, tex.wood, 0.8f, cx + 0.84f, 2.78f, z + 0.18f, 1.60f, 4.24f, 0.20f, 0.48f, 0.26f, 0.12f, 60);
    for (int side : {-1, 1}) {
        float dx = cx + side * 0.84f;
        box(ctx, dx, 2.78f, z + 0.31f, 0.05f, 3.84f, 0.045f, 0.86f, 0.68f, 0.28f, 108);
        box(ctx, dx - side * 0.50f, 2.78f, z + 0.31f, 0.04f, 3.84f, 0.045f, 0.86f, 0.68f, 0.28f, 108);
        cylinder(ctx, dx - side * 0.17f, 1.98f, z + 0.40f, 0.034f, 1.68f, 0.90f, 0.72f, 0.30f, 12, 108);
    }

    // Wider fanlight transom with radial bronze muntins.
    box(ctx, cx, 5.42f, z + 0.23f, 3.75f, 0.10f, 0.13f, 0.82f, 0.66f, 0.28f, 98);
    for (int i = -2; i <= 2; ++i) {
        box(ctx, cx + i * 0.62f, 6.30f, z + 0.21f, 0.045f, 1.62f, 0.10f, 0.14f, 0.13f, 0.12f, 84);
    }

    archRing(ctx, cx, base, spring, z + 0.32f, 1.94f, 2.58f, 0.80f, 0.78f, 0.72f, 0.46f);
    box(ctx, cx, 7.95f, z + 0.32f, 0.72f, 0.72f, 0.62f, 0.88f, 0.85f, 0.78f, 55);

    // Ornate Classical Triangular Pediment Crown & Gold Medallion atop the Entry Portal
    box(ctx, cx, 8.28f, z + 0.28f, 7.45f, 0.24f, 0.88f, 0.84f, 0.82f, 0.76f, 55);
    triangle(ctx, {cx - 3.65f, 8.40f, z + 0.70f}, {cx + 3.65f, 8.40f, z + 0.70f},
             {cx, 9.88f, z + 0.70f}, 0.0f, 0.0f, 1.0f, 0.86f, 0.84f, 0.78f, 52);
    triangle(ctx, {cx - 3.15f, 8.52f, z + 0.72f}, {cx + 3.15f, 8.52f, z + 0.72f},
             {cx, 9.64f, z + 0.72f}, 0.0f, 0.0f, 1.0f, 0.74f, 0.72f, 0.66f, 48);
    sphere(ctx, cx, 9.02f, z + 0.78f, 0.28f, 0.28f, 0.12f, 0.90f, 0.72f, 0.30f, 108);
    sphere(ctx, cx, 10.08f, z + 0.70f, 0.18f, 0.26f, 0.18f, 0.90f, 0.72f, 0.30f, 108);

    // Broader classical pilasters give the entrance a proper monumental frame.
    for (int side : {-1, 1}) {
        float px = cx + side * 3.08f;
        texturedBox(ctx, tex.limestone, 0.6f, px, 4.10f, z + 0.24f, 0.66f, 7.10f, 0.66f, 0.78f, 0.76f, 0.70f, 54);
        box(ctx, px, 7.68f, z + 0.24f, 0.96f, 0.30f, 0.78f, 0.86f, 0.83f, 0.76f, 62);
        box(ctx, px, 4.25f, z + 0.55f, 0.28f, 0.70f, 0.18f, 0.82f, 0.65f, 0.26f, 95);
        glowSphere(ctx, px, 4.66f, z + 0.66f, 0.12f, 1.0f, 0.72f, 0.34f, 2.7f, 0.36f * glow);

        // Monumental urn planters flanking grand entry bridge
        float ux = cx + side * 3.62f;
        taperedCylinder(ctx, ux, 0.14f, 7.65f, 0.32f, 0.48f, 0.82f, 0.78f, 0.76f, 0.70f, 18, 42);
        sphere(ctx, ux, 1.25f, 7.65f, 0.46f, 0.58f, 0.46f, 0.11f, 0.38f, 0.16f, 20);
        glowSphere(ctx, ux, 0.98f, 7.95f, 0.07f, 1.0f, 0.68f, 0.30f, 2.4f, 0.28f * glow);
    }
}

void drawGrandPorteCochere(const RenderContext& ctx) {
    const auto& tex = getTextures();
    const float glow = ctx.warmLightStrength();
    const float cx = 0.35f;
    const float roofZ = 7.65f;

    // Four independent limestone columns frame the ceremonial stair without blocking it.
    for (float px : {cx - 4.75f, cx + 4.75f}) {
        for (float pz : {5.55f, 9.75f}) {
            texturedBox(ctx, tex.limestone, 0.55f, px, 0.80f, pz,
                        0.98f, 0.30f, 0.98f, 0.80f, 0.78f, 0.70f, 50);
            taperedCylinder(ctx, px, 0.95f, pz, 0.43f, 0.33f, 7.18f,
                            0.86f, 0.83f, 0.76f, 24, 66);
            torusRing(ctx, px, 1.18f, pz, 0.055f, 0.39f,
                      0.82f, 0.78f, 0.69f, 10, 28, 60);
            texturedBox(ctx, tex.limestone, 0.62f, px, 8.20f, pz,
                        0.98f, 0.28f, 0.98f, 0.88f, 0.84f, 0.76f, 62);
            drawLightBeamCone(ctx, px, 0.96f, pz, 0.56f, 1.05f, 4.20f, 1.0f, 0.74f, 0.36f, 0.09f * glow);
        }
    }

    // Floating limestone canopy stays clear of the enlarged entrance arch.
    texturedBox(ctx, tex.limestone, 0.60f, cx, 8.50f, roofZ,
                12.10f, 0.48f, 5.90f, 0.84f, 0.82f, 0.76f, 58);
    texturedBox(ctx, tex.wood, 0.78f, cx, 8.245f, roofZ,
                11.65f, 0.085f, 5.45f, 0.48f, 0.29f, 0.15f, 46);

    // Slim charcoal fascia and champagne-brass perimeter inlay.
    box(ctx, cx, 8.27f, 10.48f, 11.95f, 0.18f, 0.16f, 0.12f, 0.13f, 0.15f, 82);
    box(ctx, cx, 8.27f, 4.82f, 11.95f, 0.18f, 0.16f, 0.12f, 0.13f, 0.15f, 82);
    box(ctx, -5.58f, 8.27f, roofZ, 0.16f, 0.18f, 5.55f, 0.12f, 0.13f, 0.15f, 82);
    box(ctx, 6.28f, 8.27f, roofZ, 0.16f, 0.18f, 5.55f, 0.12f, 0.13f, 0.15f, 82);
    box(ctx, cx, 8.255f, 10.38f, 11.55f, 0.035f, 0.035f,
        0.92f, 0.72f, 0.34f, 95);
    box(ctx, cx, 8.255f, 4.92f, 11.55f, 0.035f, 0.035f,
        0.92f, 0.72f, 0.34f, 95);

    // Warm recessed downlights and perimeter coves.
    if (!ctx.shadowPass && glow > 0.10f) {
        for (float lx : {-3.3f, -1.1f, 1.1f, 3.3f}) {
            for (float lz : {6.25f, 9.05f}) {
                glowSphere(ctx, cx + lx, 8.18f, lz, 0.075f,
                           1.0f, 0.78f, 0.44f, 2.2f, 0.30f * glow);
            }
        }
        box(ctx, cx, 8.19f, 10.20f, 11.35f, 0.025f, 0.025f,
            1.0f, 0.76f, 0.38f, 70, 0.85f * glow, 0.54f * glow, 0.20f * glow);
        box(ctx, cx, 8.19f, 5.10f, 11.35f, 0.025f, 0.025f,
            1.0f, 0.76f, 0.38f, 70, 0.85f * glow, 0.54f * glow, 0.20f * glow);
    }
}

void drawPenthouseAndRoof(const RenderContext& ctx) {
    const auto& tex = getTextures();
    const float glow = ctx.warmLightStrength();

    // Level 3 Wrap-Around Sky Terrace Floor Slab (y = 7.45, x: -9.8 .. +9.8, z: -5.2 .. +5.2)
    texturedBox(ctx, tex.limestone, 0.5f, 0.0f, 7.45f, 0.0f, 19.6f, 0.22f, 10.6f, 0.80f, 0.78f, 0.72f, 48);
    // Sky Terrace gold handrail & corner posts
    box(ctx, 0.0f, 8.26f, 5.22f, 19.3f, 0.06f, 0.07f, 0.86f, 0.68f, 0.28f, 100);
    box(ctx, 0.0f, 8.26f, -5.22f, 19.3f, 0.06f, 0.07f, 0.86f, 0.68f, 0.28f, 100);
    box(ctx, -9.70f, 8.26f, 0.0f, 0.07f, 0.06f, 10.4f, 0.86f, 0.68f, 0.28f, 100);
    box(ctx, 9.70f, 8.26f, 0.0f, 0.07f, 0.06f, 10.4f, 0.86f, 0.68f, 0.28f, 100);
    for (int i = 0; i <= 12; ++i) {
        float px = -9.6f + i * 1.60f;
        box(ctx, px, 7.90f, 5.22f, 0.055f, 0.72f, 0.055f, 0.14f, 0.13f, 0.12f, 80);
        box(ctx, px, 7.90f, -5.22f, 0.055f, 0.72f, 0.055f, 0.14f, 0.13f, 0.12f, 80);
    }

    // Level 3 Penthouse Sky Pavilion Walls (x: -7.6 .. +7.6, z: -4.0 .. +4.0, y: 7.56 .. 10.48)
    // Corner limestone piers
    for (float px : {-7.45f, 7.45f}) {
        for (float pz : {-3.85f, 3.85f}) {
            texturedBox(ctx, tex.limestone, 0.5f, px, 9.02f, pz, 0.85f, 2.92f, 0.85f, 0.86f, 0.84f, 0.78f, 42);
        }
    }
    // Penthouse mullions around huge panoramic wrap-around glass
    drawWindowMullions(ctx, 0.0f, 9.02f, 4.00f, 13.8f, 2.86f, false, false, true);
    drawWindowMullions(ctx, 0.0f, 9.02f, -4.00f, 13.8f, 2.86f, false, false, true);
    drawWindowMullions(ctx, -7.60f, 9.02f, 0.0f, 7.0f, 2.86f, false, true, true);
    drawWindowMullions(ctx, 7.60f, 9.02f, 0.0f, 7.0f, 2.86f, false, true, true);

    // Rooftop Sky-Lounge Seating on Left Terrace
    for (float rz : {-1.8f, 1.8f}) {
        box(ctx, -8.75f, 7.72f, rz, 1.35f, 0.30f, 0.78f, 0.94f, 0.92f, 0.87f, 18);
    }

    // Dramatic Floating Cantilevered Modernist Penthouse Roof (y = 10.70)
    box(ctx, 0.0f, 10.76f, 0.0f, 19.4f, 0.36f, 11.4f, 0.12f, 0.13f, 0.15f, 65);
    texturedBox(ctx, tex.wood, 0.7f, 0.0f, 10.52f, 0.0f, 18.8f, 0.10f, 10.8f, 0.48f, 0.29f, 0.15f, 42);
    if (!ctx.shadowPass && glow > 0.12f) {
        box(ctx, 0.0f, 10.48f, 5.32f, 18.6f, 0.05f, 0.05f,
            1.0f, 0.76f, 0.38f, 70, 0.95f * glow, 0.62f * glow, 0.24f * glow);
        box(ctx, 0.0f, 10.48f, -5.32f, 18.6f, 0.05f, 0.05f,
            1.0f, 0.76f, 0.38f, 70, 0.95f * glow, 0.62f * glow, 0.24f * glow);
    }

    // 4th-Tier Imperial Belvedere Sky-Observatory Crown (y: 10.94 .. 14.35)
    texturedBox(ctx, tex.limestone, 0.55f, 0.0f, 11.04f, 0.0f, 10.4f, 0.24f, 6.2f, 0.80f, 0.78f, 0.72f, 48);
    for (float px : {-4.55f, 4.55f}) {
        for (float pz : {-2.45f, 2.45f}) {
            texturedBox(ctx, tex.limestone, 0.55f, px, 12.16f, pz, 0.58f, 2.02f, 0.58f, 0.86f, 0.84f, 0.78f, 46);
        }
    }
    drawWindowMullions(ctx, 0.0f, 12.16f, 2.55f, 8.5f, 1.96f, false, false, true);
    drawWindowMullions(ctx, 0.0f, 12.16f, -2.55f, 8.5f, 1.96f, false, false, true);
    drawWindowMullions(ctx, -4.65f, 12.16f, 0.0f, 4.3f, 1.96f, false, true, true);
    drawWindowMullions(ctx, 4.65f, 12.16f, 0.0f, 4.3f, 1.96f, false, true, true);
    // Warm Belvedere chandelier inside the 4th-tier glass crown
    if (!ctx.shadowPass) {
        glowSphere(ctx, 0.0f, 12.45f, 0.0f, 0.24f, 1.0f, 0.82f, 0.46f, 3.0f, 0.42f * (0.4f + 0.6f * glow));
    }
    // Stepped Slate & Gold Pyramid Observatory Roof reaching y = 14.35
    texturedBox(ctx, tex.roofSlate, 0.6f, 0.0f, 13.28f, 0.0f, 10.8f, 0.24f, 6.4f, 0.14f, 0.15f, 0.17f, 58);
    box(ctx, 0.0f, 13.56f, 0.0f, 7.2f, 0.34f, 4.2f, 0.16f, 0.17f, 0.20f, 62);
    box(ctx, 0.0f, 13.88f, 0.0f, 4.2f, 0.34f, 2.4f, 0.86f, 0.68f, 0.28f, 105);
    if (!ctx.shadowPass && glow > 0.15f) {
        box(ctx, 0.0f, 14.08f, 0.0f, 3.6f, 0.08f, 1.8f,
            1.0f, 0.84f, 0.48f, 60, 0.95f * glow, 0.66f * glow, 0.28f * glow);
    }
    cylinder(ctx, 0.0f, 14.12f, 0.0f, 0.06f, 0.55f, 0.90f, 0.72f, 0.30f, 12, 105);

    // Penthouse soffit downlight orbs
    for (float sx : {-8.2f, -4.1f, 0.0f, 4.1f, 8.2f}) {
        glowSphere(ctx, sx, 10.42f, 5.15f, 0.08f, 1.0f, 0.74f, 0.38f, 2.1f, 0.30f * glow);
        glowSphere(ctx, sx, 10.42f, -5.15f, 0.08f, 1.0f, 0.74f, 0.38f, 2.1f, 0.30f * glow);
    }
}

void drawRearLoggiaAndFirePit(const RenderContext& ctx) {
    const auto& tex = getTextures();
    const float glow = ctx.warmLightStrength();

    texturedBox(ctx, tex.limestone, 0.45f, 0.0f, 0.08f, -9.2f, 21.0f, 0.16f, 8.4f,
                0.78f, 0.76f, 0.70f, 38);

    // Left Rear Alfresco Dining Pergola
    for (float px : {-8.4f, -1.8f}) {
        texturedBox(ctx, tex.limestone, 0.6f, px, 1.95f, -11.2f, 0.44f, 3.70f, 0.44f, 0.80f, 0.78f, 0.72f, 44);
    }
    texturedBox(ctx, tex.wood, 0.7f, -5.1f, 3.86f, -11.2f, 7.2f, 0.24f, 0.32f, 0.45f, 0.27f, 0.14f, 42);
    for (int i = 0; i < 12; ++i) {
        float rx = -8.5f + i * 0.62f;
        texturedBox(ctx, tex.wood, 0.7f, rx, 4.04f, -8.1f, 0.14f, 0.20f, 6.4f, 0.48f, 0.29f, 0.15f, 42);
        if (!ctx.shadowPass && i % 2 == 0) {
            sphere(ctx, rx, 4.16f, -11.0f, 0.32f, 0.24f, 0.32f, 0.14f, 0.42f, 0.18f, 18);
            sphere(ctx, rx + 0.1f, 4.10f, -11.25f, 0.22f, 0.20f, 0.22f,
                   (i % 4) ? 0.92f : 0.88f, (i % 4) ? 0.20f : 0.30f, (i % 4) ? 0.54f : 0.68f, 26);
        }
    }
    // Outdoor stone kitchen island & dining table
    texturedBox(ctx, tex.limestone, 0.5f, -7.6f, 0.62f, -8.2f, 0.92f, 0.96f, 3.6f, 0.74f, 0.72f, 0.66f, 38);
    box(ctx, -7.6f, 1.14f, -8.2f, 1.02f, 0.08f, 3.7f, 0.16f, 0.17f, 0.18f, 78);
    texturedBox(ctx, tex.wood, 0.8f, -4.6f, 0.92f, -8.6f, 2.8f, 0.09f, 1.3f, 0.52f, 0.32f, 0.17f, 52);

    // Right Rear Sunken Fire-Pit Lounge (x = 5.4, z = -9.8)
    const float fx = 5.4f, fz = -9.8f;
    taperedCylinder(ctx, fx, 0.16f, fz, 0.94f, 0.86f, 0.42f, 0.24f, 0.25f, 0.26f, 22, 42);
    cylinder(ctx, fx, 0.56f, fz, 0.70f, 0.06f, 0.14f, 0.08f, 0.05f, 16, 15);
    for (int i = 0; i < 7; ++i) {
        float a = PI * 0.15f + (PI * 1.45f) * static_cast<float>(i) / 6.0f;
        float bx = fx + std::cos(a) * 2.30f;
        float bz = fz + std::sin(a) * 2.30f;
        glPushMatrix();
        glTranslatef(bx, 0.42f, bz);
        glRotatef(-a * 180.0f / PI, 0.0f, 1.0f, 0.0f);
        box(ctx, 0, 0, 0, 0.68f, 0.48f, 1.12f, 0.78f, 0.76f, 0.70f, 28);
        box(ctx, 0, 0.28f, 0, 0.62f, 0.11f, 1.04f, 0.93f, 0.91f, 0.85f, 16);
        glPopMatrix();
    }
    if (!ctx.shadowPass) {
        glowSphere(ctx, fx, 0.64f, fz, 0.28f, 1.0f, 0.46f, 0.12f, 2.3f, 0.36f + 0.32f * glow);
    }
}

void drawWheel(const RenderContext& ctx, float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    setMaterial(ctx, 0.03f, 0.032f, 0.036f, 22);
    GLUquadric* q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);
    gluCylinder(q, 0.39f, 0.39f, 0.24f, 24, 1);
    gluDisk(q, 0, 0.39f, 24, 1);
    glTranslatef(0, 0, 0.24f);
    gluDisk(q, 0, 0.39f, 24, 1);
    setMaterial(ctx, 0.72f, 0.74f, 0.78f, 108);
    gluDisk(q, 0, 0.27f, 20, 1);
    setMaterial(ctx, 0.80f, 0.10f, 0.10f, 85);
    gluDisk(q, 0, 0.11f, 12, 1);
    gluDeleteQuadric(q);
    glPopMatrix();
}

void drawSportsCar(const RenderContext& ctx, float cx, float cz,
                   float br, float bg, float bb) {
    const float carGlow = 0.25f + 0.75f * ctx.warmLightStrength();
    // Sculpted metallic body + flared wheel-arch haunches
    box(ctx, cx, 0.64f, cz, 1.88f, 0.52f, 4.42f, br, bg, bb, 125);
    for (float zOff : {-1.32f, 1.30f}) {
        sphere(ctx, cx - 0.88f, 0.66f, cz + zOff, 0.20f, 0.28f, 0.64f, br * 1.05f, bg * 1.05f, bb * 1.05f, 125);
        sphere(ctx, cx + 0.88f, 0.66f, cz + zOff, 0.20f, 0.28f, 0.64f, br * 1.05f, bg * 1.05f, bb * 1.05f, 125);
    }
    quad(ctx, {cx - 0.92f, 0.90f, cz + 0.50f}, {cx + 0.92f, 0.90f, cz + 0.50f},
         {cx + 0.88f, 0.74f, cz + 2.20f}, {cx - 0.88f, 0.74f, cz + 2.20f},
         0, 0.98f, 0.16f, br * 1.10f, bg * 1.10f, bb * 1.10f, 125);
    // Smooth teardrop fastback cabin roof
    sphere(ctx, cx, 1.08f, cz - 0.22f, 0.78f, 0.36f, 1.35f, br * 0.85f, bg * 0.85f, bb * 0.85f, 125);
    // Carbon fiber GT rear wing & quad chrome exhausts
    box(ctx, cx, 1.04f, cz - 2.02f, 1.72f, 0.045f, 0.28f, 0.08f, 0.09f, 0.10f, 95);
    box(ctx, cx - 0.45f, 0.94f, cz - 2.00f, 0.05f, 0.18f, 0.14f, 0.08f, 0.09f, 0.10f, 90);
    box(ctx, cx + 0.45f, 0.94f, cz - 2.00f, 0.05f, 0.18f, 0.14f, 0.08f, 0.09f, 0.10f, 90);
    for (float ex : {-0.58f, -0.44f, 0.44f, 0.58f}) {
        cylinder(ctx, cx + ex, 0.42f, cz - 2.24f, 0.04f, 0.08f, 0.76f, 0.78f, 0.82f, 10, 115);
    }
    // Side mirrors
    box(ctx, cx - 1.00f, 1.00f, cz + 0.50f, 0.18f, 0.10f, 0.14f, br, bg, bb, 95);
    box(ctx, cx + 1.00f, 1.00f, cz + 0.50f, 0.18f, 0.10f, 0.14f, br, bg, bb, 95);
    // Grille & front carbon splitter
    box(ctx, cx, 0.58f, cz + 2.23f, 1.15f, 0.22f, 0.06f, 0.24f, 0.26f, 0.28f, 95);
    box(ctx, cx, 0.39f, cz + 2.22f, 1.88f, 0.08f, 0.14f, 0.10f, 0.11f, 0.12f, 70);

    for (float zOff : {-1.32f, 1.30f}) {
        drawWheel(ctx, cx - 0.98f, 0.41f, cz + zOff);
        drawWheel(ctx, cx + 0.74f, 0.41f, cz + zOff);
    }

    glowSphere(ctx, cx - 0.68f, 0.74f, cz + 2.22f, 0.09f, 0.88f, 0.95f, 1.0f, 2.4f, 0.36f * carGlow);
    glowSphere(ctx, cx + 0.68f, 0.74f, cz + 2.22f, 0.09f, 0.88f, 0.95f, 1.0f, 2.4f, 0.36f * carGlow);
    box(ctx, cx, 0.82f, cz - 2.23f, 1.66f, 0.07f, 0.05f, 0.95f, 0.12f, 0.10f, 90, 0.85f * carGlow, 0.05f, 0.05f);
}

void drawHelicopter(const RenderContext& ctx, float hx, float hy, float hz) {
    // Sleek Billionaire Twin-Turbine Private Helicopter on the Helipad (scaled up 1.24x!)
    const float glow = ctx.warmLightStrength();
    glPushMatrix();
    glTranslatef(hx, hy, hz);
    glRotatef(-28.0f, 0.0f, 1.0f, 0.0f);
    glScalef(1.24f, 1.24f, 1.24f);

    // Landing skids
    for (float sx : {-0.92f, 0.92f}) {
        box(ctx, sx, 0.08f, 0.0f, 0.08f, 0.08f, 3.60f, 0.78f, 0.78f, 0.80f, 95);
        for (float sz : {-0.95f, 0.85f}) {
            box(ctx, sx * 0.78f, 0.32f, sz, 0.07f, 0.48f, 0.08f, 0.76f, 0.76f, 0.78f, 95);
        }
    }

    // Glossy obsidian & champagne-gold fuselage
    sphere(ctx, 0.0f, 1.05f, 0.25f, 1.02f, 0.82f, 2.15f, 0.06f, 0.08f, 0.12f, 120);
    box(ctx, 0.0f, 0.92f, 0.25f, 1.98f, 0.12f, 2.60f, 0.88f, 0.70f, 0.28f, 110);  // Gold pinstripe
    // Twin turbine cowlings atop cabin
    for (float ex : {-0.34f, 0.34f}) {
        sphere(ctx, ex, 1.78f, -0.35f, 0.28f, 0.26f, 1.15f, 0.14f, 0.16f, 0.20f, 105);
    }

    // Tapered tail boom & vertical stabilizer fin
    taperedCylinder(ctx, 0.0f, 1.12f, -1.65f, 0.26f, 0.14f, 0.10f, 0.06f, 0.08f, 0.12f, 12, 100);
    box(ctx, 0.0f, 1.12f, -2.55f, 0.28f, 0.28f, 3.15f, 0.06f, 0.08f, 0.12f, 105);
    box(ctx, 0.0f, 1.56f, -4.05f, 0.10f, 0.95f, 0.58f, 0.08f, 0.10f, 0.14f, 105);
    box(ctx, 0.0f, 1.14f, -3.55f, 1.45f, 0.08f, 0.36f, 0.88f, 0.70f, 0.28f, 105);

    // Navigation strobes (red port, green starboard, white tail)
    float strobe = (std::sin(ctx.timeSec * 6.0f) > 0.65f) ? 1.0f : 0.25f;
    glowSphere(ctx, -1.04f, 0.95f, 0.20f, 0.055f, 1.0f, 0.15f, 0.12f, 2.4f, 0.40f * strobe);
    glowSphere(ctx, 1.04f, 0.95f, 0.20f, 0.055f, 0.15f, 1.0f, 0.38f, 2.4f, 0.40f * strobe);
    glowSphere(ctx, 0.0f, 2.08f, -4.10f, 0.06f, 1.0f, 0.96f, 0.88f, 2.4f, 0.38f * (0.4f + 0.6f * glow));

    // Rotor mast & slowly spinning 4-blade main rotor + tail rotor
    cylinder(ctx, 0.0f, 1.85f, 0.0f, 0.10f, 0.42f, 0.28f, 0.30f, 0.34f, 12, 95);
    glPushMatrix();
    glTranslatef(0.0f, 2.24f, 0.0f);
    glRotatef(ctx.timeSec * 52.0f, 0.0f, 1.0f, 0.0f);
    box(ctx, 0.0f, 0.0f, 0.0f, 6.40f, 0.04f, 0.22f, 0.10f, 0.11f, 0.13f, 80);
    box(ctx, 0.0f, 0.0f, 0.0f, 0.22f, 0.04f, 6.40f, 0.10f, 0.11f, 0.13f, 80);
    // Gold blade tips
    box(ctx, -3.12f, 0.0f, 0.0f, 0.24f, 0.045f, 0.23f, 0.92f, 0.74f, 0.24f, 95);
    box(ctx, 3.12f, 0.0f, 0.0f, 0.24f, 0.045f, 0.23f, 0.92f, 0.74f, 0.24f, 95);
    box(ctx, 0.0f, 0.0f, -3.12f, 0.23f, 0.045f, 0.24f, 0.92f, 0.74f, 0.24f, 95);
    box(ctx, 0.0f, 0.0f, 3.12f, 0.23f, 0.045f, 0.24f, 0.92f, 0.74f, 0.24f, 95);
    glPopMatrix();

    // Tail rotor
    glPushMatrix();
    glTranslatef(0.14f, 1.56f, -4.05f);
    glRotatef(ctx.timeSec * 140.0f, 1.0f, 0.0f, 0.0f);
    box(ctx, 0.0f, 0.0f, 0.0f, 0.04f, 1.05f, 0.09f, 0.14f, 0.15f, 0.16f, 80);
    box(ctx, 0.0f, 0.0f, 0.0f, 0.04f, 0.09f, 1.05f, 0.14f, 0.15f, 0.16f, 80);
    glPopMatrix();

    glPopMatrix();
}

void drawSupercarGalleryAndHelipad(const RenderContext& ctx) {
    const auto& tex = getTextures();
    const float glow = ctx.warmLightStrength();

    // Grand 3-Car Luxury Supercar Showroom (x: 9.6 .. 26.8, z: -4.8 .. +4.8, y: 0 .. 4.35)
    texturedBox(ctx, tex.limestone, 0.45f, 26.7f, 2.15f, 0.0f, 0.52f, 4.30f, 9.6f, 0.80f, 0.78f, 0.72f, 38);
    texturedBox(ctx, tex.limestone, 0.45f, 18.2f, 2.15f, -4.6f, 17.2f, 4.30f, 0.52f, 0.80f, 0.78f, 0.72f, 38);
    // Showroom floor & illuminated vehicle turntable pads
    texturedBox(ctx, tex.paving, 0.35f, 18.1f, 0.08f, 0.2f, 16.8f, 0.16f, 9.4f, 0.48f, 0.48f, 0.46f, 52);
    for (float sx : {12.2f, 17.4f, 22.6f}) {
        cylinder(ctx, sx, 0.17f, 1.6f, 1.70f, 0.03f, 0.16f, 0.17f, 0.19f, 26, 95);
        torusRing(ctx, sx, 0.19f, 1.6f, 0.025f, 1.72f, 0.88f, 0.70f, 0.28f, 8, 28, 100);
    }

    // Front showroom stone piers, decorative keystones & cantilevered timber-lined roof slab
    for (float px : {9.85f, 14.8f, 20.0f, 26.45f}) {
        texturedBox(ctx, tex.limestone, 0.5f, px, 2.15f, 4.65f, 0.52f, 4.30f, 0.58f, 0.78f, 0.76f, 0.70f, 44);
    }
    for (float ax : {12.32f, 17.40f, 23.22f}) {
        box(ctx, ax, 3.82f, 4.72f, 0.52f, 0.56f, 0.64f, 0.88f, 0.85f, 0.78f, 52);
        box(ctx, ax, 3.82f, 5.05f, 0.30f, 0.34f, 0.05f, 0.88f, 0.70f, 0.28f, 105);
    }
    texturedBox(ctx, tex.limestone, 0.5f, 18.15f, 4.05f, 4.65f, 17.2f, 0.54f, 0.58f, 0.78f, 0.76f, 0.70f, 44);
    box(ctx, 18.15f, 4.42f, 0.25f, 17.8f, 0.30f, 10.2f, 0.13f, 0.14f, 0.16f, 60);
    texturedBox(ctx, tex.wood, 0.7f, 18.15f, 4.22f, 4.90f, 17.0f, 0.10f, 1.45f, 0.48f, 0.29f, 0.15f, 44);

    // Warm showroom linear ceiling strips
    box(ctx, 18.15f, 3.74f, 4.92f, 16.2f, 0.06f, 0.05f,
        1.0f, 0.76f, 0.38f, 70, 0.90f * (0.25f + 0.75f * glow), 0.58f * (0.25f + 0.75f * glow), 0.22f * (0.25f + 0.75f * glow));
    for (float sx : {12.2f, 17.4f, 22.6f}) {
        glowSphere(ctx, sx, 3.95f, 1.6f, 0.13f, 1.0f, 0.76f, 0.40f, 2.5f, 0.32f * glow);
    }

    // THREE Supercars in the Gallery!
    drawSportsCar(ctx, 12.2f, 1.6f, 0.05f, 0.09f, 0.16f);  // Midnight Sapphire GT
    drawSportsCar(ctx, 17.4f, 1.6f, 0.76f, 0.11f, 0.14f);  // Rosso Corsa Exotic
    drawSportsCar(ctx, 22.6f, 1.6f, 0.88f, 0.80f, 0.62f);  // Pearl Champagne Hypercar

    // --- ROOFTOP PRIVATE HELIPAD DECK (x = 15.6, y = 4.58, z = 0.2, R = 4.65m) ---
    const float hx = 15.6f, hz = 0.2f;
    taperedCylinder(ctx, hx, 4.52f, hz, 4.65f, 4.58f, 0.18f, 0.20f, 0.22f, 0.25f, 8, 50);
    cylinder(ctx, hx, 4.70f, hz, 3.95f, 0.03f, 0.14f, 0.15f, 0.17f, 36, 40);
    torusRing(ctx, hx, 4.72f, hz, 0.05f, 3.25f, 0.92f, 0.74f, 0.22f, 8, 36, 85);
    box(ctx, hx - 0.78f, 4.73f, hz, 0.28f, 0.03f, 2.50f, 0.96f, 0.80f, 0.24f, 80);
    box(ctx, hx + 0.78f, 4.73f, hz, 0.28f, 0.03f, 2.50f, 0.96f, 0.80f, 0.24f, 80);
    box(ctx, hx, 4.73f, hz, 1.56f, 0.03f, 0.28f, 0.96f, 0.80f, 0.24f, 80);

    const float pulse = 0.5f + 0.5f * std::sin(ctx.timeSec * 3.2f);
    for (int i = 0; i < 8; ++i) {
        float a = 2.0f * PI * static_cast<float>(i) / 8.0f + PI / 8.0f;
        float bx = hx + std::cos(a) * 4.30f;
        float bz = hz + std::sin(a) * 4.30f;
        glowSphere(ctx, bx, 4.76f, bz, 0.09f,
                   (i % 2) ? 0.20f : 1.0f,
                   (i % 2) ? 0.88f : 0.70f,
                   (i % 2) ? 1.0f : 0.18f,
                   2.2f, (0.28f + 0.32f * pulse) * (0.4f + 0.6f * glow));
    }
    drawHelicopter(ctx, hx, 4.74f, hz);

    // --- HELIPAD VIP GLASS OBSERVATION LOUNGE (x = 24.0, y: 4.58 .. 7.15) ---
    texturedBox(ctx, tex.limestone, 0.5f, 24.0f, 5.85f, -3.5f, 5.2f, 2.55f, 0.44f, 0.82f, 0.80f, 0.74f, 40);
    texturedBox(ctx, tex.limestone, 0.5f, 26.4f, 5.85f, -0.2f, 0.44f, 2.55f, 7.0f, 0.82f, 0.80f, 0.74f, 40);
    drawWindowMullions(ctx, 24.0f, 5.85f, 3.2f, 4.8f, 2.40f, false, false, true);
    drawWindowMullions(ctx, 21.6f, 5.85f, -0.2f, 6.4f, 2.40f, false, true, true);
    box(ctx, 24.0f, 7.20f, -0.2f, 5.8f, 0.22f, 7.4f, 0.13f, 0.14f, 0.16f, 62);
    // VIP lounge sofa & bar inside
    box(ctx, 24.2f, 4.88f, -1.6f, 2.6f, 0.42f, 0.95f, 0.88f, 0.85f, 0.78f, 18);
    glowSphere(ctx, 24.0f, 6.85f, 0.0f, 0.14f, 1.0f, 0.80f, 0.44f, 2.3f, 0.30f * glow);
}

void drawFarWestSpaPavilion(const RenderContext& ctx) {
    const auto& tex = getTextures();
    const float glow = ctx.warmLightStrength();
    // Attaches seamlessly at x = -19.5 .. -29.8, extending the palace to ~56.6m total width!
    constexpr float cx = -24.65f;
    constexpr float cz = -0.55f;

    // Foundation plinth & indoor spa deck
    texturedBox(ctx, tex.limestone, 0.42f, cx, 0.35f, cz, 10.3f, 0.70f, 10.75f, 0.68f, 0.66f, 0.60f, 38);
    texturedBox(ctx, tex.poolTile, 0.6f, cx, 0.72f, cz, 6.2f, 0.08f, 6.4f, 0.14f, 0.58f, 0.70f, 92);

    // Colonnade piers & stone spandrel bands matching WestResidentialWing
    for (float px : {-29.45f, -24.65f, -19.85f}) {
        for (float pz : {4.65f, -5.75f}) {
            texturedBox(ctx, tex.limestone, 0.55f, px, 2.45f, pz, 0.52f, 3.58f, 0.52f, 0.86f, 0.84f, 0.78f, 48);
        }
    }
    texturedBox(ctx, tex.limestone, 0.52f, cx, 0.97f, 4.66f, 9.8f, 0.36f, 0.42f, 0.78f, 0.76f, 0.70f, 44);
    texturedBox(ctx, tex.limestone, 0.52f, cx, 4.12f, 4.66f, 10.2f, 0.42f, 0.48f, 0.88f, 0.85f, 0.79f, 56);
    texturedBox(ctx, tex.limestone, 0.52f, cx, 0.97f, -5.75f, 9.8f, 0.36f, 0.42f, 0.78f, 0.76f, 0.70f, 44);
    texturedBox(ctx, tex.limestone, 0.52f, cx, 4.12f, -5.75f, 10.2f, 0.42f, 0.48f, 0.88f, 0.85f, 0.79f, 56);
    texturedBox(ctx, tex.limestone, 0.48f, -29.60f, 0.97f, cz, 0.42f, 0.36f, 10.4f, 0.78f, 0.76f, 0.70f, 44);
    texturedBox(ctx, tex.limestone, 0.48f, -29.60f, 4.12f, cz, 0.42f, 0.42f, 10.4f, 0.88f, 0.85f, 0.79f, 56);

    drawWindowMullions(ctx, cx, 2.55f, 4.68f, 9.0f, 2.72f, true, false, true);
    drawWindowMullions(ctx, cx, 2.55f, -5.76f, 9.0f, 2.72f, true, false, true);
    drawWindowMullions(ctx, -29.60f, 2.55f, cz, 9.6f, 2.72f, true, true, true);

    // Interior warm cedar sauna wall, tiered benches, massage beds & heated plunge lights
    if (!ctx.shadowPass) {
        texturedBox(ctx, tex.wood, 0.75f, cx, 2.40f, -4.6f, 6.2f, 3.1f, 0.24f, 0.56f, 0.35f, 0.18f, 45);
        texturedBox(ctx, tex.wood, 0.75f, cx, 1.08f, -4.1f, 5.4f, 0.28f, 0.65f, 0.62f, 0.38f, 0.20f, 42);
        texturedBox(ctx, tex.wood, 0.75f, cx, 1.48f, -4.35f, 5.4f, 0.26f, 0.45f, 0.62f, 0.38f, 0.20f, 42);
        for (float lx : {-27.6f, -21.7f}) {
            texturedBox(ctx, tex.wood, 0.8f, lx, 0.92f, 2.4f, 1.05f, 0.34f, 2.0f, 0.48f, 0.29f, 0.15f, 40);
            box(ctx, lx, 1.14f, 2.4f, 0.96f, 0.14f, 1.90f, 0.96f, 0.94f, 0.90f, 18);
            cylinder(ctx, lx, 1.24f, 3.10f, 0.08f, 0.42f, 0.20f, 0.62f, 0.70f, 12);
            glowSphere(ctx, lx, 1.15f, 0.8f, 0.08f, 1.0f, 0.74f, 0.36f, 2.2f, 0.28f * glow);
        }
        drawIndoorPlant(ctx, -28.6f, 0.72f, -4.2f, 1.0f);
        drawIndoorPlant(ctx, -20.8f, 0.72f, -4.2f, 1.0f);
        glowSphere(ctx, cx, 3.78f, cz, 0.16f, 0.30f, 0.86f, 1.0f, 2.8f, 0.32f * (0.4f + 0.6f * glow));
    }

    // Rooftop Sunset Garden & Pergola Deck (y = 4.46) with fire-table & hanging lanterns
    texturedBox(ctx, tex.limestone, 0.5f, cx, 4.46f, cz, 10.4f, 0.22f, 10.9f, 0.82f, 0.80f, 0.74f, 50);
    box(ctx, cx, 5.26f, 4.82f, 10.1f, 0.06f, 0.07f, 0.86f, 0.68f, 0.28f, 100);
    box(ctx, cx, 5.26f, -5.90f, 10.1f, 0.06f, 0.07f, 0.86f, 0.68f, 0.28f, 100);
    box(ctx, -29.75f, 5.26f, cz, 0.07f, 0.06f, 10.7f, 0.86f, 0.68f, 0.28f, 100);
    for (float px : {-28.4f, -20.9f}) {
        for (float pz : {-3.6f, 2.5f}) {
            texturedBox(ctx, tex.wood, 0.75f, px, 5.82f, pz, 0.20f, 2.50f, 0.20f, 0.44f, 0.27f, 0.14f, 58);
        }
    }
    texturedBox(ctx, tex.wood, 0.72f, cx, 7.08f, cz, 8.6f, 0.14f, 7.2f, 0.48f, 0.29f, 0.15f, 46);
    box(ctx, cx, 4.84f, -2.0f, 3.6f, 0.36f, 1.05f, 0.92f, 0.89f, 0.83f, 18);
    box(ctx, cx - 1.9f, 4.84f, -0.5f, 1.05f, 0.36f, 2.1f, 0.92f, 0.89f, 0.83f, 18);
    texturedBox(ctx, tex.marble, 0.9f, cx, 5.02f, -0.4f, 1.65f, 0.12f, 1.05f, 0.93f, 0.91f, 0.86f, 88);
    if (!ctx.shadowPass) {
        glowSphere(ctx, cx, 5.18f, -0.4f, 0.18f, 1.0f, 0.48f, 0.12f, 2.3f, 0.36f * (0.4f + 0.6f * glow));
        for (float lx : {cx - 2.0f, cx, cx + 2.0f}) {
            glowSphere(ctx, lx, 6.72f, cz, 0.11f, 1.0f, 0.76f, 0.40f, 2.4f, 0.30f * glow);
        }
    }
    drawIndoorPlant(ctx, -28.4f, 4.58f, 3.8f, 1.05f);
}

void drawEastTennisClubhouse(const RenderContext& ctx) {
    const auto& tex = getTextures();
    const float glow = ctx.warmLightStrength();
    // Glass & Limestone Tennis Viewing Pavilion at x: 27.6 .. 33.8, z: -7.4 .. -1.2 (widening frontage to ~64m!)
    const float cx = 30.7f, cz = -4.3f;
    texturedBox(ctx, tex.limestone, 0.45f, cx, 0.25f, cz, 6.4f, 0.50f, 6.4f, 0.72f, 0.70f, 0.64f, 36);
    for (float px : {27.9f, 33.5f}) {
        for (float pz : {-7.1f, -1.5f}) {
            texturedBox(ctx, tex.limestone, 0.55f, px, 2.15f, pz, 0.46f, 3.30f, 0.46f, 0.84f, 0.82f, 0.76f, 46);
        }
    }
    drawWindowMullions(ctx, cx, 2.15f, -1.5f, 5.1f, 2.8f, true, false, true);
    drawWindowMullions(ctx, cx, 2.15f, -7.1f, 5.1f, 2.8f, true, false, true);
    drawWindowMullions(ctx, 33.5f, 2.15f, cz, 5.1f, 2.8f, true, true, true);
    // Pitched dark slate pavilion roof + champagne-gold finial
    texturedBox(ctx, tex.roofSlate, 0.6f, cx, 3.96f, cz, 7.0f, 0.28f, 7.0f, 0.14f, 0.15f, 0.17f, 58);
    taperedCylinder(ctx, cx, 4.10f, cz, 3.65f, 0.35f, 1.45f, 0.16f, 0.17f, 0.20f, 4, 58);
    sphere(ctx, cx, 5.65f, cz, 0.18f, 0.28f, 0.18f, 0.90f, 0.72f, 0.30f, 105);

    if (!ctx.shadowPass) {
        // Clubhouse bar counter, espresso bar & bistro lounge inside
        texturedBox(ctx, tex.marble, 0.8f, cx, 0.95f, -3.6f, 2.8f, 0.90f, 0.80f, 0.92f, 0.89f, 0.84f, 84);
        for (float bx : {cx - 0.9f, cx, cx + 0.9f}) {
            cylinder(ctx, bx, 0.50f, -2.8f, 0.04f, 0.62f, 0.88f, 0.70f, 0.28f, 10, 95);
            cylinder(ctx, bx, 1.12f, -2.8f, 0.20f, 0.08f, 0.26f, 0.18f, 0.12f, 12, 30);
        }
        glowSphere(ctx, cx, 3.45f, cz, 0.16f, 1.0f, 0.78f, 0.42f, 2.6f, 0.36f * (0.35f + 0.65f * glow));
    }
}


void drawWestResidentialWing(const RenderContext& ctx) {
    const auto& tex = getTextures();
    const float glow = ctx.warmLightStrength();
    constexpr float x = -14.55f;
    constexpr float z = -0.55f;

    // An attached 9.75m-wide residential pavilion with its own foundation and floor plates.
    texturedBox(ctx, tex.limestone, 0.42f, x, 0.35f, z, 9.75f, 0.70f, 10.75f,
                0.68f, 0.66f, 0.60f, 38);
    box(ctx, x, 0.78f, z, 9.90f, 0.10f, 10.88f, 0.20f, 0.21f, 0.22f, 48);

    // Ground floor: tall front/rear glazing framed by limestone piers and stone bands.
    for (float px : {-19.03f, -10.08f}) {
        for (float pz : {4.77f, -5.87f}) {
            texturedBox(ctx, tex.limestone, 0.55f, px, 2.45f, pz, 0.52f, 3.58f, 0.50f,
                        0.86f, 0.84f, 0.78f, 48);
        }
    }
    texturedBox(ctx, tex.limestone, 0.52f, x, 0.97f, 4.78f, 8.95f, 0.36f, 0.42f,
                0.78f, 0.76f, 0.70f, 44);
    texturedBox(ctx, tex.limestone, 0.52f, x, 4.12f, 4.78f, 9.55f, 0.42f, 0.48f,
                0.88f, 0.85f, 0.79f, 56);
    texturedBox(ctx, tex.limestone, 0.52f, x, 0.97f, -5.87f, 8.95f, 0.36f, 0.42f,
                0.78f, 0.76f, 0.70f, 44);
    texturedBox(ctx, tex.limestone, 0.52f, x, 4.12f, -5.87f, 9.55f, 0.42f, 0.48f,
                0.88f, 0.85f, 0.79f, 56);
    drawWindowMullions(ctx, x, 2.55f, 4.80f, 8.20f, 2.72f, true);
    drawWindowMullions(ctx, x, 2.55f, -5.88f, 8.20f, 2.72f, true);

    // West elevation is a real ribbon-glass facade, not a glass pane laid over a solid wall.
    texturedBox(ctx, tex.limestone, 0.48f, -19.22f, 0.97f, z, 0.42f, 0.36f, 10.46f,
                0.78f, 0.76f, 0.70f, 44);
    texturedBox(ctx, tex.limestone, 0.48f, -19.22f, 4.12f, z, 0.42f, 0.42f, 10.46f,
                0.88f, 0.85f, 0.79f, 56);
    drawWindowMullions(ctx, -19.22f, 2.55f, z, 9.80f, 2.72f, true, true);

    // Upper guest-suite level, aligned to the lower pavilion and its window rhythm.
    for (float px : {-19.03f, -10.08f}) {
        for (float pz : {4.77f, -5.87f}) {
            texturedBox(ctx, tex.limestone, 0.55f, px, 5.90f, pz, 0.52f, 2.80f, 0.50f,
                        0.86f, 0.84f, 0.78f, 48);
        }
    }
    texturedBox(ctx, tex.limestone, 0.52f, x, 4.78f, 4.78f, 8.95f, 0.34f, 0.42f,
                0.78f, 0.76f, 0.70f, 44);
    texturedBox(ctx, tex.limestone, 0.52f, x, 7.20f, 4.78f, 9.55f, 0.34f, 0.48f,
                0.88f, 0.85f, 0.79f, 56);
    texturedBox(ctx, tex.limestone, 0.52f, x, 4.78f, -5.87f, 8.95f, 0.34f, 0.42f,
                0.78f, 0.76f, 0.70f, 44);
    texturedBox(ctx, tex.limestone, 0.52f, x, 7.20f, -5.87f, 9.55f, 0.34f, 0.48f,
                0.88f, 0.85f, 0.79f, 56);
    drawWindowMullions(ctx, x, 5.92f, 4.80f, 8.15f, 2.38f, true, false, true);
    drawWindowMullions(ctx, x, 5.92f, -5.88f, 8.15f, 2.38f, true, false, true);

    // Upper west ribbon window also remains transparent and framed by matching stone bands.
    texturedBox(ctx, tex.limestone, 0.48f, -19.22f, 4.78f, z, 0.42f, 0.34f, 10.46f,
                0.78f, 0.76f, 0.70f, 44);
    texturedBox(ctx, tex.limestone, 0.48f, -19.22f, 7.20f, z, 0.42f, 0.34f, 10.46f,
                0.88f, 0.85f, 0.79f, 56);
    drawWindowMullions(ctx, -19.22f, 5.92f, z, 9.80f, 2.38f, true, true, true);

    // Long pool-facing balcony on three substantial limestone columns.
    texturedBox(ctx, tex.limestone, 0.55f, x, 4.56f, 5.63f, 9.95f, 0.22f, 1.78f,
                0.80f, 0.78f, 0.72f, 48);
    for (float px : {-18.55f, -10.55f}) {
        taperedCylinder(ctx, px, 0.72f, 5.78f, 0.30f, 0.24f, 3.70f,
                        0.84f, 0.82f, 0.76f, 20, 54);
        box(ctx, px, 4.47f, 5.78f, 0.62f, 0.18f, 0.62f, 0.88f, 0.85f, 0.78f, 58);
    }
    box(ctx, x, 4.68f, 6.48f, 9.55f, 0.06f, 0.07f, 0.86f, 0.68f, 0.28f, 100);
    box(ctx, x, 5.42f, 6.48f, 9.55f, 0.07f, 0.08f, 0.88f, 0.70f, 0.30f, 105);
    for (int i = 0; i <= 12; ++i) {
        float px = -19.12f + i * 0.76f;
        box(ctx, px, 5.02f, 6.48f, 0.045f, 0.72f, 0.045f, 0.14f, 0.13f, 0.12f, 86);
    }
    if (!ctx.shadowPass && glow > 0.12f) {
        box(ctx, x, 4.43f, 6.47f, 9.30f, 0.035f, 0.035f,
            1.0f, 0.76f, 0.38f, 70, 0.76f * glow, 0.48f * glow, 0.18f * glow);
    }

    // Pool-facing sky lounge: teak deck rug, paired deep-cushion armchairs and marble table.
    texturedBox(ctx, tex.wood, 0.85f, x, 4.70f, 5.58f,
                8.75f, 0.035f, 1.48f, 0.48f, 0.30f, 0.17f, 42);
    for (float px : {-16.75f, -12.35f}) {
        box(ctx, px, 4.91f, 5.42f, 1.70f, 0.32f, 0.98f, 0.16f, 0.39f, 0.39f, 24);
        box(ctx, px, 5.25f, 5.07f, 1.68f, 0.54f, 0.18f, 0.13f, 0.32f, 0.33f, 22);
        box(ctx, px - 0.78f, 5.00f, 5.43f, 0.14f, 0.34f, 0.90f, 0.43f, 0.27f, 0.15f, 56);
        box(ctx, px + 0.78f, 5.00f, 5.43f, 0.14f, 0.34f, 0.90f, 0.43f, 0.27f, 0.15f, 56);
        box(ctx, px - 0.48f, 5.10f, 5.08f, 0.34f, 0.08f, 0.06f, 0.91f, 0.84f, 0.67f, 30);
    }
    taperedCylinder(ctx, x, 4.74f, 5.38f, 0.12f, 0.18f, 0.48f,
                    0.46f, 0.30f, 0.18f, 16, 60);
    texturedBox(ctx, tex.marble, 0.95f, x, 5.23f, 5.38f,
                1.22f, 0.09f, 0.78f, 0.95f, 0.93f, 0.88f, 96);
    for (float px : {-18.35f, -10.75f}) {
        taperedCylinder(ctx, px, 4.70f, 5.16f, 0.31f, 0.37f, 0.50f,
                        0.26f, 0.28f, 0.24f, 22, 40);
        sphere(ctx, px, 5.52f, 5.16f, 0.34f, 0.52f, 0.34f, 0.12f, 0.38f, 0.18f, 25);
        sphere(ctx, px - 0.13f, 5.34f, 5.20f, 0.22f, 0.30f, 0.22f, 0.15f, 0.43f, 0.21f, 25);
    }
    for (int i = 0; i <= 12; ++i) {
        float px = -19.12f + i * 0.76f;
        glowSphere(ctx, px, 4.84f, 6.43f, 0.035f,
                   1.0f, 0.70f, 0.34f, 2.0f, 0.18f * glow);
    }

    // New roof terrace and timber pergola make the wing a separate architectural mass.
    texturedBox(ctx, tex.limestone, 0.50f, x, 7.43f, z, 10.00f, 0.22f, 11.25f,
                0.82f, 0.80f, 0.74f, 50);
    box(ctx, x, 8.43f, 5.02f, 9.75f, 0.07f, 0.08f, 0.86f, 0.68f, 0.28f, 100);
    box(ctx, x, 8.43f, -6.10f, 9.75f, 0.07f, 0.08f, 0.86f, 0.68f, 0.28f, 100);
    box(ctx, -19.48f, 8.43f, z, 0.08f, 0.07f, 11.0f, 0.86f, 0.68f, 0.28f, 100);
    for (int i = 0; i <= 12; ++i) {
        float px = -19.28f + i * 0.79f;
        box(ctx, px, 8.00f, 5.02f, 0.055f, 0.90f, 0.055f, 0.14f, 0.13f, 0.12f, 82);
        box(ctx, px, 8.00f, -6.10f, 0.055f, 0.90f, 0.055f, 0.14f, 0.13f, 0.12f, 82);
    }
    for (int i = 0; i <= 14; ++i) {
        float pz = -5.95f + i * 0.77f;
        box(ctx, -19.48f, 8.00f, pz, 0.055f, 0.90f, 0.055f, 0.14f, 0.13f, 0.12f, 82);
    }
    for (float px : {-18.35f, -10.75f}) {
        for (float pz : {-3.75f, 0.85f}) {
            texturedBox(ctx, tex.wood, 0.75f, px, 8.78f, pz, 0.22f, 2.50f, 0.22f,
                        0.42f, 0.25f, 0.13f, 58);
        }
    }
    texturedBox(ctx, tex.wood, 0.72f, x, 10.08f, -1.45f, 8.00f, 0.25f, 5.10f,
                0.44f, 0.27f, 0.14f, 60);
    texturedBox(ctx, tex.wood, 0.72f, x, 9.98f, -1.45f, 8.40f, 0.10f, 5.40f,
                0.50f, 0.31f, 0.17f, 46);
    for (int i = 0; i < 13; ++i) {
        float sx = -18.30f + i * 0.625f;
        box(ctx, sx, 10.18f, -1.45f, 0.10f, 0.08f, 5.10f,
            0.90f, 0.72f, 0.42f, 82, 0.24f * glow, 0.15f * glow, 0.06f * glow);
    }

    // A pair of sky-lounge seats and a low marble table on the new upper terrace.
    box(ctx, -16.55f, 7.78f, 3.35f, 2.35f, 0.28f, 0.90f, 0.92f, 0.89f, 0.82f, 18);
    box(ctx, -12.55f, 7.78f, 3.35f, 2.35f, 0.28f, 0.90f, 0.92f, 0.89f, 0.82f, 18);
    texturedBox(ctx, tex.marble, 0.85f, x, 7.86f, 2.55f, 1.85f, 0.09f, 0.78f,
                0.94f, 0.92f, 0.87f, 82);

    // Pergola lounge beneath the timber slats: sectional, daybeds and marble fire table.
    texturedBox(ctx, tex.wood, 0.85f, x, 7.56f, -1.45f,
                7.45f, 0.035f, 4.75f, 0.48f, 0.30f, 0.17f, 42);
    box(ctx, x, 7.83f, -3.08f, 3.65f, 0.34f, 0.92f, 0.92f, 0.89f, 0.83f, 20);
    box(ctx, x, 8.14f, -3.48f, 3.65f, 0.48f, 0.18f, 0.87f, 0.83f, 0.77f, 20);
    for (float px : {-17.45f, -11.65f}) {
        box(ctx, px, 7.83f, -1.30f, 1.45f, 0.34f, 1.65f, 0.88f, 0.84f, 0.78f, 20);
        box(ctx, px, 8.14f, -1.72f, 1.45f, 0.48f, 0.18f, 0.83f, 0.79f, 0.73f, 20);
    }
    taperedCylinder(ctx, x, 7.58f, -1.78f, 0.18f, 0.26f, 0.62f,
                    0.40f, 0.27f, 0.16f, 18, 58);
    texturedBox(ctx, tex.marble, 0.9f, x, 8.22f, -1.78f,
                1.72f, 0.10f, 1.05f, 0.94f, 0.92f, 0.86f, 90);
    for (float px : {-16.55f, -14.55f, -12.55f}) {
        cylinder(ctx, px, 9.55f, -1.45f, 0.025f, 0.46f, 0.60f, 0.47f, 0.28f, 10, 82);
        glowSphere(ctx, px, 9.28f, -1.45f, 0.12f,
                   1.0f, 0.76f, 0.42f, 2.8f, 0.30f * glow);
    }
    for (float px : {-18.55f, -10.55f}) {
        taperedCylinder(ctx, px, 7.55f, 2.80f, 0.38f, 0.46f, 0.72f,
                        0.36f, 0.32f, 0.24f, 18, 38);
        sphere(ctx, px, 8.68f, 2.80f, 0.56f, 0.75f, 0.55f,
               0.12f, 0.36f, 0.17f, 28);
        sphere(ctx, px - 0.26f, 8.46f, 2.92f, 0.35f, 0.48f, 0.37f,
               0.15f, 0.43f, 0.20f, 28);
    }

    if (!ctx.shadowPass && glow > 0.12f) {
        box(ctx, x, 4.30f, 4.98f, 9.25f, 0.035f, 0.035f,
            1.0f, 0.76f, 0.38f, 68, 0.78f * glow, 0.50f * glow, 0.18f * glow);
        box(ctx, x, 10.00f, -4.03f, 7.60f, 0.035f, 0.035f,
            1.0f, 0.76f, 0.38f, 68, 0.65f * glow, 0.42f * glow, 0.16f * glow);
    }
}

void drawVillaShellOpaque(const RenderContext& ctx) {
    const auto& tex = getTextures();
    const float glow = ctx.warmLightStrength();

    // Base monumental limestone podium (x: -10.2 .. +10.2, z: -5.6 .. +5.6)
    texturedBox(ctx, tex.limestone, 0.42f, 0.0f, 0.325f, 0.0f, 20.4f, 0.65f, 11.4f, 0.66f, 0.64f, 0.58f, 32);

    // --- LEVEL 1 WALLS (y: 0.65 .. 4.30) ---
    texturedBox(ctx, tex.limestone, 0.48f, -8.85f, 2.48f, 4.95f, 1.30f, 3.65f, 0.44f, 0.84f, 0.82f, 0.76f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, 8.85f, 2.48f, 4.95f, 1.30f, 3.65f, 0.44f, 0.84f, 0.82f, 0.76f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, -5.45f, 0.78f, 4.95f, 5.55f, 0.26f, 0.44f, 0.84f, 0.82f, 0.76f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, -5.45f, 4.10f, 4.95f, 5.55f, 0.40f, 0.44f, 0.84f, 0.82f, 0.76f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, 5.60f, 0.78f, 4.95f, 5.25f, 0.26f, 0.44f, 0.84f, 0.82f, 0.76f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, 5.60f, 4.10f, 4.95f, 5.25f, 0.40f, 0.44f, 0.84f, 0.82f, 0.76f, 40);

    // Rear Level 1 wall with wide panoramic glass opening
    texturedBox(ctx, tex.limestone, 0.48f, -8.25f, 2.48f, -4.95f, 2.50f, 3.65f, 0.44f, 0.84f, 0.82f, 0.76f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, 8.25f, 2.48f, -4.95f, 2.50f, 3.65f, 0.44f, 0.84f, 0.82f, 0.76f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, 0.0f, 0.78f, -4.95f, 14.2f, 0.26f, 0.44f, 0.84f, 0.82f, 0.76f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, 0.0f, 4.10f, -4.95f, 14.2f, 0.40f, 0.44f, 0.84f, 0.82f, 0.76f, 40);

    // Left Level 1 wall (facing pool!) with tall glass window
    texturedBox(ctx, tex.limestone, 0.48f, -9.45f, 2.48f, -3.75f, 0.44f, 3.65f, 2.75f, 0.84f, 0.82f, 0.76f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, -9.45f, 2.48f, 3.75f, 0.44f, 3.65f, 2.75f, 0.84f, 0.82f, 0.76f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, -9.45f, 0.78f, 0.0f, 0.44f, 0.26f, 4.9f, 0.84f, 0.82f, 0.76f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, -9.45f, 4.10f, 0.0f, 0.44f, 0.40f, 4.9f, 0.84f, 0.82f, 0.76f, 40);
    // Right Level 1 wall adjoining supercar gallery
    texturedBox(ctx, tex.limestone, 0.48f, 9.45f, 2.48f, 0.0f, 0.44f, 3.65f, 10.1f, 0.84f, 0.82f, 0.76f, 40);

    // String course Level 1 -> Level 2
    box(ctx, 0.0f, 4.36f, 0.0f, 19.6f, 0.22f, 10.6f, 0.26f, 0.27f, 0.28f, 46);

    // --- LEVEL 2 WALLS (y: 4.48 .. 7.36) ---
    texturedBox(ctx, tex.limestone, 0.48f, -8.75f, 5.92f, 4.80f, 1.45f, 2.88f, 0.42f, 0.86f, 0.85f, 0.80f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, 8.75f, 5.92f, 4.80f, 1.45f, 2.88f, 0.42f, 0.86f, 0.85f, 0.80f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, -5.35f, 4.60f, 4.80f, 5.35f, 0.24f, 0.42f, 0.86f, 0.85f, 0.80f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, -5.35f, 7.20f, 4.80f, 5.35f, 0.34f, 0.42f, 0.86f, 0.85f, 0.80f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, 5.50f, 4.60f, 4.80f, 5.15f, 0.24f, 0.42f, 0.86f, 0.85f, 0.80f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, 5.50f, 7.20f, 4.80f, 5.15f, 0.34f, 0.42f, 0.86f, 0.85f, 0.80f, 40);

    // Rear Level 2 walls
    texturedBox(ctx, tex.limestone, 0.48f, -8.5f, 5.92f, -4.80f, 1.85f, 2.88f, 0.42f, 0.86f, 0.85f, 0.80f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, 0.0f, 5.92f, -4.80f, 4.6f, 2.88f, 0.42f, 0.86f, 0.85f, 0.80f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, 8.5f, 5.92f, -4.80f, 1.85f, 2.88f, 0.42f, 0.86f, 0.85f, 0.80f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, -5.0f, 4.60f, -4.80f, 5.4f, 0.24f, 0.42f, 0.86f, 0.85f, 0.80f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, -5.0f, 7.20f, -4.80f, 5.4f, 0.34f, 0.42f, 0.86f, 0.85f, 0.80f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, 5.0f, 4.60f, -4.80f, 5.4f, 0.24f, 0.42f, 0.86f, 0.85f, 0.80f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, 5.0f, 7.20f, -4.80f, 5.4f, 0.34f, 0.42f, 0.86f, 0.85f, 0.80f, 40);

    // Side Level 2 walls
    texturedBox(ctx, tex.limestone, 0.48f, -9.25f, 5.92f, 0.0f, 0.42f, 2.88f, 9.6f, 0.86f, 0.85f, 0.80f, 40);
    texturedBox(ctx, tex.limestone, 0.48f, 9.25f, 5.92f, 0.0f, 0.42f, 2.88f, 9.6f, 0.86f, 0.85f, 0.80f, 40);

    // Corner decorative stone quoins
    for (int i = 0; i < 11; ++i) {
        float qy = 0.95f + i * 0.58f;
        box(ctx, -9.48f, qy, 4.98f, 0.36f, 0.24f, 0.22f, 0.74f, 0.72f, 0.66f, 34);
        box(ctx, 9.48f, qy, 4.98f, 0.36f, 0.24f, 0.22f, 0.74f, 0.72f, 0.66f, 34);
    }

    // Window Mullions across Level 1 & Level 2 (with champagne-gold accent frames on Level 2)
    drawWindowMullions(ctx, -5.45f, 2.42f, 4.96f, 5.50f, 3.04f, true);
    drawWindowMullions(ctx, 5.60f, 2.42f, 4.96f, 5.20f, 3.04f, true);
    drawWindowMullions(ctx, -5.35f, 5.90f, 4.81f, 5.30f, 2.34f, true, false, true);
    drawWindowMullions(ctx, 5.50f, 5.90f, 4.81f, 5.10f, 2.34f, true, false, true);
    drawWindowMullions(ctx, 0.0f, 2.42f, -4.96f, 14.1f, 3.04f, true);
    drawWindowMullions(ctx, -5.00f, 5.90f, -4.81f, 5.30f, 2.34f, true);
    drawWindowMullions(ctx, 5.00f, 5.90f, -4.81f, 5.30f, 2.34f, true);
    drawWindowMullions(ctx, -9.46f, 2.42f, 0.0f, 4.85f, 3.04f, true, true);

    // Symmetrical Twin Cantilevered Level 2 Balconies (Left & Right!) with Gold Handrails
    for (float bx : {-5.95f, 6.05f}) {
        texturedBox(ctx, tex.limestone, 0.5f, bx, 4.22f, 5.85f, 7.2f, 0.22f, 1.90f, 0.76f, 0.74f, 0.68f, 48);
        box(ctx, bx, 5.10f, 6.72f, 7.1f, 0.06f, 0.07f, 0.88f, 0.70f, 0.28f, 105);
        for (int i = 0; i < 6; ++i) {
            box(ctx, bx - 3.4f + i * 1.36f, 4.70f, 6.72f, 0.055f, 0.76f, 0.055f, 0.14f, 0.13f, 0.12f, 80);
        }
    }
    // Monumental classical columns flanking front terrace corners
    for (float x : {-8.8f, 8.8f}) {
        taperedCylinder(ctx, x, 0.65f, 5.18f, 0.26f, 0.22f, 3.55f, 0.82f, 0.80f, 0.74f, 18, 48);
        box(ctx, x, 4.28f, 5.18f, 0.66f, 0.20f, 0.66f, 0.88f, 0.85f, 0.78f, 52);
    }

    // Grand Illuminated Ceremonial Arrival Steps (6 wide treads with warm LED under-glow + Flanking Balustrades!)
    for (int i = 0; i < 6; ++i) {
        float sy = 0.11f + i * 0.11f;
        float sz = 7.75f - i * 0.48f;
        texturedBox(ctx, tex.marble, 0.6f, 0.35f, sy, sz, 7.0f, 0.18f, 0.54f, 0.92f, 0.89f, 0.84f, 70);
        if (!ctx.shadowPass && glow > 0.15f) {
            box(ctx, 0.35f, sy - 0.05f, sz + 0.28f, 6.8f, 0.03f, 0.03f,
                1.0f, 0.76f, 0.36f, 70, 0.90f * glow, 0.60f * glow, 0.22f * glow);
        }
    }
    // Flanking Ceremonial Stair Cheek Walls, Gold Handrails & Golden Sphere Finials
    for (float sx : {-3.25f, 3.95f}) {
        texturedBox(ctx, tex.limestone, 0.5f, sx, 0.55f, 7.85f, 0.56f, 1.10f, 0.56f, 0.82f, 0.80f, 0.74f, 45);
        sphere(ctx, sx, 1.24f, 7.85f, 0.22f, 0.24f, 0.22f, 0.90f, 0.72f, 0.30f, 108);
        line3(ctx, {sx, 1.12f, 7.85f}, {sx, 1.62f, 5.35f}, 3.5f, 0.90f, 0.72f, 0.30f);
        for (int b = 0; b < 4; ++b) {
            float t = static_cast<float>(b) / 3.0f;
            cylinder(ctx, sx, 0.35f + t * 0.45f, 7.45f - t * 1.9f, 0.032f, 0.85f, 0.82f, 0.80f, 0.74f, 10, 50);
        }
    }

    // Architectural wall-wash uplights + Volumetric Warm Light Cones across front facade
    for (float lx : {-7.8f, -3.9f, 4.1f, 8.0f}) {
        box(ctx, lx, 0.72f, 5.22f, 0.18f, 0.10f, 0.18f, 0.16f, 0.16f, 0.17f, 65);
        glowSphere(ctx, lx, 0.80f, 5.24f, 0.09f, 1.0f, 0.72f, 0.36f, 2.4f, 0.34f * glow);
        drawLightBeamCone(ctx, lx, 0.82f, 5.24f, 0.14f, 1.25f, 3.80f, 1.0f, 0.72f, 0.34f, 0.12f * glow);
    }

    // Ornate Classical Dentil Cornice Blocks along Level 1->2 & Level 2->3 front facades
    for (int i = 0; i < 24; ++i) {
        float dx = -9.2f + i * 0.80f;
        if (dx > -2.8f && dx < 3.5f) continue;
        box(ctx, dx, 4.24f, 5.22f, 0.28f, 0.14f, 0.22f, 0.86f, 0.84f, 0.78f, 48);
        box(ctx, dx, 7.36f, 5.15f, 0.28f, 0.14f, 0.22f, 0.88f, 0.86f, 0.80f, 48);
    }
    // Decorative Gold-Topped Stone Urns crowning the Level 3 Sky Terrace corners
    for (float ux : {-9.65f, 9.65f}) {
        for (float uz : {-5.15f, 5.15f}) {
            taperedCylinder(ctx, ux, 7.56f, uz, 0.18f, 0.26f, 0.42f, 0.82f, 0.80f, 0.74f, 12, 50);
            sphere(ctx, ux, 8.12f, uz, 0.16f, 0.20f, 0.16f, 0.88f, 0.70f, 0.28f, 105);
        }
    }

    drawWestResidentialWing(ctx);
    drawFarWestSpaPavilion(ctx);
    drawArchedEntry(ctx);
    drawGrandPorteCochere(ctx);
    drawPenthouseAndRoof(ctx);
    drawSupercarGalleryAndHelipad(ctx);
    drawEastTennisClubhouse(ctx);
    drawRearLoggiaAndFirePit(ctx);
}

void drawFirePitFlames(const RenderContext& ctx) {
    if (ctx.shadowPass) return;
    const float fx = 5.4f, fz = -9.8f;
    const float t = ctx.timeSec;
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);

    for (int i = 0; i < 8; ++i) {
        float phase = t * 5.2f + static_cast<float>(i) * 1.1f;
        float ox = std::sin(phase * 1.3f) * 0.17f;
        float oz = std::cos(phase * 1.1f) * 0.17f;
        float h = 0.42f + 0.24f * (0.5f + 0.5f * std::sin(phase * 2.1f));
        float r = 0.13f + (i % 2) * 0.05f;
        glColor4f(1.0f, 0.45f + (i % 3) * 0.15f, 0.08f, 0.72f);
        glPushMatrix();
        glTranslatef(fx + ox, 0.60f, fz + oz);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        glutSolidCone(r, h, 8, 2);
        glPopMatrix();
    }
    // Animated indoor living salon fireplace flames at (-8.52, 0.96, -0.6)
    for (int i = 0; i < 5; ++i) {
        float phase = t * 6.0f + static_cast<float>(i) * 1.2f;
        float oz = -0.6f + std::sin(phase * 1.4f) * 0.36f;
        float h = 0.30f + 0.14f * (0.5f + 0.5f * std::sin(phase * 2.4f));
        glColor4f(1.0f, 0.50f, 0.10f, 0.76f);
        glPushMatrix();
        glTranslatef(-8.46f, 0.92f, oz);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        glutSolidCone(0.09f, h, 8, 2);
        glPopMatrix();
    }

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

}  // namespace

void drawVillaOpaque(const RenderContext& ctx) {
    drawInteriors(ctx);
    drawVillaShellOpaque(ctx);
}

void drawVillaShadowCasters(const RenderContext& ctx) {
    drawVillaShellOpaque(ctx);
}

void drawVillaTransparent(const RenderContext& ctx) {
    if (ctx.shadowPass) return;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    // Glazing on the new west guest wing and pool-facing balcony.
    drawGlassPaneTransparent(ctx, -14.55f, 2.55f, 4.80f, 8.20f, 2.72f);
    drawGlassPaneTransparent(ctx, -14.55f, 2.55f, -5.88f, 8.20f, 2.72f);
    drawGlassPaneTransparent(ctx, -19.22f, 2.55f, -0.55f, 9.80f, 2.72f, true);
    drawGlassPaneTransparent(ctx, -14.55f, 5.92f, 4.80f, 8.15f, 2.38f);
    drawGlassPaneTransparent(ctx, -14.55f, 5.92f, -5.88f, 8.15f, 2.38f);
    drawGlassPaneTransparent(ctx, -19.22f, 5.92f, -0.55f, 9.80f, 2.38f, true);
    drawGlassPaneTransparent(ctx, -14.55f, 5.02f, 6.48f, 9.45f, 0.76f);
    drawGlassPaneTransparent(ctx, -14.55f, 7.99f, 5.02f, 9.75f, 0.82f);
    drawGlassPaneTransparent(ctx, -14.55f, 7.99f, -6.10f, 9.75f, 0.82f);
    drawGlassPaneTransparent(ctx, -19.48f, 7.99f, -0.55f, 11.0f, 0.82f, true);

    // Level 1 & Level 2 Villa Glazing
    drawGlassPaneTransparent(ctx, -5.45f, 2.42f, 4.96f, 5.50f, 3.04f);
    drawGlassPaneTransparent(ctx, 5.60f, 2.42f, 4.96f, 5.20f, 3.04f);
    drawGlassPaneTransparent(ctx, -5.35f, 5.90f, 4.81f, 5.30f, 2.34f);
    drawGlassPaneTransparent(ctx, 5.50f, 5.90f, 4.81f, 5.10f, 2.34f);
    drawGlassPaneTransparent(ctx, 0.0f, 2.42f, -4.96f, 14.1f, 3.04f);
    drawGlassPaneTransparent(ctx, -5.00f, 5.90f, -4.81f, 5.30f, 2.34f);
    drawGlassPaneTransparent(ctx, 5.00f, 5.90f, -4.81f, 5.30f, 2.34f);
    drawGlassPaneTransparent(ctx, -9.46f, 2.42f, 0.0f, 4.85f, 3.04f, true);

    // Level 3 Penthouse Panoramic Glass
    drawGlassPaneTransparent(ctx, 0.0f, 9.02f, 4.00f, 13.8f, 2.86f);
    drawGlassPaneTransparent(ctx, 0.0f, 9.02f, -4.00f, 13.8f, 2.86f);
    drawGlassPaneTransparent(ctx, -7.60f, 9.02f, 0.0f, 7.0f, 2.86f, true);
    drawGlassPaneTransparent(ctx, 7.60f, 9.02f, 0.0f, 7.0f, 2.86f, true);

    // Level 2 & Level 3 Glass Balustrades
    drawGlassPaneTransparent(ctx, -5.95f, 4.70f, 6.72f, 7.05f, 0.72f);
    drawGlassPaneTransparent(ctx, 6.05f, 4.70f, 6.72f, 7.05f, 0.72f);
    drawGlassPaneTransparent(ctx, 0.0f, 7.90f, 5.22f, 19.2f, 0.68f);
    drawGlassPaneTransparent(ctx, 0.0f, 7.90f, -5.22f, 19.2f, 0.68f);
    drawGlassPaneTransparent(ctx, -9.70f, 7.90f, 0.0f, 10.2f, 0.68f, true);
    drawGlassPaneTransparent(ctx, 9.70f, 7.90f, 0.0f, 10.2f, 0.68f, true);

    // Arched entry transom fan glass
    setMaterial(ctx, 0.22f, 0.46f, 0.62f, 120.0f, 0.0f, 0.0f, 0.0f, 0.26f);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 0, 1);
    glVertex3f(0.35f, 5.45f, 5.24f);
    for (int i = 0; i <= 32; ++i) {
        float a = PI * static_cast<float>(i) / 32.0f;
        glVertex3f(0.35f + 1.84f * std::cos(a), 5.45f + 1.84f * std::sin(a), 5.24f);
    }
    glEnd();

    // 4th-Tier Belvedere Observatory Glazing
    drawGlassPaneTransparent(ctx, 0.0f, 12.16f, 2.55f, 8.5f, 1.96f);
    drawGlassPaneTransparent(ctx, 0.0f, 12.16f, -2.55f, 8.5f, 1.96f);
    drawGlassPaneTransparent(ctx, -4.65f, 12.16f, 0.0f, 4.3f, 1.96f, true);
    drawGlassPaneTransparent(ctx, 4.65f, 12.16f, 0.0f, 4.3f, 1.96f, true);

    // Far-West Wellness Spa Pavilion Glazing, Balustrades & Indoor Plunge Pool Water
    drawGlassPaneTransparent(ctx, -24.65f, 2.55f, 4.68f, 9.0f, 2.72f);
    drawGlassPaneTransparent(ctx, -24.65f, 2.55f, -5.76f, 9.0f, 2.72f);
    drawGlassPaneTransparent(ctx, -29.60f, 2.55f, -0.55f, 9.6f, 2.72f, true);
    drawGlassPaneTransparent(ctx, -24.65f, 4.92f, 4.82f, 10.0f, 0.68f);
    drawGlassPaneTransparent(ctx, -24.65f, 4.92f, -5.90f, 10.0f, 0.68f);
    drawGlassPaneTransparent(ctx, -29.75f, 4.92f, -0.55f, 10.5f, 0.68f, true);
    quad(ctx, {-27.6f, 0.78f, 2.4f}, {-21.7f, 0.78f, 2.4f},
         {-21.7f, 0.78f, -3.5f}, {-27.6f, 0.78f, -3.5f},
         0, 1, 0, 0.14f, 0.64f, 0.78f, 118.0f, 0.68f);

    // Helipad VIP Observation Lounge Glass
    drawGlassPaneTransparent(ctx, 24.0f, 5.85f, 3.2f, 4.8f, 2.40f);
    drawGlassPaneTransparent(ctx, 21.6f, 5.85f, -0.2f, 6.4f, 2.40f, true);

    // East Tennis Clubhouse Pavilion Glass
    drawGlassPaneTransparent(ctx, 30.7f, 2.15f, -1.5f, 5.1f, 2.8f);
    drawGlassPaneTransparent(ctx, 30.7f, 2.15f, -7.1f, 5.1f, 2.8f);
    drawGlassPaneTransparent(ctx, 33.5f, 2.15f, -4.3f, 5.1f, 2.8f, true);

    // Supercar windshields & rear fastback glass (for all THREE supercars!)
    for (float sx : {12.2f, 17.4f, 22.6f}) {
        quad(ctx, {sx - 0.73f, 1.01f, 2.43f}, {sx + 0.73f, 1.01f, 2.43f},
             {sx + 0.67f, 1.40f, 1.80f}, {sx - 0.67f, 1.40f, 1.80f},
             0, 0.72f, 0.70f, 0.16f, 0.34f, 0.48f, 120.0f, 0.58f);
        quad(ctx, {sx - 0.67f, 1.40f, 0.42f}, {sx + 0.67f, 1.40f, 0.42f},
             {sx + 0.73f, 0.99f, -0.32f}, {sx - 0.73f, 0.99f, -0.32f},
             0, 0.72f, -0.70f, 0.14f, 0.30f, 0.44f, 115.0f, 0.58f);
    }

    // Helicopter panoramic bubble cockpit canopy (matching 1.24x scale at x = 15.6)
    glPushMatrix();
    glTranslatef(15.6f, 4.74f, 0.2f);
    glRotatef(-28.0f, 0.0f, 1.0f, 0.0f);
    glScalef(1.24f, 1.24f, 1.24f);
    glTranslatef(0.0f, 1.18f, 1.25f);
    glScalef(0.84f, 0.62f, 1.05f);
    setMaterial(ctx, 0.18f, 0.42f, 0.58f, 125.0f, 0.0f, 0.0f, 0.0f, 0.52f);
    glutSolidSphere(1.0, 16, 12);
    glPopMatrix();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    drawFirePitFlames(ctx);
}

}  // namespace aurelia
