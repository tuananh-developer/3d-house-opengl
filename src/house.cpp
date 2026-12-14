#include "house/scene.hpp"
#include "house/render_utils.hpp"

#include <GL/freeglut.h>

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <iterator>
#include <utility>

namespace house {
namespace {
constexpr float kPi = 3.14159265358979323846F;
constexpr float kFront = -3.18F;

struct Color {
    float r;
    float g;
    float b;
};

// Central palette: warm exterior, walnut/oak, charcoal, sage and calm interiors.
constexpr Color kIvory{0.847F, 0.816F, 0.761F};
constexpr Color kWarmGreige{0.718F, 0.667F, 0.592F};
constexpr Color kSandstone{0.533F, 0.482F, 0.416F};
constexpr Color kTaupe{0.435F, 0.404F, 0.365F};
constexpr Color kDarkRecess{0.33F, 0.30F, 0.26F};
constexpr Color kWalnut{0.416F, 0.251F, 0.157F};
constexpr Color kNaturalOak{0.608F, 0.416F, 0.263F};
constexpr Color kDarkWood{0.28F, 0.16F, 0.09F};
constexpr Color kCharcoal{0.145F, 0.157F, 0.165F};
constexpr Color kMatteBlack{0.07F, 0.075F, 0.08F};
constexpr Color kBronze{0.655F, 0.482F, 0.271F};
constexpr Color kGlass{0.259F, 0.38F, 0.416F};
constexpr Color kOlive{0.345F, 0.451F, 0.29F};
constexpr Color kDeepGreen{0.18F, 0.29F, 0.16F};
constexpr Color kLightGreen{0.49F, 0.59F, 0.35F};
constexpr Color kInterior{0.902F, 0.875F, 0.827F};
constexpr Color kCeiling{0.941F, 0.922F, 0.886F};
constexpr Color kInteriorBeige{0.76F, 0.70F, 0.60F};
constexpr Color kInteriorTaupe{0.49F, 0.43F, 0.36F};
constexpr Color kSofaBeige{0.788F, 0.733F, 0.659F};
constexpr Color kSofaBrown{0.58F, 0.45F, 0.33F};
constexpr Color kSage{0.486F, 0.541F, 0.447F};
constexpr Color kStoneTop{0.82F, 0.79F, 0.73F};
constexpr Color kLimestone{0.745F, 0.706F, 0.639F};
constexpr Color kFloorStone{0.57F, 0.52F, 0.44F};
constexpr Color kFloorWood{0.702F, 0.545F, 0.38F};
constexpr Color kFloorWalnut{0.40F, 0.26F, 0.17F};
constexpr Color kRoof{0.245F, 0.255F, 0.255F};
constexpr Color kRoofUnderside{0.16F, 0.17F, 0.17F};
constexpr Color kChimneyStone{0.57F, 0.53F, 0.47F};

bool cutawayEnabled = false;

void applyMaterial(Color ambient, Color diffuse, Color specular,
                   float shininess, Color emission = Color{0.0F, 0.0F, 0.0F},
                   float alpha = 1.0F) {
    const GLfloat ambientValue[] = {ambient.r, ambient.g, ambient.b, alpha};
    const GLfloat diffuseValue[] = {diffuse.r, diffuse.g, diffuse.b, alpha};
    const GLfloat specularValue[] = {specular.r, specular.g, specular.b, alpha};
    const GLfloat emissionValue[] = {emission.r, emission.g, emission.b, alpha};
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambientValue);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuseValue);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specularValue);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emissionValue);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
    // Keep the material colored with lighting off; GL_COLOR_MATERIAL is scoped
    // off by drawHouse(), so this does not replace the separate ambient value.
    glColor4f(diffuse.r, diffuse.g, diffuse.b, alpha);
}

void box(float x, float y, float z, float w, float h, float d,
         Color color, float shininess = 20.0F) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(w, h, d);
    const Color ambient{color.r * 0.70F, color.g * 0.70F, color.b * 0.70F};
    const Color specular = shininess >= 60.0F
        ? Color{0.72F, 0.70F, 0.66F}
        : (shininess >= 40.0F ? Color{0.40F, 0.38F, 0.34F}
                              : (shininess >= 20.0F ? Color{0.22F, 0.20F, 0.17F}
                                                    : Color{0.08F, 0.075F, 0.065F}));
    applyMaterial(ambient, color, specular, shininess);
    glutSolidCube(1.0);
    glPopMatrix();
}

void slabWithStairOpening(float xMin, float xMax, float zMin, float zMax,
                          float y, float thickness, float holeXMin,
                          float holeXMax, float holeZMin, float holeZMax,
                          Color material);

void archGlass(float cx, float baseY, float springY, float radius, float z) {
    glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_LIGHTING_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    applyMaterial(kGlass, kGlass, Color{0.72F, 0.76F, 0.78F}, 88.0F,
                  Color{0.0F, 0.0F, 0.0F}, 0.24F);
    glBegin(GL_POLYGON);
    glNormal3f(0.0F, 0.0F, -1.0F);
    glVertex3f(cx - radius, baseY, z);
    glVertex3f(cx + radius, baseY, z);
    glVertex3f(cx + radius, springY, z);
    for (int i = 0; i <= 32; ++i) {
        const float a = kPi * static_cast<float>(i) / 32.0F;
        glVertex3f(cx + radius * std::cos(a),
                   springY + radius * std::sin(a), z);
    }
    glEnd();
    glPopAttrib();
}

void archBand(float cx, float springY, float innerRadius, float thickness,
              float frontZ, float depth, Color color) {
    const float outerRadius = innerRadius + thickness;
    applyMaterial(Color{color.r * 0.52F, color.g * 0.52F, color.b * 0.52F},
                  color, Color{0.16F, 0.15F, 0.13F}, 16.0F);
    // Front and rear annular faces are sampled from a half-circle.
    for (float z : {frontZ, frontZ + depth}) {
        glBegin(GL_QUAD_STRIP);
        glNormal3f(0.0F, 0.0F, z == frontZ ? -1.0F : 1.0F);
        for (int i = 0; i <= 40; ++i) {
            const float a = kPi * static_cast<float>(i) / 40.0F;
            glVertex3f(cx + outerRadius * std::cos(a),
                       springY + outerRadius * std::sin(a), z);
            glVertex3f(cx + innerRadius * std::cos(a),
                       springY + innerRadius * std::sin(a), z);
        }
        glEnd();
    }
    // Radial returns give the concrete arch a readable reveal in 3D.
    for (int i = 0; i < 40; ++i) {
        const float a0 = kPi * static_cast<float>(i) / 40.0F;
        const float a1 = kPi * static_cast<float>(i + 1) / 40.0F;
        glBegin(GL_QUADS);
        glNormal3f(-std::cos(a0), -std::sin(a0), 0.0F);
        glVertex3f(cx + innerRadius * std::cos(a0), springY + innerRadius * std::sin(a0), frontZ);
        glVertex3f(cx + innerRadius * std::cos(a1), springY + innerRadius * std::sin(a1), frontZ);
        glVertex3f(cx + innerRadius * std::cos(a1), springY + innerRadius * std::sin(a1), frontZ + depth);
        glVertex3f(cx + innerRadius * std::cos(a0), springY + innerRadius * std::sin(a0), frontZ + depth);
        glNormal3f(std::cos(a0), std::sin(a0), 0.0F);
        glVertex3f(cx + outerRadius * std::cos(a0), springY + outerRadius * std::sin(a0), frontZ);
        glVertex3f(cx + outerRadius * std::cos(a1), springY + outerRadius * std::sin(a1), frontZ);
        glVertex3f(cx + outerRadius * std::cos(a1), springY + outerRadius * std::sin(a1), frontZ + depth);
        glVertex3f(cx + outerRadius * std::cos(a0), springY + outerRadius * std::sin(a0), frontZ + depth);
        glEnd();
    }
    box(cx - innerRadius - thickness * 0.5F, springY * 0.5F, frontZ + depth * 0.5F,
        thickness, springY, depth, color, 16.0F);
    box(cx + innerRadius + thickness * 0.5F, springY * 0.5F, frontZ + depth * 0.5F,
        thickness, springY, depth, color, 16.0F);
}

void archMullions(float cx, float baseY, float springY, float radius, float z) {
    // Slim graphite frame inside the arched glazing.
    box(cx, baseY + (springY + radius * 0.68F - baseY) * 0.5F, z,
        0.045F, springY + radius * 0.68F - baseY, 0.045F, kCharcoal, 60.0F);
    for (float offset : {-radius * 0.48F, radius * 0.48F}) {
        const float height = std::sqrt(radius * radius - offset * offset);
        box(cx + offset, baseY + (springY + height - baseY) * 0.5F, z,
            0.04F, springY + height - baseY, 0.045F, kCharcoal, 60.0F);
    }
    box(cx, baseY + 0.90F, z, radius * 1.98F, 0.045F, 0.045F, kCharcoal, 60.0F);
    // Brass-toned threshold line.
    box(cx, baseY + 0.07F, z - 0.025F, radius * 1.92F, 0.035F, 0.04F, kBronze, 48.0F);
}

void drawEntry() {
    // Recessed portal, dark frame, fluted walnut leaf and narrow sidelight.
    box(1.16F, 1.38F, kFront - 0.18F, 1.46F, 2.76F, 0.18F, kMatteBlack, 28.0F);
    box(1.03F, 1.38F, kFront - 0.31F, 1.12F, 2.58F, 0.08F, kWalnut, 18.0F);
    for (int i = 0; i < 10; ++i) {
        const float x = 0.55F + static_cast<float>(i) * 0.105F;
        box(x, 1.39F, kFront - 0.365F, 0.028F, 2.38F, 0.025F,
            (i % 2 == 0) ? Color{0.39F, 0.23F, 0.12F} : Color{0.25F, 0.135F, 0.065F}, 24.0F);
    }
    box(1.51F, 1.35F, kFront - 0.39F, 0.035F, 0.72F, 0.035F, kBronze, 72.0F);
    box(1.86F, 1.34F, kFront - 0.33F, 0.30F, 2.52F, 0.06F, kCharcoal, 52.0F);
    box(1.86F, 1.35F, kFront - 0.375F, 0.21F, 2.38F, 0.025F, kGlass, 44.0F);
    box(1.22F, 2.84F, kFront - 0.38F, 1.62F, 0.11F, 0.28F, kSandstone, 18.0F);
}

void planter(float x, float z, float width, float floorY) {
    box(x, floorY + 0.21F, z, width, 0.42F, 0.58F, kWarmGreige, 14.0F);
    box(x, floorY + 0.42F, z, width - 0.13F, 0.12F, 0.43F, kDeepGreen, 8.0F);
    const int count = static_cast<int>(width * 2.0F);
    for (int i = 0; i < count; ++i) {
        const float lx = x - width * 0.42F + width * 0.84F * static_cast<float>(i) / static_cast<float>(count - 1);
        const float lean = (i % 2 == 0) ? -0.10F : 0.10F;
        glPushMatrix();
        glTranslatef(lx, floorY + 0.76F + static_cast<float>(i % 3) * 0.05F, z);
        glRotatef(lean * 100.0F, 0.0F, 0.0F, 1.0F);
        glScalef(0.15F, 0.34F, 0.10F);
        const Color leaf = (i % 2 == 0) ? kOlive : kLightGreen;
        applyMaterial(Color{leaf.r * 0.52F, leaf.g * 0.52F, leaf.b * 0.52F},
                      leaf, Color{0.06F, 0.08F, 0.04F}, 8.0F);
        glutSolidSphere(1.0, 10, 8);
        glPopMatrix();
    }
}

void balconyRail(float centerX, float width, float z, float y) {
    box(centerX, y + 0.62F, z, width, 0.045F, 0.045F, kCharcoal, 72.0F);
    box(centerX, y + 0.06F, z, width, 0.055F, 0.055F, kCharcoal, 72.0F);
    for (int i = 0; i <= 18; ++i) {
        const float x = centerX - width * 0.5F + width * static_cast<float>(i) / 18.0F;
        box(x, y + 0.34F, z, 0.025F, 0.58F, 0.028F, kCharcoal, 70.0F);
    }
}

void upperWindow(float x, float y, float width, float height, float z,
                 float facing = -1.0F) {
    const float frameZ = z + facing * 0.08F;
    const float frameThickness = 0.075F;
    box(x - width * 0.5F, y, frameZ, frameThickness, height + 0.12F,
        0.10F, kMatteBlack, 48.0F);
    box(x + width * 0.5F, y, frameZ, frameThickness, height + 0.12F,
        0.10F, kMatteBlack, 48.0F);
    box(x, y - height * 0.5F, frameZ, width, frameThickness, 0.10F,
        kMatteBlack, 48.0F);
    box(x, y + height * 0.5F, frameZ, width, frameThickness, 0.10F,
        kMatteBlack, 48.0F);
    for (int i = 0; i <= 3; ++i) {
        const float mullionX = x - width * 0.5F + width * static_cast<float>(i) / 3.0F;
        box(mullionX, y, z + facing * 0.13F, 0.035F, height, 0.035F, kCharcoal, 68.0F);
    }
    box(x, y, z + facing * 0.13F, width, 0.045F, 0.035F, kCharcoal, 68.0F);
}

void drawWindowPane(float x, float y, float width, float height, float z,
                    float facing = -1.0F) {
    glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_LIGHTING_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    applyMaterial(kGlass, kGlass, Color{0.72F, 0.76F, 0.78F}, 88.0F,
                  Color{0.0F, 0.0F, 0.0F}, 0.20F);
    // Frame center is z + facing*0.08 (depth 0.10) and mullions are at
    // z + facing*0.13 (depth 0.035). At 0.06 the pane sits behind their inner
    // faces while remaining inside the frame depth on either facade.
    const float paneZ = z + facing * 0.06F;
    glBegin(GL_QUADS);
    glNormal3f(0.0F, 0.0F, facing);
    glVertex3f(x - width * 0.5F, y - height * 0.5F, paneZ);
    glVertex3f(x + width * 0.5F, y - height * 0.5F, paneZ);
    glVertex3f(x + width * 0.5F, y + height * 0.5F, paneZ);
    glVertex3f(x - width * 0.5F, y + height * 0.5F, paneZ);
    glEnd();
    glPopAttrib();
}

void pergolaBeam(float x0, float y0, float z0, float x1, float y1, float z1,
                 float thickness, Color color) {
    const float dx = x1 - x0;
    const float dy = y1 - y0;
    const float dz = z1 - z0;
    const float length = std::sqrt(dx * dx + dy * dy + dz * dz);
    if (length < 1.0e-5F) {
        return;
    }
    const float axisY = -dz / length;
    const float axisZ = dy / length;
    const float axisLength = std::sqrt(axisY * axisY + axisZ * axisZ);
    const float angle = std::acos(std::clamp(dx / length, -1.0F, 1.0F)) * 180.0F / kPi;
    glPushMatrix();
    glTranslatef((x0 + x1) * 0.5F, (y0 + y1) * 0.5F, (z0 + z1) * 0.5F);
    if (axisLength > 1.0e-5F) {
        glRotatef(angle, 0.0F, axisY / axisLength, axisZ / axisLength);
    } else if (dx < 0.0F) {
        glRotatef(180.0F, 0.0F, 0.0F, 1.0F);
    }
    glScalef(length, thickness, thickness);
    applyMaterial(Color{color.r * 0.52F, color.g * 0.52F, color.b * 0.52F},
                  color, Color{0.72F, 0.70F, 0.66F}, 68.0F);
    glutSolidCube(1.0);
    glPopMatrix();
}

void roofQuad(const float (&vertices)[4][3], Color normal) {
    glBegin(GL_QUADS);
    glNormal3f(normal.r, normal.g, normal.b);
    for (const auto& vertex : vertices) {
        glVertex3f(vertex[0], vertex[1], vertex[2]);
    }
    glEnd();
}

void drawGableRoof() {
    constexpr float xLeft = -3.45F;
    constexpr float xRidge = 0.56F;
    constexpr float xRight = 4.55F;
    constexpr float yEave = 8.96F;
    constexpr float yRidge = 10.18F;
    constexpr float roofThickness = 0.22F;
    constexpr float zFront = -2.82F;
    constexpr float zBack = 3.72F;
    constexpr float gableLeft = -3.09F;
    constexpr float gableRight = 4.21F;
    constexpr float gableFront = -2.32F;
    constexpr float gableBack = 3.28F;

    const float leftSlope = (yRidge - yEave) / (xRidge - xLeft);
    const float rightSlope = (yRidge - yEave) / (xRight - xRidge);
    const float leftNormalLength = std::sqrt(1.0F + leftSlope * leftSlope);
    const float rightNormalLength = std::sqrt(1.0F + rightSlope * rightSlope);
    const Color leftNormal{-leftSlope / leftNormalLength,
                           1.0F / leftNormalLength, 0.0F};
    const Color rightNormal{rightSlope / rightNormalLength,
                            1.0F / rightNormalLength, 0.0F};
    const float leftTop[4][3] = {
        {xLeft, yEave, zFront}, {xLeft, yEave, zBack},
        {xRidge, yRidge, zBack}, {xRidge, yRidge, zFront}};
    const float rightTop[4][3] = {
        {xRidge, yRidge, zFront}, {xRidge, yRidge, zBack},
        {xRight, yEave, zBack}, {xRight, yEave, zFront}};
    const float leftBottom[4][3] = {
        {xLeft, yEave - roofThickness, zFront},
        {xRidge, yRidge - roofThickness, zFront},
        {xRidge, yRidge - roofThickness, zBack},
        {xLeft, yEave - roofThickness, zBack}};
    const float rightBottom[4][3] = {
        {xRidge, yRidge - roofThickness, zFront},
        {xRight, yEave - roofThickness, zFront},
        {xRight, yEave - roofThickness, zBack},
        {xRidge, yRidge - roofThickness, zBack}};

    applyMaterial(Color{kRoof.r * 0.62F, kRoof.g * 0.62F, kRoof.b * 0.62F},
                  kRoof, Color{0.20F, 0.20F, 0.19F}, 28.0F);
    roofQuad(leftTop, leftNormal);
    roofQuad(rightTop, rightNormal);
    applyMaterial(Color{kRoofUnderside.r * 0.62F, kRoofUnderside.g * 0.62F,
                        kRoofUnderside.b * 0.62F},
                  kRoofUnderside, Color{0.08F, 0.08F, 0.08F}, 10.0F);
    roofQuad(leftBottom, Color{leftSlope / leftNormalLength,
                              -1.0F / leftNormalLength, 0.0F});
    roofQuad(rightBottom, Color{-rightSlope / rightNormalLength,
                               -1.0F / rightNormalLength, 0.0F});

    // Fascia closes the front and rear edges and gives both roof planes depth.
    const float frontLeft[4][3] = {
        {xLeft, yEave, zFront}, {xRidge, yRidge, zFront},
        {xRidge, yRidge - roofThickness, zFront},
        {xLeft, yEave - roofThickness, zFront}};
    const float frontRight[4][3] = {
        {xRidge, yRidge, zFront}, {xRight, yEave, zFront},
        {xRight, yEave - roofThickness, zFront},
        {xRidge, yRidge - roofThickness, zFront}};
    const float backLeft[4][3] = {
        {xLeft, yEave, zBack}, {xLeft, yEave - roofThickness, zBack},
        {xRidge, yRidge - roofThickness, zBack}, {xRidge, yRidge, zBack}};
    const float backRight[4][3] = {
        {xRidge, yRidge, zBack}, {xRidge, yRidge - roofThickness, zBack},
        {xRight, yEave - roofThickness, zBack}, {xRight, yEave, zBack}};
    const float leftEave[4][3] = {
        {xLeft, yEave, zFront}, {xLeft, yEave - roofThickness, zFront},
        {xLeft, yEave - roofThickness, zBack}, {xLeft, yEave, zBack}};
    const float rightEave[4][3] = {
        {xRight, yEave, zFront}, {xRight, yEave - roofThickness, zFront},
        {xRight, yEave - roofThickness, zBack}, {xRight, yEave, zBack}};
    applyMaterial(Color{kCharcoal.r * 0.65F, kCharcoal.g * 0.65F,
                        kCharcoal.b * 0.65F},
                  kCharcoal, Color{0.24F, 0.23F, 0.21F}, 36.0F);
    roofQuad(frontLeft, Color{0.0F, 0.0F, -1.0F});
    roofQuad(frontRight, Color{0.0F, 0.0F, -1.0F});
    roofQuad(backLeft, Color{0.0F, 0.0F, 1.0F});
    roofQuad(backRight, Color{0.0F, 0.0F, 1.0F});
    roofQuad(leftEave, Color{-1.0F, 0.0F, 0.0F});
    roofQuad(rightEave, Color{1.0F, 0.0F, 0.0F});

    // Solid gable infill closes the triangular end walls above the top storey.
    applyMaterial(Color{kWarmGreige.r * 0.70F, kWarmGreige.g * 0.70F,
                        kWarmGreige.b * 0.70F},
                  kWarmGreige, Color{0.18F, 0.17F, 0.15F}, 14.0F);
    glBegin(GL_TRIANGLES);
    glNormal3f(0.0F, 0.0F, -1.0F);
    glVertex3f(gableLeft, yEave - 0.02F, gableFront);
    glVertex3f(xRidge, yRidge - 0.02F, gableFront);
    glVertex3f(gableRight, yEave - 0.02F, gableFront);
    glNormal3f(0.0F, 0.0F, 1.0F);
    glVertex3f(gableLeft, yEave - 0.02F, gableBack);
    glVertex3f(gableRight, yEave - 0.02F, gableBack);
    glVertex3f(xRidge, yRidge - 0.02F, gableBack);
    glEnd();

    // A compact ridge cap hides the meeting seam without restoring the flat roof.
    box(xRidge, yRidge + 0.035F, (zFront + zBack) * 0.5F,
        0.18F, 0.10F, zBack - zFront + 0.06F, kCharcoal, 38.0F);

    // Chimney rises through the right roof plane; its foot is buried into it.
    constexpr float chimneyX = 2.80F;
    constexpr float chimneyZ = 0.55F;
    constexpr float chimneyBase = yRidge - (yRidge - yEave) *
        ((chimneyX - xRidge) / (xRight - xRidge)) - 0.08F;
    constexpr float chimneyTop = 11.03F;
    box(chimneyX, chimneyBase + 0.10F, chimneyZ, 0.98F, 0.20F, 0.90F,
        kCharcoal, 20.0F);
    box(chimneyX, (chimneyBase + chimneyTop) * 0.5F, chimneyZ,
        0.72F, chimneyTop - chimneyBase, 0.66F, kChimneyStone, 16.0F);
    box(chimneyX, chimneyTop + 0.10F, chimneyZ, 0.90F, 0.20F, 0.84F,
        kSandstone, 18.0F);
    box(chimneyX, chimneyTop - 0.16F, chimneyZ - 0.335F,
        0.34F, 0.22F, 0.025F, kMatteBlack, 12.0F);
}

void ellipsoid(float x, float y, float z, float sx, float sy, float sz,
               Color color, float shininess = 22.0F,
               Color emission = Color{0.0F, 0.0F, 0.0F}) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);
    const Color ambient{color.r * 0.82F, color.g * 0.82F, color.b * 0.82F};
    applyMaterial(ambient, color, Color{0.25F, 0.24F, 0.22F}, shininess, emission);
    glutSolidSphere(1.0, 16, 12);
    glPopMatrix();
}

void drawChair(float x, float z, float floorY, Color upholstery = kInteriorBeige) {
    box(x, floorY + 0.48F, z, 0.48F, 0.14F, 0.48F, upholstery, 18.0F);
    box(x, floorY + 0.88F, z + 0.20F, 0.46F, 0.68F, 0.12F, upholstery, 18.0F);
    for (float dx : {-0.18F, 0.18F}) {
        for (float dz : {-0.17F, 0.17F}) {
            box(x + dx, floorY + 0.23F, z + dz, 0.045F, 0.46F, 0.045F, kCharcoal, 52.0F);
        }
    }
}

void drawSofa(float x, float z, float floorY) {
    box(x, floorY + 0.37F, z, 2.65F, 0.42F, 0.90F, kSofaBeige, 10.0F);
    box(x, floorY + 0.84F, z + 0.36F, 2.65F, 0.78F, 0.20F, kSofaBeige, 10.0F);
    for (int i = 0; i < 3; ++i) {
        const float seatX = x - 0.82F + 0.82F * static_cast<float>(i);
        box(seatX, floorY + 0.62F, z - 0.12F, 0.78F, 0.20F, 0.60F,
            (i == 1) ? kSage : kSofaBeige, 9.0F);
        box(seatX, floorY + 1.00F, z + 0.22F, 0.62F, 0.48F, 0.13F,
            (i == 0) ? kSofaBrown : kSofaBeige, 9.0F);
    }
    box(x - 1.30F, floorY + 0.66F, z - 0.05F, 0.22F, 0.56F, 0.94F, kSofaBeige, 9.0F);
    box(x + 1.30F, floorY + 0.66F, z - 0.05F, 0.22F, 0.56F, 0.94F, kSofaBeige, 9.0F);
    for (float dx : {-1.05F, 1.05F}) {
        for (float dz : {-0.32F, 0.32F}) {
            box(x + dx, floorY + 0.14F, z + dz, 0.065F, 0.24F, 0.065F, kWalnut, 20.0F);
        }
    }
}

void drawTable(float x, float z, float floorY, float width, float depth,
               float topY, Color topColor = kSandstone) {
    box(x, floorY + topY, z, width, 0.12F, depth, topColor, 22.0F);
    for (float dx : {-width * 0.42F, width * 0.42F}) {
        for (float dz : {-depth * 0.36F, depth * 0.36F}) {
            box(x + dx, floorY + topY * 0.5F, z + dz, 0.075F, topY, 0.075F, kCharcoal, 48.0F);
        }
    }
}

void drawBed(float x, float z, float floorY, float width, float depth) {
    box(x, floorY + 0.27F, z, width + 0.16F, 0.36F, depth + 0.16F, kWalnut, 20.0F);
    box(x, floorY + 0.51F, z, width, 0.22F, depth, kInterior, 22.0F);
    box(x, floorY + 0.64F, z - 0.18F, width * 0.94F, 0.12F, depth * 0.62F,
        Color{0.78F, 0.72F, 0.63F}, 18.0F);
    box(x, floorY + 0.63F, z + depth * 0.31F, width + 0.18F, 1.02F, 0.14F,
        kWalnut, 20.0F);
    for (int i = 0; i < 2; ++i) {
        const float pillowX = x + (i == 0 ? -0.42F : 0.42F);
        box(pillowX, floorY + 0.73F, z + depth * 0.16F, 0.62F, 0.16F, 0.36F,
            (i == 0) ? kInterior : Color{0.78F, 0.72F, 0.63F}, 18.0F);
    }
    for (float dx : {-width * 0.40F, width * 0.40F}) {
        for (float dz : {-depth * 0.40F, depth * 0.40F}) {
            box(x + dx, floorY + 0.14F, z + dz, 0.07F, 0.25F, 0.07F, kWalnut, 20.0F);
        }
    }
}

void drawStairFlight(float x, float lowerZ, float lowerY, float direction,
                     float totalRise) {
    constexpr int steps = 18;
    constexpr float run = 3.72F;
    const float riseStep = totalRise / static_cast<float>(steps);
    const float runStep = run / static_cast<float>(steps);
    for (int i = 0; i < steps; ++i) {
        const float top = lowerY + riseStep * static_cast<float>(i + 1);
        const float z = lowerZ + direction * runStep * (static_cast<float>(i) + 0.5F);
        box(x, top - 0.045F, z, 1.05F, 0.09F, runStep * 0.96F, kNaturalOak, 18.0F);
        const float riserZ = lowerZ + direction * runStep * static_cast<float>(i + 1);
        box(x, lowerY + riseStep * (static_cast<float>(i) + 0.5F), riserZ,
            1.05F, riseStep, 0.055F, kWarmGreige, 14.0F);
    }
    const float topY = lowerY + totalRise;
    const float topZ = lowerZ + direction * run;
    for (float side : {-0.62F, 0.62F}) {
        pergolaBeam(x + side, lowerY + 0.82F, lowerZ,
                    x + side, topY + 0.82F, topZ, 0.065F, kCharcoal);
        for (int i = 0; i <= steps; i += 3) {
            const float t = static_cast<float>(i) / static_cast<float>(steps);
            const float postY = lowerY + totalRise * t;
            const float postZ = lowerZ + direction * run * t;
            box(x + side, postY + 0.40F, postZ, 0.045F, 0.80F, 0.045F, kCharcoal, 56.0F);
        }
    }
}

void drawPendant(float x, float y, float z, Color glow) {
    box(x, y + 0.30F, z, 0.035F, 0.60F, 0.035F, kCharcoal, 56.0F);
    ellipsoid(x, y, z, 0.24F, 0.08F, 0.24F, glow, 40.0F,
              Color{glow.r * 0.55F, glow.g * 0.42F, glow.b * 0.18F});
}

void configureInteriorLights() {
    GLint maxLights = 0;
    glGetIntegerv(GL_MAX_LIGHTS, &maxLights);
    struct PointLight { GLfloat x, y, z, r, g, b, linear, quadratic; };
    const PointLight lights[] = {
        {-1.5F, 7.0F, -7.2F, 0.95F, 0.82F, 0.65F, 0.035F, 0.004F},
        {-2.2F, 2.75F, -0.5F, 0.82F, 0.68F, 0.48F, 0.10F, 0.018F},
        {1.9F, 2.75F, -0.8F, 0.88F, 0.75F, 0.54F, 0.10F, 0.018F},
        {-1.8F, 5.75F, 0.3F, 0.82F, 0.70F, 0.52F, 0.10F, 0.018F},
        {1.6F, 8.45F, 0.2F, 0.80F, 0.68F, 0.50F, 0.10F, 0.018F}
    };
    const int available = std::min(static_cast<int>(std::size(lights)),
                                   std::max(0, maxLights - 1));
    for (int i = 0; i < available; ++i) {
        const GLenum light = static_cast<GLenum>(GL_LIGHT1 + i);
        const GLfloat position[] = {lights[i].x, lights[i].y, lights[i].z, 1.0F};
        const GLfloat diffuse[] = {lights[i].r, lights[i].g, lights[i].b, 1.0F};
        const GLfloat specular[] = {0.22F, 0.20F, 0.16F, 1.0F};
        glLightfv(light, GL_POSITION, position);
        glLightfv(light, GL_DIFFUSE, diffuse);
        glLightfv(light, GL_SPECULAR, specular);
        glLightf(light, GL_CONSTANT_ATTENUATION, 1.0F);
        glLightf(light, GL_LINEAR_ATTENUATION, lights[i].linear);
        glLightf(light, GL_QUADRATIC_ATTENUATION, lights[i].quadratic);
        glEnable(light);
    }
}

void drawInterior() {
    box(0.0F, 0.50F, 0.0F, 8.32F, 0.10F, 6.28F, kLimestone, 16.0F);
    box(2.38F, 0.56F, 0.45F, 3.30F, 0.035F, 4.80F, kFloorStone, 12.0F);
    slabWithStairOpening(-4.10F, 4.00F, -2.62F, 3.12F,
                         3.72F, 0.08F, 2.48F, 3.82F, -2.25F, 1.78F, kFloorWood);
    slabWithStairOpening(-2.87F, 3.99F, -2.25F, 3.05F,
                         6.72F, 0.08F, 2.48F, 3.82F, -2.25F, 1.78F, kFloorWalnut);

    // Living room: layered rug, sectional seating, low table and media wall.
    box(-2.10F, 0.57F, -0.28F, 3.72F, 0.035F, 2.48F,
        Color{0.663F, 0.612F, 0.541F}, 8.0F);
    drawSofa(-2.12F, -1.25F, 0.55F);
    drawTable(-2.05F, 0.05F, 0.55F, 1.30F, 0.72F, 0.38F, kWalnut);
    box(-1.60F, 1.14F, 2.88F, 2.20F, 0.56F, 0.34F, kCharcoal, 20.0F);
    box(-1.60F, 1.92F, 2.69F, 1.55F, 0.90F, 0.10F, kMatteBlack, 72.0F);
    box(-1.60F, 1.92F, 2.62F, 1.40F, 0.76F, 0.025F, Color{0.09F, 0.13F, 0.14F}, 82.0F);
    box(-3.80F, 1.48F, 1.62F, 0.12F, 0.72F, 0.72F, kInteriorTaupe, 14.0F);
    ellipsoid(-3.80F, 1.85F, 1.62F, 0.28F, 0.32F, 0.28F, kDeepGreen, 8.0F);

    // Kitchen island and dining zone occupy the right half without blocking circulation.
    box(2.38F, 1.03F, 1.52F, 2.18F, 0.88F, 0.92F, kWalnut, 18.0F);
    box(2.38F, 1.51F, 1.52F, 2.32F, 0.12F, 1.02F, kStoneTop, 22.0F);
    for (int i = 0; i < 4; ++i) {
        box(1.60F + static_cast<float>(i) * 0.50F, 2.05F, 2.05F,
            0.44F, 0.74F, 0.12F, kInterior, 18.0F);
    }
    box(2.35F, 2.05F, 2.06F, 2.50F, 0.10F, 0.12F, kInterior, 18.0F);
    box(3.75F, 1.28F, 2.58F, 0.56F, 1.38F, 0.60F, kCharcoal, 22.0F);
    box(3.75F, 1.39F, 2.25F, 0.38F, 0.34F, 0.025F, kMatteBlack, 58.0F);
    drawTable(1.20F, -1.45F, 0.55F, 1.72F, 0.98F, 0.76F, kWalnut);
    for (float x : {0.52F, 1.88F}) {
        drawChair(x, -2.08F, 0.55F);
        drawChair(x, -0.82F, 0.55F);
    }
    drawChair(0.10F, -1.45F, 0.55F);
    drawChair(2.30F, -1.45F, 0.55F);

    // A warm pendant and small recessed ceiling lights mark the dining and lounge areas.
    drawPendant(1.20F, 2.60F, -1.45F, Color{0.90F, 0.70F, 0.39F});
    for (float x : {-3.1F, -1.0F, 1.0F, 3.0F}) {
        ellipsoid(x, 3.25F, 0.35F, 0.10F, 0.035F, 0.10F,
                  Color{0.88F, 0.75F, 0.51F}, 44.0F,
                  Color{0.34F, 0.22F, 0.09F});
    }

    // Second floor bedroom, bedside units, wardrobe, rug, and study nook.
    box(-1.60F, 3.78F, 0.15F, 3.70F, 0.035F, 2.95F,
        Color{0.70F, 0.64F, 0.53F}, 12.0F);
    drawBed(-1.65F, 0.15F, 3.76F, 2.05F, 2.12F);
    for (float x : {-3.05F, -0.25F}) {
        box(x, 4.14F, 1.82F, 0.55F, 0.62F, 0.48F, kWalnut, 20.0F);
        ellipsoid(x, 4.50F, 1.82F, 0.10F, 0.08F, 0.10F,
                  Color{0.92F, 0.72F, 0.40F}, 36.0F,
                  Color{0.30F, 0.18F, 0.06F});
    }
    box(3.10F, 4.78F, 2.65F, 1.02F, 2.05F, 0.62F, kNaturalOak, 22.0F);
    for (int i = 0; i < 4; ++i) {
        box(3.10F, 4.06F + static_cast<float>(i) * 0.48F, 2.31F,
            0.92F, 0.035F, 0.04F, kBronze, 52.0F);
    }
    drawTable(1.60F, -1.90F, 3.76F, 1.35F, 0.62F, 0.72F, kWalnut);
    drawChair(1.60F, -2.43F, 3.76F, Color{0.74F, 0.72F, 0.66F});
    // Low partition keeps zones legible while preserving the cutaway sightline.
    box(0.55F, 4.45F, 0.55F, 0.12F, 1.35F, 2.20F, kInterior, 14.0F);

    // Master room / quiet lounge on the top floor.
    box(1.72F, 6.76F, -0.10F, 3.42F, 0.035F, 2.65F,
        Color{0.72F, 0.66F, 0.55F}, 12.0F);
    drawBed(1.82F, -0.10F, 6.74F, 1.90F, 2.05F);
    box(-1.95F, 7.30F, 1.58F, 1.68F, 0.82F, 0.76F, kInterior, 20.0F);
    box(-1.95F, 7.76F, 1.84F, 1.68F, 0.68F, 0.20F, kInterior, 18.0F);
    drawTable(-1.80F, -1.88F, 6.74F, 1.45F, 0.66F, 0.72F, kWalnut);
    drawChair(-1.80F, -2.40F, 6.74F, Color{0.73F, 0.70F, 0.64F});
    box(3.40F, 7.52F, 2.55F, 0.42F, 1.48F, 0.50F, kNaturalOak, 20.0F);

    drawStairFlight(3.15F, -2.10F, 0.58F, 1.0F, 3.14F);
    drawStairFlight(3.15F, 1.62F, 3.75F, -1.0F, 2.97F);
}

void drawWindowGlazing() {
    if (cutawayEnabled) return;
    archGlass(-2.12F, 0.0F, 1.72F, 1.58F, kFront + 0.15F);
    archGlass(2.08F, 0.0F, 1.72F, 1.42F, kFront + 0.15F);
    drawWindowPane(-2.18F, 1.82F, 2.20F, 1.70F, 3.48F, 1.0F);
    drawWindowPane(2.16F, 1.82F, 2.20F, 1.70F, 3.48F, 1.0F);
    drawWindowPane(-1.85F, 5.075F, 3.03F, 2.02F, -3.055F);
    drawWindowPane(2.05F, 5.075F, 2.36F, 2.02F, -3.055F);
    drawWindowPane(-2.00F, 5.00F, 2.56F, 1.97F, 3.495F, 1.0F);
    drawWindowPane(1.72F, 5.00F, 2.39F, 1.97F, 3.495F, 1.0F);
    drawWindowPane(-0.92F, 7.90F, 2.45F, 1.42F, -2.32F);
    drawWindowPane(2.20F, 7.90F, 2.16F, 1.42F, -2.32F);
    drawWindowPane(-1.08F, 7.88F, 2.61F, 1.40F, 3.28F, 1.0F);
    drawWindowPane(2.00F, 7.88F, 2.09F, 1.40F, 3.28F, 1.0F);
}

void drawFacadeArches() {
    // Two generous arched bays are cut into the ground-floor facade composition.
    const float springY = 1.72F;
    archMullions(-2.12F, 0.0F, springY, 1.58F, kFront + 0.09F);
    archBand(-2.12F, springY, 1.58F, 0.29F, kFront - 0.23F, 0.34F, kIvory);
    // Lift the glass silhouette to the spring line; lower wall reads as a dark reveal.
    box(-2.12F, 0.0F, kFront + 0.12F, 3.16F, 0.12F, 0.10F, kDarkRecess, 18.0F);

    archMullions(2.08F, 0.0F, springY, 1.42F, kFront + 0.09F);
    archBand(2.08F, springY, 1.42F, 0.29F, kFront - 0.23F, 0.34F, kIvory);
    drawEntry();
    // Broad concrete belt above the arches and substantial outer piers.
    box(0.0F, 3.31F, kFront - 0.04F, 9.30F, 0.40F, 0.52F, kIvory, 18.0F);
    box(-4.36F, 1.83F, kFront - 0.02F, 0.48F, 3.16F, 0.50F, kIvory, 18.0F);
    box(4.36F, 1.83F, kFront - 0.02F, 0.48F, 3.16F, 0.50F, kIvory, 18.0F);
    box(-0.02F, 1.85F, kFront - 0.02F, 0.48F, 3.10F, 0.50F, kSandstone, 18.0F);
}

void drawGroundRearWall() {
    if (cutawayEnabled) return;
    // Rear ground-floor window openings are built into the wall, not painted on it.
    const float z = 3.25F;
    box(0.0F, 0.64F, z, 9.0F, 0.60F, 0.46F, kInteriorBeige, 14.0F);
    box(0.0F, 3.02F, z, 9.0F, 0.64F, 0.46F, kIvory, 16.0F);
    box(-3.91F, 1.82F, z, 1.18F, 1.76F, 0.46F, kSandstone, 16.0F);
    box(-0.01F, 1.82F, z, 2.06F, 1.76F, 0.46F, kWarmGreige, 16.0F);
    box(3.91F, 1.82F, z, 1.18F, 1.76F, 0.46F, kSandstone, 16.0F);
}

void drawUpperStoreyWalls(float cx, float cy, float width, float height,
                          float depth, float cz, float frontLeft,
                          float frontRight, float frontCenter,
                          float frontWindowLeft, float frontWindowWidthLeft,
                          float frontWindowRight, float frontWindowWidthRight,
                          float frontWindowY, float frontWindowHeight,
                          float rearWindowLeft, float rearWindowWidthLeft,
                          float rearWindowRight, float rearWindowWidthRight,
                          float rearWindowY, float rearWindowHeight) {
    const float left = cx - width * 0.5F;
    const float right = cx + width * 0.5F;
    const float bottom = cy - height * 0.5F;
    const float top = cy + height * 0.5F;
    const float front = cz - depth * 0.5F;
    const float back = cz + depth * 0.5F;
    const float wall = 0.30F;

    // Retain the far/left party wall in cutaway, but open the camera-facing rear
    // and right elevations so the default orbit can see into the rooms.
    if (!cutawayEnabled) {
        box(cx, cy, back - wall * 0.5F, width, height, wall, kWarmGreige, 14.0F);
        box(right - wall * 0.5F, cy, cz, wall, height, depth, kWarmGreige, 14.0F);
    }
    box(left + wall * 0.5F, cy, cz, wall, height, depth, kWarmGreige, 14.0F);

    // Front elevation has two true glazed openings and solid wall piers.
    if (!cutawayEnabled) {
        const float bottomBandTop = frontWindowY - frontWindowHeight * 0.5F;
        const float topBandBottom = frontWindowY + frontWindowHeight * 0.5F;
        box(cx, (bottom + bottomBandTop) * 0.5F, front + wall * 0.5F,
            width, bottomBandTop - bottom, wall, kWarmGreige, 16.0F);
        box(cx, (topBandBottom + top) * 0.5F, front + wall * 0.5F,
            width, top - topBandBottom, wall, kIvory, 16.0F);
        const float pierLeft = frontWindowLeft - frontWindowWidthLeft * 0.5F;
        const float pierMiddleLeft = frontWindowLeft + frontWindowWidthLeft * 0.5F;
        const float pierMiddleRight = frontWindowRight - frontWindowWidthRight * 0.5F;
        const float pierRight = frontWindowRight + frontWindowWidthRight * 0.5F;
        for (const auto& span : {std::pair<float, float>{left, pierLeft},
                                 {pierMiddleLeft, pierMiddleRight},
                                 {pierRight, right}}) {
            box((span.first + span.second) * 0.5F, frontWindowY,
                front + wall * 0.5F, span.second - span.first,
                frontWindowHeight, wall, kSandstone, 16.0F);
        }
    } else {
        // Exposed frame piers keep the cutaway reading as a building section.
        box(frontLeft, cy, front + 0.10F, 0.24F, height, 0.28F, kWarmGreige, 16.0F);
        box(frontRight, cy, front + 0.10F, 0.24F, height, 0.28F, kWarmGreige, 16.0F);
        box(frontCenter, cy, front + 0.10F, 0.20F, height, 0.24F, kTaupe, 16.0F);
    }

    // Rear wall includes matching openings for the default +Z camera view.
    if (!cutawayEnabled) {
        const float low = rearWindowY - rearWindowHeight * 0.5F;
        const float high = rearWindowY + rearWindowHeight * 0.5F;
        box(cx, (bottom + low) * 0.5F, back - wall * 0.5F,
            width, low - bottom, wall, kInteriorBeige, 14.0F);
        box(cx, (high + top) * 0.5F, back - wall * 0.5F,
            width, top - high, wall, kIvory, 14.0F);
        const float leftEnd = rearWindowLeft - rearWindowWidthLeft * 0.5F;
        const float centerStart = rearWindowLeft + rearWindowWidthLeft * 0.5F;
        const float centerEnd = rearWindowRight - rearWindowWidthRight * 0.5F;
        const float rightStart = rearWindowRight + rearWindowWidthRight * 0.5F;
        for (const auto& span : {std::pair<float, float>{left, leftEnd},
                                 {centerStart, centerEnd},
                                 {rightStart, right}}) {
            box((span.first + span.second) * 0.5F, rearWindowY,
                back - wall * 0.5F, span.second - span.first,
                rearWindowHeight, wall, kWarmGreige, 14.0F);
        }
    }
}

void drawGroundLevel() {
    // Plinth and side/rear masses leave the front arcade visually open.
    box(0.0F, 0.22F, 0.0F, 9.35F, 0.44F, 7.20F, kSandstone, 14.0F);
    box(-4.30F, 1.86F, -0.02F, 0.50F, 3.00F, 6.70F, kIvory, 18.0F);
    if (!cutawayEnabled) {
        box(4.30F, 1.86F, -0.02F, 0.50F, 3.00F, 6.70F, kIvory, 18.0F);
    }
    drawGroundRearWall();
    box(0.0F, 0.30F, -3.15F, 9.25F, 0.24F, 0.36F, kIvory, 18.0F);
    if (!cutawayEnabled) {
        upperWindow(-2.18F, 1.82F, 2.28F, 1.78F, 3.48F, 1.0F);
        upperWindow(2.16F, 1.82F, 2.28F, 1.78F, 3.48F, 1.0F);
        drawFacadeArches();
    } else {
        // Preserve the front corner supports while opening the facade.
        box(-4.28F, 1.82F, -3.10F, 0.30F, 3.00F, 0.34F, kWarmGreige, 16.0F);
        box(4.28F, 1.82F, -3.10F, 0.30F, 3.00F, 0.34F, kWarmGreige, 16.0F);
        box(-0.02F, 1.82F, -3.10F, 0.30F, 3.00F, 0.34F, kSandstone, 16.0F);
    }
    // A thin floating canopy shades the recessed entry.
    if (!cutawayEnabled) {
        box(1.35F, 3.05F, -3.76F, 2.45F, 0.16F, 1.35F, kCharcoal, 58.0F);
        box(1.35F, 2.95F, -3.76F, 2.30F, 0.05F, 1.28F, kNaturalOak, 24.0F);
        box(0.0F, 0.22F, -3.83F, 4.10F, 0.22F, 1.18F, kSandstone, 16.0F);
        box(0.0F, 0.10F, -4.42F, 3.60F, 0.16F, 0.52F, kIvory, 18.0F);
    }
}

void slabWithStairOpening(float xMin, float xMax, float zMin, float zMax,
                          float y, float thickness, float holeXMin,
                          float holeXMax, float holeZMin, float holeZMax,
                          Color material) {
    holeXMin = std::clamp(holeXMin, xMin, xMax);
    holeXMax = std::clamp(holeXMax, xMin, xMax);
    holeZMin = std::clamp(holeZMin, zMin, zMax);
    holeZMax = std::clamp(holeZMax, zMin, zMax);
    const float leftWidth = holeXMin - xMin;
    const float rightWidth = xMax - holeXMax;
    if (leftWidth > 0.0F) {
        box((xMin + holeXMin) * 0.5F, y, (zMin + zMax) * 0.5F,
            leftWidth, thickness, zMax - zMin, material, 16.0F);
    }
    if (rightWidth > 0.0F) {
        box((holeXMax + xMax) * 0.5F, y, (zMin + zMax) * 0.5F,
            rightWidth, thickness, zMax - zMin, material, 16.0F);
    }
    if (holeZMin > zMin) {
        box((holeXMin + holeXMax) * 0.5F, y, (zMin + holeZMin) * 0.5F,
            holeXMax - holeXMin, thickness, holeZMin - zMin, material, 16.0F);
    }
    if (holeZMax < zMax) {
        box((holeXMin + holeXMax) * 0.5F, y, (holeZMax + zMax) * 0.5F,
            holeXMax - holeXMin, thickness, zMax - holeZMax, material, 16.0F);
    }
}

void drawSecondFloor() {
    // The floor plate supports the upper rooms and remains visible in cutaway.
    slabWithStairOpening(-4.45F, 4.35F, -2.70F, 3.40F,
                         3.56F, 0.22F, 2.48F, 3.82F, -2.25F, 1.78F, kWarmGreige);
    drawUpperStoreyWalls(-0.05F, 4.90F, 8.80F, 2.85F, 6.55F, 0.22F,
                         -4.20F, 4.20F, 0.10F,
                         -1.85F, 3.12F, 2.05F, 2.45F, 5.075F, 2.10F,
                         -2.00F, 2.65F, 1.72F, 2.48F, 5.00F, 2.05F);
    box(0.10F, 6.32F, -3.12F, 8.95F, 0.22F, 0.52F, kWarmGreige, 18.0F);
    box(0.10F, 3.62F, -3.44F, 9.18F, 0.24F, 1.10F, kIvory, 18.0F);
    // Asymmetric floor-to-ceiling glazing with a warm timber privacy screen.
    if (!cutawayEnabled) {
        upperWindow(-1.85F, 5.075F, 3.12F, 2.10F, -3.055F);
        upperWindow(2.05F, 5.075F, 2.45F, 2.10F, -3.055F);
        upperWindow(-2.00F, 5.00F, 2.65F, 2.05F, 3.495F, 1.0F);
        upperWindow(1.72F, 5.00F, 2.48F, 2.05F, 3.495F, 1.0F);
    }
    box(3.70F, 5.12F, -3.43F, 0.70F, 2.05F, 0.10F, kNaturalOak, 18.0F);
    for (int i = 0; i < 7; ++i) {
        box(3.43F + static_cast<float>(i) * 0.09F, 5.12F, -3.50F,
            0.035F, 1.92F, 0.045F, kDarkWood, 20.0F);
    }
    balconyRail(-0.08F, 8.70F, -4.02F, 3.73F);
    planter(-2.75F, -4.02F, 1.65F, 3.73F);
    planter(2.80F, -4.02F, 1.72F, 3.73F);
    // A cantilevered dark soffit with timber underside slats.
    box(-0.25F, 6.62F, -3.55F, 5.05F, 0.18F, 1.82F, kMatteBlack, 50.0F);
    for (int i = 0; i < 13; ++i) {
        box(-2.62F + static_cast<float>(i) * 0.39F, 6.515F, -3.55F,
            0.025F, 0.025F, 1.62F, kNaturalOak, 20.0F);
    }
}

void drawThirdFloor() {
    slabWithStairOpening(-3.09F, 4.21F, -2.32F, 3.28F,
                         6.56F, 0.22F, 2.48F, 3.82F, -2.25F, 1.78F, kWarmGreige);
    drawUpperStoreyWalls(0.56F, 7.80F, 7.30F, 2.18F, 5.60F, 0.48F,
                         -2.53F, 4.09F, 0.42F,
                         -0.92F, 2.54F, 2.20F, 2.25F, 7.90F, 1.50F,
                         -1.08F, 2.70F, 2.00F, 2.18F, 7.88F, 1.48F);
    if (!cutawayEnabled) {
        upperWindow(-0.92F, 7.90F, 2.54F, 1.50F, -2.32F);
        upperWindow(2.20F, 7.90F, 2.25F, 1.50F, -2.32F);
        upperWindow(-1.08F, 7.88F, 2.70F, 1.48F, 3.28F, 1.0F);
        upperWindow(2.00F, 7.88F, 2.18F, 1.48F, 3.28F, 1.0F);
    }
    // Wrap balcony edge and rail only across the open left bay.
    box(-2.55F, 7.08F, -3.08F, 3.42F, 0.22F, 1.22F, kIvory, 18.0F);
    balconyRail(-2.54F, 3.40F, -3.58F, 7.18F);
    planter(-2.55F, -3.58F, 1.62F, 7.18F);
}

}  // namespace

void drawHouse() {
    glPushAttrib(GL_LIGHTING_BIT | GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT |
                 GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT);
    // main.cpp tracks glColor into ambient+diffuse globally. House materials
    // need independent ambient/diffuse values, so disable tracking only here.
    glDisable(GL_COLOR_MATERIAL);
    configureInteriorLights();
    drawGroundLevel();
    drawSecondFloor();
    drawThirdFloor();
    drawInterior();
    if (!cutawayEnabled) {
        drawGableRoof();
    }
    drawWindowGlazing();
    glPopAttrib();
}

void setCutawayMode(bool enabled) {
    cutawayEnabled = enabled;
}

}  // namespace house
