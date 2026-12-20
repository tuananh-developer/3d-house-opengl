#include "primitives.hpp"
#include "cg_algorithms.hpp"

#include <GL/glu.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdint>
#include <map>
#include <tuple>

namespace aurelia {
namespace {

void drawIndexedMesh(const cg::Mesh& mesh) {
    glBegin(GL_TRIANGLES);
    for (const std::uint32_t index : mesh.indices) {
        const cg::Vertex& vertex = mesh.vertices[index];
        glNormal3f(vertex.normal.x, vertex.normal.y, vertex.normal.z);
        glVertex3f(vertex.position.x, vertex.position.y, vertex.position.z);
    }
    glEnd();
}

const cg::Mesh& unitSphereMesh() {
    static const cg::Mesh mesh = cg::makeUvSphere(1.0f, 20, 16);
    return mesh;
}

const cg::Mesh& torusMesh(float majorRadius, float minorRadius, int sides, int rings) {
    using Key = std::tuple<int, int, int, int>;
    static std::map<Key, cg::Mesh> cache;
    const Key key{
        static_cast<int>(std::lround(majorRadius * 10000.0f)),
        static_cast<int>(std::lround(minorRadius * 10000.0f)),
        sides, rings
    };
    auto found = cache.find(key);
    if (found == cache.end()) {
        found = cache.emplace(key, cg::makeTorus(majorRadius, minorRadius, rings, sides)).first;
    }
    return found->second;
}

}  // namespace

void setMaterial(const RenderContext& ctx, float r, float g, float b, float shine,
                 float er, float eg, float eb, float alpha) {
    if (ctx.shadowPass) return;
    GLfloat ambient[] = {r * 0.32f, g * 0.32f, b * 0.32f, alpha};
    GLfloat diffuse[] = {r, g, b, alpha};
    float specStrength = std::clamp(shine / 135.0f, 0.14f, 0.72f);
    float tint = std::clamp((shine - 40.0f) / 80.0f, 0.0f, 0.45f);
    GLfloat specular[] = {
        lerp(specStrength, specStrength * std::max(0.35f, r), tint),
        lerp(specStrength, specStrength * std::max(0.35f, g), tint),
        lerp(specStrength, specStrength * std::max(0.35f, b), tint),
        alpha
    };
    GLfloat emission[] = {er, eg, eb, alpha};
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shine);
    glColor4f(r, g, b, alpha);
}

void box(const RenderContext& ctx, float x, float y, float z, float w, float h, float d,
         float r, float g, float b, float shine, float er, float eg, float eb) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(w, h, d);
    setMaterial(ctx, r, g, b, shine, er, eg, eb);
    glutSolidCube(1.0);
    glPopMatrix();
}

void texturedBox(const RenderContext& ctx, GLuint tex, float uvScale,
                 float x, float y, float z, float w, float h, float d,
                 float r, float g, float b, float shine) {
    if (ctx.shadowPass || !ctx.texturesEnabled || tex == 0) {
        box(ctx, x, y, z, w, h, d, r, g, b, shine);
        return;
    }
    const float hx = w * 0.5f, hy = h * 0.5f, hz = d * 0.5f;
    const float uw = w * uvScale, uh = h * uvScale, ud = d * uvScale;

    setMaterial(ctx, r, g, b, shine);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex);
    glPushMatrix();
    glTranslatef(x, y, z);
    glBegin(GL_QUADS);
    // Front (+Z)
    glNormal3f(0, 0, 1);
    glTexCoord2f(0, 0); glVertex3f(-hx, -hy, hz);
    glTexCoord2f(uw, 0); glVertex3f(hx, -hy, hz);
    glTexCoord2f(uw, uh); glVertex3f(hx, hy, hz);
    glTexCoord2f(0, uh); glVertex3f(-hx, hy, hz);
    // Back (-Z)
    glNormal3f(0, 0, -1);
    glTexCoord2f(0, 0); glVertex3f(hx, -hy, -hz);
    glTexCoord2f(uw, 0); glVertex3f(-hx, -hy, -hz);
    glTexCoord2f(uw, uh); glVertex3f(-hx, hy, -hz);
    glTexCoord2f(0, uh); glVertex3f(hx, hy, -hz);
    // Right (+X)
    glNormal3f(1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(hx, -hy, hz);
    glTexCoord2f(ud, 0); glVertex3f(hx, -hy, -hz);
    glTexCoord2f(ud, uh); glVertex3f(hx, hy, -hz);
    glTexCoord2f(0, uh); glVertex3f(hx, hy, hz);
    // Left (-X)
    glNormal3f(-1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(-hx, -hy, -hz);
    glTexCoord2f(ud, 0); glVertex3f(-hx, -hy, hz);
    glTexCoord2f(ud, uh); glVertex3f(-hx, hy, hz);
    glTexCoord2f(0, uh); glVertex3f(-hx, hy, -hz);
    // Top (+Y)
    glNormal3f(0, 1, 0);
    glTexCoord2f(0, 0); glVertex3f(-hx, hy, hz);
    glTexCoord2f(uw, 0); glVertex3f(hx, hy, hz);
    glTexCoord2f(uw, ud); glVertex3f(hx, hy, -hz);
    glTexCoord2f(0, ud); glVertex3f(-hx, hy, -hz);
    // Bottom (-Y)
    glNormal3f(0, -1, 0);
    glTexCoord2f(0, 0); glVertex3f(-hx, -hy, -hz);
    glTexCoord2f(uw, 0); glVertex3f(hx, -hy, -hz);
    glTexCoord2f(uw, ud); glVertex3f(hx, -hy, hz);
    glTexCoord2f(0, ud); glVertex3f(-hx, -hy, hz);
    glEnd();
    glPopMatrix();
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

void quad(const RenderContext& ctx, const V3& a, const V3& b, const V3& c, const V3& d,
          float nx, float ny, float nz, float r, float g, float bl, float shine, float alpha) {
    setMaterial(ctx, r, g, bl, shine, 0.0f, 0.0f, 0.0f, alpha);
    glNormal3f(nx, ny, nz);
    glBegin(GL_QUADS);
    glVertex3f(a.x, a.y, a.z);
    glVertex3f(b.x, b.y, b.z);
    glVertex3f(c.x, c.y, c.z);
    glVertex3f(d.x, d.y, d.z);
    glEnd();
}

void texturedQuad(const RenderContext& ctx, GLuint tex, float u0, float v0, float u1, float v1,
                  const V3& a, const V3& b, const V3& c, const V3& d,
                  float nx, float ny, float nz, float r, float g, float bl,
                  float shine, float alpha) {
    if (ctx.shadowPass || !ctx.texturesEnabled || tex == 0) {
        quad(ctx, a, b, c, d, nx, ny, nz, r, g, bl, shine, alpha);
        return;
    }
    setMaterial(ctx, r, g, bl, shine, 0.0f, 0.0f, 0.0f, alpha);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex);
    glNormal3f(nx, ny, nz);
    glBegin(GL_QUADS);
    glTexCoord2f(u0, v0); glVertex3f(a.x, a.y, a.z);
    glTexCoord2f(u1, v0); glVertex3f(b.x, b.y, b.z);
    glTexCoord2f(u1, v1); glVertex3f(c.x, c.y, c.z);
    glTexCoord2f(u0, v1); glVertex3f(d.x, d.y, d.z);
    glEnd();
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

void triangle(const RenderContext& ctx, const V3& a, const V3& b, const V3& c,
              float nx, float ny, float nz, float r, float g, float bl, float shine) {
    setMaterial(ctx, r, g, bl, shine);
    glNormal3f(nx, ny, nz);
    glBegin(GL_TRIANGLES);
    glVertex3f(a.x, a.y, a.z);
    glVertex3f(b.x, b.y, b.z);
    glVertex3f(c.x, c.y, c.z);
    glEnd();
}

void taperedCylinder(const RenderContext& ctx, float x, float y, float z,
                     float baseRadius, float topRadius, float height,
                     float r, float g, float b, int slices, float shine) {
    slices = std::max(slices, 3);
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    setMaterial(ctx, r, g, b, shine);

    // Parametric side surface: (radius(t) cos(a), radius(t) sin(a), height*t).
    // The slope term keeps normals correct for tapered columns.
    const float slope = height > 0.0001f ? (baseRadius - topRadius) / height : 0.0f;
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= slices; ++i) {
        const float angle = 2.0f * PI * static_cast<float>(i) / static_cast<float>(slices);
        const float c = std::cos(angle), s = std::sin(angle);
        const cg::Vec3 normal = cg::normalized({c, slope, s});
        glNormal3f(normal.x, normal.y, normal.z);
        glVertex3f(baseRadius * c, baseRadius * s, 0.0f);
        glNormal3f(normal.x, normal.y, normal.z);
        glVertex3f(topRadius * c, topRadius * s, height);
    }
    glEnd();

    // Bottom and top caps are triangle fans with outward-facing normals.
    if (baseRadius > 0.001f) {
        glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0, 0, -1);
        glVertex3f(0, 0, 0);
        for (int i = slices; i >= 0; --i) {
            const float angle = 2.0f * PI * static_cast<float>(i) / static_cast<float>(slices);
            glVertex3f(baseRadius * std::cos(angle), baseRadius * std::sin(angle), 0.0f);
        }
        glEnd();
    }
    if (topRadius > 0.001f) {
        glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0, 0, 1);
        glVertex3f(0, 0, height);
        for (int i = 0; i <= slices; ++i) {
            const float angle = 2.0f * PI * static_cast<float>(i) / static_cast<float>(slices);
            glVertex3f(topRadius * std::cos(angle), topRadius * std::sin(angle), height);
        }
        glEnd();
    }
    glPopMatrix();
}

void cylinder(const RenderContext& ctx, float x, float y, float z, float radius, float height,
              float r, float g, float b, int slices, float shine) {
    taperedCylinder(ctx, x, y, z, radius, radius, height, r, g, b, slices, shine);
}

void torusRing(const RenderContext& ctx, float x, float y, float z,
               float innerRadius, float outerRadius,
               float r, float g, float b, int sides, int rings, float shine) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    setMaterial(ctx, r, g, b, shine);
    // A torus is a surface of revolution: major ring angle u, tube angle v.
    drawIndexedMesh(torusMesh(outerRadius, innerRadius, sides, rings));
    glPopMatrix();
}

void sphere(const RenderContext& ctx, float x, float y, float z, float sx, float sy, float sz,
            float r, float g, float b, float shine) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);
    setMaterial(ctx, r, g, b, shine);
    // Reuse a unit UV sphere generated from spherical parametric equations.
    drawIndexedMesh(unitSphereMesh());
    glPopMatrix();
}

void glowSphere(const RenderContext& ctx, float x, float y, float z, float radius,
                float r, float g, float b, float haloScale, float haloAlpha) {
    if (ctx.shadowPass) return;
    glDisable(GL_LIGHTING);
    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(x, y, z);
    glutSolidSphere(radius, 12, 10);
    if (haloAlpha > 0.01f && !ctx.wireframe) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glDepthMask(GL_FALSE);
        glColor4f(r, g, b, haloAlpha);
        glutSolidSphere(radius * haloScale, 12, 10);
        glColor4f(r, g, b, haloAlpha * 0.45f);
        glutSolidSphere(radius * haloScale * 1.65f, 12, 10);
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
    }
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

void line3(const RenderContext& ctx, const V3& a, const V3& b, float width,
           float r, float g, float bl) {
    if (ctx.shadowPass) return;
    glDisable(GL_LIGHTING);
    glLineWidth(width);
    glColor3f(r, g, bl);
    glBegin(GL_LINES);
    glVertex3f(a.x, a.y, a.z);
    glVertex3f(b.x, b.y, b.z);
    glEnd();
    glEnable(GL_LIGHTING);
}

void archRing(const RenderContext& ctx, float cx, float baseY, float springY, float z,
              float innerR, float outerR, float r, float g, float b, float depth) {
    const int n = 28;
    const float hd = depth * 0.5f;
    for (int i = 0; i < n; ++i) {
        float a0 = PI * i / n, a1 = PI * (i + 1) / n;
        V3 p0{cx + innerR * std::cos(a0), springY + innerR * std::sin(a0), z + hd};
        V3 p1{cx + outerR * std::cos(a0), springY + outerR * std::sin(a0), z + hd};
        V3 p2{cx + outerR * std::cos(a1), springY + outerR * std::sin(a1), z + hd};
        V3 p3{cx + innerR * std::cos(a1), springY + innerR * std::sin(a1), z + hd};
        float shade = (i % 2 == 0) ? 1.0f : 0.90f;
        quad(ctx, p0, p1, p2, p3, 0, 0, 1, r * shade, g * shade, b * shade, 36);
        // Extruded arch thickness (outer rim & inner soffit)
        V3 p0b{p0.x, p0.y, z - hd}, p1b{p1.x, p1.y, z - hd};
        V3 p2b{p2.x, p2.y, z - hd}, p3b{p3.x, p3.y, z - hd};
        float mx = std::cos((a0 + a1) * 0.5f), my = std::sin((a0 + a1) * 0.5f);
        quad(ctx, p1, p1b, p2b, p2, mx, my, 0, r * 0.85f, g * 0.85f, b * 0.85f, 32);
        quad(ctx, p3, p3b, p0b, p0, -mx, -my, 0, r * 0.80f, g * 0.80f, b * 0.80f, 32);
    }
    box(ctx, cx - innerR - 0.18f, (baseY + springY) * 0.5f, z, 0.36f, springY - baseY, depth, r, g, b);
    box(ctx, cx + innerR + 0.18f, (baseY + springY) * 0.5f, z, 0.36f, springY - baseY, depth, r, g, b);
}

void drawLightBeamCone(const RenderContext& ctx, float x, float y, float z,
                       float bottomRadius, float topRadius, float height,
                       float r, float g, float b, float alpha) {
    if (ctx.shadowPass || ctx.wireframe || alpha <= 0.005f) return;
    const int segs = 20;
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segs; ++i) {
        float a = 2.0f * PI * static_cast<float>(i) / segs;
        float ca = std::cos(a), sa = std::sin(a);
        glColor4f(r, g, b, alpha);
        glVertex3f(x + ca * bottomRadius, y, z + sa * bottomRadius);
        glColor4f(r, g, b, 0.0f);
        glVertex3f(x + ca * topRadius, y + height, z + sa * topRadius);
    }
    glEnd();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

}  // namespace aurelia
