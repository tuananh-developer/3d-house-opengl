#include "math_types.hpp"
#include "scene_env.hpp"
#include "scene_villa.hpp"
#include "textures.hpp"

#include <GL/glut.h>
#include <GL/glu.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace {

using namespace aurelia;

// Smooth damped camera state
float camYaw = 35.0f, camPitch = 21.0f, camDist = 46.0f;
float targetX = 0.0f, targetY = 3.6f, targetZ = 1.8f;

float goalYaw = 35.0f, goalPitch = 21.0f, goalDist = 46.0f;
float goalTargetX = 0.0f, goalTargetY = 3.6f, goalTargetZ = 1.8f;

int mouseX = 0, mouseY = 0;
bool orbiting = false;
bool panning = false;

RenderContext gCtx;
bool cinematicTour = false;
bool paused = false;
bool showHud = true;
bool shadowsEnabled = true;

int lastTickMs = 0;
float animTime = 0.0f;
int windowW = 1440, windowH = 960;

struct CameraShot {
    const char* title;
    float yaw;
    float pitch;
    float distance;
    float targetX;
    float targetY;
    float targetZ;
    LightingMode lighting;
};

// A directed architectural film sequence: each shot has a distinct subject,
// and the final shot returns to the estate in its blue-hour lighting.
constexpr CameraShot kCinematicShots[] = {
    {"THE ESTATE",       35.0f, 21.0f, 46.0f,  0.00f, 3.60f,  1.80f, LightingMode::Daylight},
    {"GRAND ARRIVAL",     2.0f, 13.0f, 24.5f,  0.35f, 4.20f,  3.20f, LightingMode::Daylight},
    {"INFINITY POOL",   -34.0f, 19.0f, 23.0f, -11.50f, 1.40f, 10.50f, LightingMode::Sunset},
    {"GRAND ATRIUM",    -16.0f, 11.0f, 14.5f,  -4.20f, 2.40f,  1.80f, LightingMode::Sunset},
    {"MOTOR GALLERY",    48.0f, 22.0f, 22.0f,  13.80f, 3.80f,  0.80f, LightingMode::Sunset},
    {"AERIAL MASTERPLAN",28.0f, 48.0f, 56.0f,   0.00f, 2.00f,  1.00f, LightingMode::Evening},
    {"REAR LOGGIA",     152.0f, 19.0f, 27.0f,   0.00f, 2.60f, -7.50f, LightingMode::Evening},
    {"BLUE-HOUR FINALE", 35.0f, 21.0f, 46.0f,   0.00f, 3.60f,  1.80f, LightingMode::Evening}
};
constexpr int kCinematicShotCount =
    static_cast<int>(sizeof(kCinematicShots) / sizeof(kCinematicShots[0]));
constexpr float kTourSegmentDuration = 4.8f;
constexpr float kTourTravelDuration = 3.45f;
float cinematicElapsed = 0.0f;
int activeTourShot = 0;
int displayedTourShot = 0;

void applyCameraShot(const CameraShot& shot) {
    goalYaw = shot.yaw;
    goalPitch = shot.pitch;
    goalDist = shot.distance;
    goalTargetX = shot.targetX;
    goalTargetY = shot.targetY;
    goalTargetZ = shot.targetZ;
}

struct SunConfig {
    float pos[4];
    float keyDiffuse[4];
    float fillDiffuse[4];
    float ambient[4];
    float fogColor[4];
    float fogDensity;
    float shadowAlpha;
};

SunConfig getSunConfig(LightingMode mode, float timeSec) {
    SunConfig cfg{};
    if (mode == LightingMode::Daylight) {
        cfg.pos[0] = -18.0f; cfg.pos[1] = 28.0f; cfg.pos[2] = 18.0f; cfg.pos[3] = 0.0f;
        cfg.keyDiffuse[0] = 1.00f; cfg.keyDiffuse[1] = 0.96f; cfg.keyDiffuse[2] = 0.88f; cfg.keyDiffuse[3] = 1.0f;
        cfg.fillDiffuse[0] = 0.30f; cfg.fillDiffuse[1] = 0.42f; cfg.fillDiffuse[2] = 0.62f; cfg.fillDiffuse[3] = 1.0f;
        cfg.ambient[0] = 0.56f; cfg.ambient[1] = 0.59f; cfg.ambient[2] = 0.65f; cfg.ambient[3] = 1.0f;
        cfg.fogColor[0] = 0.72f; cfg.fogColor[1] = 0.83f; cfg.fogColor[2] = 0.90f; cfg.fogColor[3] = 1.0f;
        cfg.fogDensity = 0.0052f;
        cfg.shadowAlpha = 0.28f;
    } else if (mode == LightingMode::Sunset) {
        cfg.pos[0] = -26.0f; cfg.pos[1] = 11.5f; cfg.pos[2] = 14.0f; cfg.pos[3] = 0.0f;
        cfg.keyDiffuse[0] = 1.00f; cfg.keyDiffuse[1] = 0.58f; cfg.keyDiffuse[2] = 0.30f; cfg.keyDiffuse[3] = 1.0f;
        cfg.fillDiffuse[0] = 0.34f; cfg.fillDiffuse[1] = 0.24f; cfg.fillDiffuse[2] = 0.44f; cfg.fillDiffuse[3] = 1.0f;
        cfg.ambient[0] = 0.38f; cfg.ambient[1] = 0.30f; cfg.ambient[2] = 0.36f; cfg.ambient[3] = 1.0f;
        cfg.fogColor[0] = 0.78f; cfg.fogColor[1] = 0.46f; cfg.fogColor[2] = 0.38f; cfg.fogColor[3] = 1.0f;
        cfg.fogDensity = 0.0068f;
        cfg.shadowAlpha = 0.32f;
    } else {
        // Starlit evening moonlight + warm architectural lights
        float shimmer = 0.92f + 0.08f * std::sin(timeSec * 4.0f);
        (void)shimmer;
        cfg.pos[0] = 16.0f; cfg.pos[1] = 24.0f; cfg.pos[2] = 14.0f; cfg.pos[3] = 0.0f;
        cfg.keyDiffuse[0] = 0.36f; cfg.keyDiffuse[1] = 0.46f; cfg.keyDiffuse[2] = 0.72f; cfg.keyDiffuse[3] = 1.0f;
        cfg.fillDiffuse[0] = 0.14f; cfg.fillDiffuse[1] = 0.20f; cfg.fillDiffuse[2] = 0.36f; cfg.fillDiffuse[3] = 1.0f;
        cfg.ambient[0] = 0.16f; cfg.ambient[1] = 0.19f; cfg.ambient[2] = 0.28f; cfg.ambient[3] = 1.0f;
        cfg.fogColor[0] = 0.04f; cfg.fogColor[1] = 0.06f; cfg.fogColor[2] = 0.13f; cfg.fogColor[3] = 1.0f;
        cfg.fogDensity = 0.0072f;
        cfg.shadowAlpha = 0.16f;
    }
    return cfg;
}

void setupLighting(const SunConfig& cfg) {
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, cfg.ambient);

    // Light 0: Sun / Moon directional key light
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, cfg.keyDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, cfg.keyDiffuse);
    glLightfv(GL_LIGHT0, GL_POSITION, cfg.pos);

    // Light 1: Sky / Horizon fill light
    GLfloat fillPos[] = {14.0f, 12.0f, -14.0f, 0.0f};
    glEnable(GL_LIGHT1);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, cfg.fillDiffuse);
    glLightfv(GL_LIGHT1, GL_POSITION, fillPos);

    // Light 2: Warm interior chandelier & entry portico glow
    const float warm = gCtx.warmLightStrength();
    GLfloat warmPos[] = {0.35f, 4.4f, 3.2f, 1.0f};
    GLfloat warmDiff[] = {1.0f * warm, 0.66f * warm, 0.30f * warm, 1.0f};
    glEnable(GL_LIGHT2);
    glLightfv(GL_LIGHT2, GL_DIFFUSE, warmDiff);
    glLightfv(GL_LIGHT2, GL_POSITION, warmPos);
    glLightf(GL_LIGHT2, GL_CONSTANT_ATTENUATION, 0.8f);
    glLightf(GL_LIGHT2, GL_LINEAR_ATTENUATION, 0.055f);
    glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, 0.006f);

    // Light 3: Rear fire-pit flickering warm accent
    float flicker = 0.88f + 0.12f * std::sin(gCtx.timeSec * 8.5f);
    float fireStr = (0.35f + 0.65f * warm) * flicker;
    GLfloat firePos[] = {5.2f, 1.3f, -9.4f, 1.0f};
    GLfloat fireDiff[] = {1.0f * fireStr, 0.48f * fireStr, 0.16f * fireStr, 1.0f};
    glEnable(GL_LIGHT3);
    glLightfv(GL_LIGHT3, GL_DIFFUSE, fireDiff);
    glLightfv(GL_LIGHT3, GL_POSITION, firePos);
    glLightf(GL_LIGHT3, GL_CONSTANT_ATTENUATION, 0.9f);
    glLightf(GL_LIGHT3, GL_LINEAR_ATTENUATION, 0.09f);
    glLightf(GL_LIGHT3, GL_QUADRATIC_ATTENUATION, 0.014f);

    // Atmospheric distance fog blending distant hills into sky
    if (!gCtx.wireframe) {
        glEnable(GL_FOG);
        glFogi(GL_FOG_MODE, GL_EXP2);
        glFogfv(GL_FOG_COLOR, cfg.fogColor);
        glFogf(GL_FOG_DENSITY, cfg.fogDensity);
        glHint(GL_FOG_HINT, GL_NICEST);
    } else {
        glDisable(GL_FOG);
    }
}

void buildShadowMatrix(float mat[16], const float plane[4], const float lightPos[4]) {
    const float dot = plane[0] * lightPos[0] + plane[1] * lightPos[1]
                    + plane[2] * lightPos[2] + plane[3] * lightPos[3];
    for (int col = 0; col < 4; ++col) {
        for (int row = 0; row < 4; ++row) {
            mat[col * 4 + row] = -lightPos[row] * plane[col];
            if (col == row) mat[col * 4 + row] += dot;
        }
    }
}

void drawProjectedShadows(const SunConfig& cfg) {
    if (!shadowsEnabled || gCtx.wireframe || cfg.shadowAlpha <= 0.01f) return;

    // Ground shadow plane just above the driveway (y = 0.038) to avoid z-fighting
    const float groundPlane[4] = {0.0f, 1.0f, 0.0f, -0.038f};
    // Convert directional vector into a distant point source for clean finite projection
    const float farLight[4] = {cfg.pos[0] * 3.0f, std::max(14.0f, cfg.pos[1] * 3.0f), cfg.pos[2] * 3.0f, 1.0f};
    float shadowMat[16];
    buildShadowMatrix(shadowMat, groundPlane, farLight);

    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    // Stencil ensures overlapping projected geometry never double-darkens
    glEnable(GL_STENCIL_TEST);
    glStencilFunc(GL_EQUAL, 0, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_INCR);

    glPushMatrix();
    glMultMatrixf(shadowMat);

    RenderContext shadowCtx = gCtx;
    shadowCtx.shadowPass = true;
    shadowCtx.texturesEnabled = false;
    glColor4f(0.04f, 0.06f, 0.12f, cfg.shadowAlpha);

    drawEnvironmentShadowCasters(shadowCtx);
    drawVillaShadowCasters(shadowCtx);

    glPopMatrix();

    glDisable(GL_STENCIL_TEST);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

void drawBitmapText(float x, float y, void* font, const char* text) {
    glRasterPos2f(x, y);
    for (const char* p = text; *p; ++p) {
        glutBitmapCharacter(font, *p);
    }
}

void drawHud() {
    if (!showHud) return;

    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, 1280.0, 0.0, 850.0);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    // Keep the editorial overlay aligned at any window size.
    glScalef(static_cast<float>(windowW) / 1280.0f,
             static_cast<float>(windowH) / 850.0f, 1.0f);

    // Sleek translucent top header pill
    glColor4f(0.04f, 0.06f, 0.11f, 0.62f);
    glBegin(GL_QUADS);
    glVertex2f(18, 772); glVertex2f(640, 772);
    glVertex2f(640, 834); glVertex2f(18, 834);
    glEnd();
    glColor4f(0.92f, 0.78f, 0.48f, 0.55f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    glVertex2f(18, 772); glVertex2f(640, 772);
    glEnd();

    const char* modeLabel = "DAYLIGHT";
    if (gCtx.mode == LightingMode::Sunset) modeLabel = "GOLDEN HOUR SUNSET";
    else if (gCtx.mode == LightingMode::Evening) modeLabel = "STARLIT EVENING";

    char header[160];
    std::snprintf(header, sizeof(header), "AURELIA  //  PRIVATE ESTATE   |   %s%s",
                  modeLabel, cinematicTour ? "   [CINEMATIC TOUR]" : "");
    glColor3f(0.98f, 0.93f, 0.82f);
    drawBitmapText(32, 810, GLUT_BITMAP_HELVETICA_18, header);

    glColor3f(0.76f, 0.82f, 0.90f);
    drawBitmapText(32, 784, GLUT_BITMAP_8_BY_13,
                   "1-7: CAMERAS   C: TOUR   D: SKY MODE   SPACE: PAUSE   T: TEXTURES   H: HUD");

    // Subtle bottom controls bar
    glColor4f(0.04f, 0.06f, 0.11f, 0.52f);
    glBegin(GL_QUADS);
    glVertex2f(18, 16); glVertex2f(770, 16);
    glVertex2f(770, 44); glVertex2f(18, 44);
    glEnd();
    glColor3f(0.84f, 0.87f, 0.92f);
    drawBitmapText(30, 25, GLUT_BITMAP_8_BY_13,
                   "LEFT DRAG: ORBIT   RIGHT DRAG / ARROWS: PAN   WHEEL: ZOOM   V: WIREFRAME   R: RESET   Q: QUIT");

    if (cinematicTour) {
        // Director's slate: current chapter, shot number and tour progress.
        glColor4f(0.035f, 0.055f, 0.095f, 0.78f);
        glBegin(GL_QUADS);
        glVertex2f(372, 56); glVertex2f(908, 56);
        glVertex2f(908, 132); glVertex2f(372, 132);
        glEnd();

        char shotLabel[96];
        std::snprintf(shotLabel, sizeof(shotLabel), "AURELIA FILM  /  SHOT %02d OF %02d",
                      std::min(displayedTourShot + 1, kCinematicShotCount), kCinematicShotCount);
        glColor3f(0.78f, 0.83f, 0.90f);
        drawBitmapText(394, 111, GLUT_BITMAP_8_BY_13, shotLabel);
        glColor3f(0.98f, 0.83f, 0.56f);
        drawBitmapText(394, 87, GLUT_BITMAP_HELVETICA_18,
                       kCinematicShots[std::clamp(displayedTourShot, 0, kCinematicShotCount - 1)].title);

        const float progress = clamp01(cinematicElapsed /
            (kTourSegmentDuration * static_cast<float>(kCinematicShotCount - 1)));
        glColor4f(0.22f, 0.27f, 0.34f, 0.95f);
        glBegin(GL_QUADS);
        glVertex2f(394, 68); glVertex2f(886, 68);
        glVertex2f(886, 72); glVertex2f(394, 72);
        glEnd();
        glColor3f(0.88f, 0.68f, 0.36f);
        glBegin(GL_QUADS);
        glVertex2f(394, 68); glVertex2f(394 + 492.0f * progress, 68);
        glVertex2f(394 + 492.0f * progress, 72); glVertex2f(394, 72);
        glEnd();
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

void setCameraPreset(int id) {
    cinematicTour = false;
    switch (id) {
        case 1:  // Hero 3/4 Billionaire Estate View
            goalYaw = 35.0f; goalPitch = 21.0f; goalDist = 46.0f;
            goalTargetX = 0.0f; goalTargetY = 3.6f; goalTargetZ = 1.8f;
            break;
        case 2:  // Infinity Pool, Cabana & Fire-Bowls
            goalYaw = -34.0f; goalPitch = 19.0f; goalDist = 23.0f;
            goalTargetX = -11.5f; goalTargetY = 1.4f; goalTargetZ = 10.5f;
            break;
        case 3:  // Grand 3-Storey Atrium & Ceremonial Bridge
            goalYaw = 2.0f; goalPitch = 13.0f; goalDist = 24.5f;
            goalTargetX = 0.35f; goalTargetY = 4.2f; goalTargetZ = 3.2f;
            break;
        case 4:  // Helipad & 2-Car Supercar Gallery
            goalYaw = 48.0f; goalPitch = 22.0f; goalDist = 22.0f;
            goalTargetX = 13.8f; goalTargetY = 3.8f; goalTargetZ = 0.8f;
            break;
        case 5:  // Aerial Bird's-Eye Estate Overview
            goalYaw = 28.0f; goalPitch = 48.0f; goalDist = 56.0f;
            goalTargetX = 0.0f; goalTargetY = 2.0f; goalTargetZ = 1.0f;
            break;
        case 6:  // Rear Loggia & Sunken Fire-Pit Lounge
            goalYaw = 152.0f; goalPitch = 19.0f; goalDist = 27.0f;
            goalTargetX = 0.0f; goalTargetY = 2.6f; goalTargetZ = -7.5f;
            break;
        case 7:  // Close-Up Inside Living Salon, Piano & Foyer
            goalYaw = -16.0f; goalPitch = 11.0f; goalDist = 14.5f;
            goalTargetX = -4.2f; goalTargetY = 2.4f; goalTargetZ = 1.8f;
            break;
        default:
            break;
    }
}

void updateIdle() {
    const int now = glutGet(GLUT_ELAPSED_TIME);
    if (lastTickMs == 0) lastTickMs = now;
    const float dt = std::clamp(static_cast<float>(now - lastTickMs) * 0.001f, 0.0f, 0.05f);
    lastTickMs = now;

    if (!paused) {
        animTime += dt;
        gCtx.timeSec = animTime;
    }

    if (cinematicTour && !paused) {
        cinematicElapsed += dt;
        const int segment = static_cast<int>(cinematicElapsed / kTourSegmentDuration);

        if (segment >= kCinematicShotCount - 1) {
            // Land precisely on the final hero composition before ending.
            activeTourShot = kCinematicShotCount - 1;
            displayedTourShot = activeTourShot;
            applyCameraShot(kCinematicShots[activeTourShot]);
            cinematicTour = false;
        } else {
            const float segmentTime = cinematicElapsed -
                static_cast<float>(segment) * kTourSegmentDuration;
            const float travel = smoothstep(clamp01(segmentTime / kTourTravelDuration));
            displayedTourShot = (travel < 0.55f) ? segment : segment + 1;
            const CameraShot& from = kCinematicShots[segment];
            const CameraShot& to = kCinematicShots[segment + 1];

            if (activeTourShot != segment) {
                activeTourShot = segment;
                gCtx.mode = from.lighting;
            }

            // Ease into each composition, then hold it long enough to read.
            goalYaw = lerp(from.yaw, to.yaw, travel);
            goalPitch = lerp(from.pitch, to.pitch, travel);
            goalDist = lerp(from.distance, to.distance, travel);
            goalTargetX = lerp(from.targetX, to.targetX, travel);
            goalTargetY = lerp(from.targetY, to.targetY, travel);
            goalTargetZ = lerp(from.targetZ, to.targetZ, travel);
        }
    }

    // Exponential smoothing for silky camera interpolation
    const float k = 1.0f - std::exp(-dt * 9.5f);
    camYaw = lerp(camYaw, goalYaw, k);
    camPitch = lerp(camPitch, goalPitch, k);
    camDist = lerp(camDist, goalDist, k);
    targetX = lerp(targetX, goalTargetX, k);
    targetY = lerp(targetY, goalTargetY, k);
    targetZ = lerp(targetZ, goalTargetZ, k);

    glutPostRedisplay();
}

void display() {
    if (gCtx.mode == LightingMode::Evening) glClearColor(0.015f, 0.025f, 0.07f, 1.0f);
    else if (gCtx.mode == LightingMode::Sunset) glClearColor(0.45f, 0.25f, 0.28f, 1.0f);
    else glClearColor(0.42f, 0.64f, 0.84f, 1.0f);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    if (!gCtx.wireframe) drawSkyAndBackdrop(gCtx);
    glClear(GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    const float ya = camYaw * PI / 180.0f;
    const float pi = camPitch * PI / 180.0f;
    const float cx = targetX + camDist * std::cos(pi) * std::sin(ya);
    const float cy = targetY + camDist * std::sin(pi);
    const float cz = targetZ + camDist * std::cos(pi) * std::cos(ya);
    gluLookAt(cx, cy, cz, targetX, targetY, targetZ, 0.0f, 1.0f, 0.0f);

    const SunConfig sun = getSunConfig(gCtx.mode, gCtx.timeSec);
    setupLighting(sun);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glDisable(GL_CULL_FACE);

    glPolygonMode(GL_FRONT_AND_BACK, gCtx.wireframe ? GL_LINE : GL_FILL);

    // 1. Opaque world, interiors, villa walls, trees & cars
    drawEnvironmentOpaque(gCtx);
    drawVillaOpaque(gCtx);

    // 2. Real-time planar ground shadows (with stencil pass)
    drawProjectedShadows(sun);

    // 3. Semi-transparent water, waterfall, architectural glass, flames & glows
    drawEnvironmentTransparent(gCtx);
    drawVillaTransparent(gCtx);

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    drawHud();
    glutSwapBuffers();
}

void reshape(int w, int h) {
    windowW = std::max(1, w);
    windowH = std::max(1, h);
    glViewport(0, 0, windowW, windowH);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, static_cast<double>(windowW) / windowH, 0.1, 240.0);
    glMatrixMode(GL_MODELVIEW);
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        orbiting = (state == GLUT_DOWN);
        if (orbiting) cinematicTour = false;
        mouseX = x;
        mouseY = y;
    } else if (button == GLUT_RIGHT_BUTTON || button == GLUT_MIDDLE_BUTTON) {
        panning = (state == GLUT_DOWN);
        if (panning) cinematicTour = false;
        mouseX = x;
        mouseY = y;
    } else if (button == 3 && state == GLUT_DOWN) {
        goalDist = std::max(11.0f, goalDist - 1.8f);
    } else if (button == 4 && state == GLUT_DOWN) {
        goalDist = std::min(78.0f, goalDist + 1.8f);
    }
}

void motion(int x, int y) {
    const float dx = static_cast<float>(x - mouseX);
    const float dy = static_cast<float>(y - mouseY);
    mouseX = x;
    mouseY = y;

    if (orbiting) {
        goalYaw += dx * 0.40f;
        goalPitch = std::clamp(goalPitch + dy * 0.30f, 5.0f, 75.0f);
    } else if (panning) {
        const float ya = camYaw * PI / 180.0f;
        const float rightX = std::cos(ya);
        const float rightZ = -std::sin(ya);
        const float fwdX = std::sin(ya);
        const float fwdZ = std::cos(ya);
        const float panScale = camDist * 0.0014f;
        goalTargetX = std::clamp(goalTargetX - (rightX * dx + fwdX * dy) * panScale, -22.0f, 22.0f);
        goalTargetZ = std::clamp(goalTargetZ - (rightZ * dx + fwdZ * dy) * panScale, -22.0f, 22.0f);
    }
}

void keyboard(unsigned char key, int, int) {
    if (key == 27 || key == 'q' || key == 'Q') std::exit(0);
    if (key == 'd' || key == 'D') {
        int next = (static_cast<int>(gCtx.mode) + 1) % 3;
        gCtx.mode = static_cast<LightingMode>(next);
    }
    if (key == 'v' || key == 'V') gCtx.wireframe = !gCtx.wireframe;
    if (key == 't' || key == 'T') gCtx.texturesEnabled = !gCtx.texturesEnabled;
    if (key == 'c' || key == 'C') {
        cinematicTour = !cinematicTour;
        if (cinematicTour) {
            cinematicElapsed = 0.0f;
            activeTourShot = 0;
            displayedTourShot = 0;
            gCtx.mode = kCinematicShots[0].lighting;
            applyCameraShot(kCinematicShots[0]);
        }
    }
    if (key == 'h' || key == 'H') showHud = !showHud;
    if (key == ' ') paused = !paused;
    if (key == 'r' || key == 'R') setCameraPreset(1);
    if (key >= '1' && key <= '7') setCameraPreset(key - '0');
}

void specialKeys(int key, int, int) {
    cinematicTour = false;
    const float ya = camYaw * PI / 180.0f;
    const float rightX = std::cos(ya), rightZ = -std::sin(ya);
    const float fwdX = -std::sin(ya), fwdZ = -std::cos(ya);
    const float step = 1.2f;
    if (key == GLUT_KEY_LEFT) {
        goalTargetX = std::clamp(goalTargetX - rightX * step, -22.0f, 22.0f);
        goalTargetZ = std::clamp(goalTargetZ - rightZ * step, -22.0f, 22.0f);
    } else if (key == GLUT_KEY_RIGHT) {
        goalTargetX = std::clamp(goalTargetX + rightX * step, -22.0f, 22.0f);
        goalTargetZ = std::clamp(goalTargetZ + rightZ * step, -22.0f, 22.0f);
    } else if (key == GLUT_KEY_UP) {
        goalTargetX = std::clamp(goalTargetX + fwdX * step, -22.0f, 22.0f);
        goalTargetZ = std::clamp(goalTargetZ + fwdZ * step, -22.0f, 22.0f);
    } else if (key == GLUT_KEY_DOWN) {
        goalTargetX = std::clamp(goalTargetX - fwdX * step, -22.0f, 22.0f);
        goalTargetZ = std::clamp(goalTargetZ - fwdZ * step, -22.0f, 22.0f);
    }
}

}  // namespace

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | GLUT_STENCIL);
    glutInitWindowSize(windowW, windowH);
    glutInitWindowPosition(60, 35);
    glutCreateWindow("AURELIA | Luxury Private Estate - Architectural Visualization");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    initTextures();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutIdleFunc(updateIdle);

    glutMainLoop();
    return 0;
}
