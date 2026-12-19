#pragma once

#include "math_types.hpp"
#include <GL/gl.h>

namespace aurelia {

void setMaterial(const RenderContext& ctx, float r, float g, float b, float shine = 32.0f,
                 float er = 0.0f, float eg = 0.0f, float eb = 0.0f, float alpha = 1.0f);

void box(const RenderContext& ctx, float x, float y, float z, float w, float h, float d,
         float r, float g, float b, float shine = 28.0f,
         float er = 0.0f, float eg = 0.0f, float eb = 0.0f);

void texturedBox(const RenderContext& ctx, GLuint tex, float uvScale,
                 float x, float y, float z, float w, float h, float d,
                 float r, float g, float b, float shine = 28.0f);

void quad(const RenderContext& ctx, const V3& a, const V3& b, const V3& c, const V3& d,
          float nx, float ny, float nz, float r, float g, float bl,
          float shine = 28.0f, float alpha = 1.0f);

void texturedQuad(const RenderContext& ctx, GLuint tex, float u0, float v0, float u1, float v1,
                  const V3& a, const V3& b, const V3& c, const V3& d,
                  float nx, float ny, float nz, float r, float g, float bl,
                  float shine = 28.0f, float alpha = 1.0f);

void triangle(const RenderContext& ctx, const V3& a, const V3& b, const V3& c,
              float nx, float ny, float nz, float r, float g, float bl, float shine = 24.0f);

void cylinder(const RenderContext& ctx, float x, float y, float z, float radius, float height,
              float r, float g, float b, int slices = 20, float shine = 30.0f);

void taperedCylinder(const RenderContext& ctx, float x, float y, float z,
                     float baseRadius, float topRadius, float height,
                     float r, float g, float b, int slices = 20, float shine = 30.0f);

void torusRing(const RenderContext& ctx, float x, float y, float z,
               float innerRadius, float outerRadius,
               float r, float g, float b, int sides = 14, int rings = 28, float shine = 55.0f);

void sphere(const RenderContext& ctx, float x, float y, float z, float sx, float sy, float sz,
            float r, float g, float b, float shine = 28.0f);

void glowSphere(const RenderContext& ctx, float x, float y, float z, float radius,
                float r, float g, float b, float haloScale = 2.4f, float haloAlpha = 0.24f);

void line3(const RenderContext& ctx, const V3& a, const V3& b, float width,
           float r, float g, float bl);

void archRing(const RenderContext& ctx, float cx, float baseY, float springY, float z,
              float innerR, float outerR, float r, float g, float b, float depth = 0.34f);

void drawLightBeamCone(const RenderContext& ctx, float x, float y, float z,
                       float bottomRadius, float topRadius, float height,
                       float r, float g, float b, float alpha);

}  // namespace aurelia
