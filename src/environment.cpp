#include "house/scene.hpp"
#include "house/render_utils.hpp"

#include <GL/freeglut.h>

#include <cmath>
#include <initializer_list>

namespace house {
namespace {

constexpr float kPi = 3.14159265358979323846F;

void material(float r, float g, float b, float shininess = 24.0F) {
    setMaterial(r, g, b, shininess);
}

void emission(float r, float g, float b) {
    const GLfloat value[] = {r, g, b, 1.0F};
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, value);
}

void sphere(float x, float y, float z, float sx, float sy, float sz,
            float r, float g, float b, float shininess = 18.0F) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);
    material(r, g, b, shininess);
    glutSolidSphere(1.0, 18, 12);
    glPopMatrix();
}

void disc(float x, float y, float z, float radius,
          float r, float g, float b) {
    material(r, g, b, 52.0F);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0F, 1.0F, 0.0F);
    glVertex3f(x, y, z);
    for (int i = 0; i <= 48; ++i) {
        const float angle = -2.0F * kPi * static_cast<float>(i) / 48.0F;
        glVertex3f(x + radius * std::cos(angle), y,
                   z + radius * std::sin(angle));
    }
    glEnd();
}

void cylinder(float x, float baseY, float z, float radius, float height,
              float r, float g, float b) {
    constexpr int segments = 28;
    material(r, g, b, 30.0F);

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; ++i) {
        const float angle = 2.0F * kPi * static_cast<float>(i) /
                            static_cast<float>(segments);
        const float nx = std::cos(angle);
        const float nz = std::sin(angle);
        glNormal3f(nx, 0.0F, nz);
        glVertex3f(x + radius * nx, baseY, z + radius * nz);
        glVertex3f(x + radius * nx, baseY + height, z + radius * nz);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0F, 1.0F, 0.0F);
    glVertex3f(x, baseY + height, z);
    for (int i = 0; i <= segments; ++i) {
        const float angle = -2.0F * kPi * static_cast<float>(i) /
                            static_cast<float>(segments);
        glVertex3f(x + radius * std::cos(angle), baseY + height,
                   z + radius * std::sin(angle));
    }
    glEnd();
}

void horizontalRing(float x, float y, float z, float majorRadius,
                    float minorRadius, float r, float g, float b) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(90.0F, 1.0F, 0.0F, 0.0F);
    material(r, g, b, 64.0F);
    glutSolidTorus(minorRadius, majorRadius, 12, 40);
    glPopMatrix();
}

void flower(float x, float y, float z, float petalR,
            float petalG, float petalB) {
    drawBox(x, y - 0.20F, z, 0.035F, 0.40F, 0.035F,
            0.12F, 0.27F, 0.12F);
    sphere(x - 0.09F, y - 0.25F, z, 0.13F, 0.045F, 0.055F,
           0.17F, 0.36F, 0.16F, 8.0F);
    sphere(x + 0.09F, y - 0.31F, z, 0.13F, 0.045F, 0.055F,
           0.17F, 0.36F, 0.16F, 8.0F);
    for (int i = 0; i < 5; ++i) {
        const float angle = 2.0F * kPi * static_cast<float>(i) / 5.0F;
        sphere(x + std::cos(angle) * 0.105F, y,
               z + std::sin(angle) * 0.105F,
               0.105F, 0.075F, 0.105F,
               petalR, petalG, petalB, 26.0F);
    }
    sphere(x, y + 0.025F, z, 0.075F, 0.06F, 0.075F,
           0.98F, 0.76F, 0.28F, 24.0F);
}

void shrubCluster(float x, float z, float scale,
                  float r = 0.17F, float g = 0.36F, float b = 0.18F) {
    sphere(x, 0.38F * scale, z, 0.42F * scale, 0.42F * scale,
           0.42F * scale, r, g, b);
    sphere(x - 0.31F * scale, 0.31F * scale, z + 0.08F * scale,
           0.31F * scale, 0.30F * scale, 0.34F * scale,
           r * 0.86F, g * 0.90F, b * 0.82F);
    sphere(x + 0.30F * scale, 0.34F * scale, z - 0.07F * scale,
           0.34F * scale, 0.34F * scale, 0.32F * scale,
           r * 1.12F, g * 1.04F, b * 0.90F);
}

void planterBed(float x, float z, float width, float depth,
                float greenR, float greenG, float greenB) {
    drawBox(x, 0.13F, z, width, 0.26F, depth, 0.48F, 0.43F, 0.35F);
    drawBox(x, 0.275F, z, width - 0.16F, 0.07F, depth - 0.16F,
            0.17F, 0.20F, 0.13F);
    const int count = static_cast<int>(width / 0.48F);
    for (int i = 0; i <= count; ++i) {
        const float px = x - width * 0.40F +
            width * 0.80F * static_cast<float>(i) /
            static_cast<float>(count);
        shrubCluster(px, z, 0.58F, greenR, greenG, greenB);
    }
}

void drawReflectingPool() {
    constexpr float x = -6.65F;
    constexpr float z = -8.55F;

    drawBox(x, 0.055F, z, 3.75F, 0.24F, 5.55F,
            0.52F, 0.49F, 0.43F);
    drawBox(x, 0.17F, z, 3.43F, 0.10F, 5.23F,
            0.12F, 0.17F, 0.18F);

    material(0.12F, 0.31F, 0.38F, 92.0F);
    glBegin(GL_QUADS);
    glNormal3f(0.0F, 1.0F, 0.0F);
    glVertex3f(x - 1.60F, 0.235F, z - 2.48F);
    glVertex3f(x - 1.60F, 0.235F, z + 2.48F);
    glVertex3f(x + 1.60F, 0.235F, z + 2.48F);
    glVertex3f(x + 1.60F, 0.235F, z - 2.48F);
    glEnd();

    // Subtle concentric ripples and lily pads break up the flat water plane.
    horizontalRing(x - 0.48F, 0.248F, z + 0.38F, 0.54F, 0.018F,
                   0.39F, 0.61F, 0.62F);
    horizontalRing(x - 0.48F, 0.25F, z + 0.38F, 0.82F, 0.012F,
                   0.32F, 0.51F, 0.54F);
    sphere(x + 0.78F, 0.255F, z - 1.30F, 0.27F, 0.035F, 0.19F,
           0.25F, 0.43F, 0.25F, 36.0F);
    sphere(x - 0.98F, 0.255F, z + 1.55F, 0.22F, 0.035F, 0.16F,
           0.27F, 0.46F, 0.26F, 36.0F);
}

void drawFountain() {
    constexpr float x = 6.60F;
    constexpr float z = -8.85F;

    drawBox(x, 0.035F, z, 3.05F, 0.16F, 3.05F,
            0.56F, 0.51F, 0.44F);
    disc(x, 0.15F, z, 1.27F, 0.15F, 0.30F, 0.34F);
    horizontalRing(x, 0.28F, z, 1.18F, 0.12F,
                   0.72F, 0.68F, 0.58F);
    horizontalRing(x, 0.34F, z, 0.92F, 0.045F,
                   0.83F, 0.77F, 0.63F);

    cylinder(x, 0.25F, z, 0.23F, 0.72F,
             0.68F, 0.63F, 0.52F);
    disc(x, 0.98F, z, 0.62F, 0.18F, 0.34F, 0.37F);
    horizontalRing(x, 1.01F, z, 0.61F, 0.085F,
                   0.77F, 0.72F, 0.62F);
    cylinder(x, 1.00F, z, 0.10F, 0.56F,
             0.71F, 0.65F, 0.54F);
    sphere(x, 1.60F, z, 0.16F, 0.18F, 0.16F,
           0.77F, 0.72F, 0.62F, 42.0F);

    // A restrained blue-white jet makes the fountain legible at a distance.
    glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);
    emission(0.10F, 0.24F, 0.29F);
    glColor3f(0.33F, 0.68F, 0.74F);
    drawBox(x, 1.91F, z, 0.055F, 0.58F, 0.055F,
            0.33F, 0.68F, 0.74F);
    emission(0.0F, 0.0F, 0.0F);
    glPopAttrib();
}

void drawBollard(float x, float z) {
    drawBox(x, 0.11F, z, 0.28F, 0.22F, 0.28F,
            0.49F, 0.45F, 0.38F);
    drawBox(x, 0.57F, z, 0.13F, 0.76F, 0.13F,
            0.075F, 0.09F, 0.10F);
    drawBox(x, 0.98F, z, 0.24F, 0.10F, 0.24F,
            0.12F, 0.14F, 0.15F);

    glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);
    emission(0.92F, 0.52F, 0.20F);
    glColor3f(1.0F, 0.78F, 0.46F);
    sphere(x, 1.13F, z, 0.095F, 0.12F, 0.095F,
           1.0F, 0.78F, 0.46F, 12.0F);
    emission(0.0F, 0.0F, 0.0F);
    glPopAttrib();
}

void drawFlowerBorder(float x, float z, float length, bool purple) {
    for (int i = 0; i < 8; ++i) {
        const float px = x - length * 0.5F +
            length * static_cast<float>(i) / 7.0F;
        shrubCluster(px, z, 0.54F,
                     0.16F, 0.31F + 0.025F * static_cast<float>(i % 3),
                     0.15F);
        const float petalR = purple ? 0.72F : 0.92F;
        const float petalG = purple ? 0.45F : 0.73F;
        const float petalB = purple ? 0.78F : 0.33F;
        flower(px, 0.68F + static_cast<float>(i % 2) * 0.04F,
               z - 0.18F, petalR, petalG, petalB);
    }
}

void drawFencePanel(float startX, float endX, float z) {
    const float width = endX - startX;
    const float center = (startX + endX) * 0.5F;
    drawBox(center, 0.30F, z, width, 0.48F, 0.22F,
            0.54F, 0.49F, 0.42F);
    drawBox(center, 0.61F, z, width, 0.10F, 0.20F,
            0.70F, 0.65F, 0.56F);
    drawBox(center, 1.08F, z, width, 0.10F, 0.13F,
            0.12F, 0.15F, 0.16F);

    for (float x = startX + 0.24F; x < endX - 0.12F; x += 0.43F) {
        drawBox(x, 0.84F, z, 0.055F, 0.43F, 0.075F,
                0.11F, 0.14F, 0.15F);
    }
}

void drawFenceSide(float x, float startZ, float endZ) {
    const float centerZ = (startZ + endZ) * 0.5F;
    const float length = endZ - startZ;
    drawBox(x, 0.30F, centerZ, 0.22F, 0.48F, length,
            0.54F, 0.49F, 0.42F);
    drawBox(x, 0.61F, centerZ, 0.20F, 0.10F, length,
            0.70F, 0.65F, 0.56F);
    drawBox(x, 1.08F, centerZ, 0.13F, 0.10F, length,
            0.12F, 0.15F, 0.16F);
    for (float z = startZ + 0.24F; z < endZ - 0.12F; z += 0.43F) {
        drawBox(x, 0.84F, z, 0.075F, 0.43F, 0.055F,
                0.11F, 0.14F, 0.15F);
    }
}

}  // namespace

void drawGround() {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
                 GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Deep, calm lawn; the paving and planting beds provide the visual layers.
    material(0.20F, 0.34F, 0.20F, 10.0F);
    glBegin(GL_QUADS);
    glNormal3f(0.0F, 1.0F, 0.0F);
    glVertex3f(-18.0F, -0.09F, -16.0F);
    glVertex3f(18.0F, -0.09F, -16.0F);
    glVertex3f(18.0F, -0.09F, 16.0F);
    glVertex3f(-18.0F, -0.09F, 16.0F);
    glEnd();

    // Entry terrace aligned with the walnut front door, then a stepping-stone
    // walk that leads naturally toward the open gate.
    drawBox(1.20F, -0.005F, -4.35F, 4.85F, 0.16F, 2.05F,
            0.52F, 0.48F, 0.42F);
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 5; ++col) {
            const float x = -0.72F + static_cast<float>(col) * 0.96F;
            const float z = -3.70F - static_cast<float>(row) * 0.58F;
            drawBox(x, 0.09F, z, 0.88F, 0.055F, 0.51F,
                    (row + col) % 2 == 0 ? 0.71F : 0.64F,
                    (row + col) % 2 == 0 ? 0.67F : 0.60F,
                    (row + col) % 2 == 0 ? 0.59F : 0.53F);
        }
    }

    for (int i = 0; i < 8; ++i) {
        const float z = -5.75F - static_cast<float>(i) * 1.02F;
        const float x = 1.20F + 0.16F * std::sin(static_cast<float>(i) * 0.42F);
        drawBox(x, 0.025F, z, 1.88F, 0.12F, 0.78F,
                0.30F, 0.28F, 0.24F);
        drawBox(x, 0.105F, z, 1.72F, 0.10F, 0.66F,
                0.72F, 0.68F, 0.59F);
    }

    drawReflectingPool();
    drawFountain();

    // Layered beds soften the hard edges of the paving and frame the entrance.
    planterBed(-3.75F, -5.95F, 2.75F, 1.25F, 0.19F, 0.37F, 0.18F);
    planterBed(5.10F, -5.65F, 2.45F, 1.35F, 0.16F, 0.34F, 0.18F);
    drawFlowerBorder(-6.65F, -5.35F, 2.90F, true);
    drawFlowerBorder(6.60F, -6.85F, 2.55F, false);

    // Low hedge islands and ornamental grasses give the yard depth.
    for (int i = 0; i < 5; ++i) {
        shrubCluster(-10.2F + static_cast<float>(i) * 0.75F,
                     -4.6F, 0.74F);
        shrubCluster(9.3F + static_cast<float>(i) * 0.72F,
                     -4.8F, 0.72F, 0.15F, 0.32F, 0.19F);
    }
    for (int i = 0; i < 4; ++i) {
        const float z = -7.0F - static_cast<float>(i) * 1.45F;
        drawBollard(-0.25F, z);
        drawBollard(2.72F, z);
    }

    // Two low wall washers illuminate the gate piers at dusk.
    glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);
    emission(0.56F, 0.31F, 0.13F);
    sphere(-0.80F, 1.88F, -14.08F, 0.12F, 0.12F, 0.12F,
           1.0F, 0.68F, 0.38F, 12.0F);
    sphere(3.20F, 1.88F, -14.08F, 0.12F, 0.12F, 0.12F,
           1.0F, 0.68F, 0.38F, 12.0F);
    emission(0.0F, 0.0F, 0.0F);
    glPopAttrib();

    glPopAttrib();
}

void drawTree(float x, float z, float scale) {
    glPushMatrix();
    glTranslatef(x, 0.0F, z);
    glScalef(scale, scale, scale);

    material(0.27F, 0.15F, 0.075F, 18.0F);
    drawBox(0.0F, 1.30F, 0.0F, 0.42F, 2.60F, 0.42F,
            0.30F, 0.17F, 0.085F);

    glPushMatrix();
    glTranslatef(0.0F, 1.75F, 0.0F);
    glRotatef(-30.0F, 0.0F, 0.0F, 1.0F);
    drawBox(0.0F, 0.40F, 0.0F, 0.20F, 1.15F, 0.20F,
            0.31F, 0.18F, 0.09F);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0F, 1.90F, 0.0F);
    glRotatef(28.0F, 0.0F, 0.0F, 1.0F);
    drawBox(0.0F, 0.37F, 0.0F, 0.18F, 1.05F, 0.18F,
            0.31F, 0.18F, 0.09F);
    glPopMatrix();

    const float foliage[][4] = {
        {0.00F, 3.05F, 0.00F, 0.98F},
        {-0.62F, 2.82F, 0.10F, 0.77F},
        {0.62F, 2.86F, -0.08F, 0.79F},
        {0.02F, 3.72F, 0.08F, 0.78F},
        {-0.38F, 3.48F, -0.48F, 0.62F},
        {0.42F, 3.43F, 0.43F, 0.64F},
        {-0.48F, 3.26F, 0.45F, 0.57F},
        {0.48F, 3.20F, -0.43F, 0.58F}
    };

    for (int i = 0; i < 8; ++i) {
        const float shade = (i % 3 == 0) ? 1.0F :
                            ((i % 3 == 1) ? 0.88F : 0.78F);
        sphere(foliage[i][0], foliage[i][1], foliage[i][2],
               foliage[i][3], foliage[i][3] * 0.94F, foliage[i][3],
               0.15F * shade, 0.39F * shade, 0.16F * shade, 10.0F);
    }

    glPopMatrix();
}

void drawFence() {
    constexpr float frontZ = -14.25F;
    constexpr float rearZ = 13.25F;
    constexpr float leftX = -15.0F;
    constexpr float rightX = 15.0F;

    // Open central entrance remains aligned with the stepping-stone approach.
    drawFencePanel(leftX, -1.05F, frontZ);
    drawFencePanel(3.45F, rightX, frontZ);
    drawFencePanel(leftX, rightX, rearZ);
    drawFenceSide(leftX, frontZ, rearZ);
    drawFenceSide(rightX, frontZ, rearZ);

    // Solid limestone gate piers create a clear arrival point without blocking
    // the approach or the camera's view of the house.
    for (float x : {-0.80F, 3.20F}) {
        drawBox(x, 1.03F, frontZ, 0.55F, 2.06F, 0.56F,
                0.67F, 0.61F, 0.52F);
        drawBox(x, 2.10F, frontZ, 0.72F, 0.16F, 0.72F,
                0.78F, 0.71F, 0.60F);
        drawBox(x, 2.23F, frontZ, 0.36F, 0.10F, 0.36F,
                0.15F, 0.18F, 0.18F);
        glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);
        emission(0.72F, 0.40F, 0.16F);
        sphere(x, 2.42F, frontZ, 0.13F, 0.13F, 0.13F,
               1.0F, 0.72F, 0.40F, 12.0F);
        emission(0.0F, 0.0F, 0.0F);
        glPopAttrib();
    }
}

}  // namespace house
