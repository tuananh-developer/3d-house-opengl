#include "stark_residence.hpp"
#include "primitives.hpp"
#include "textures.hpp"
#include <GL/glu.h>
#include <GL/glut.h>
#include <algorithm>
#include <cmath>

namespace aurelia {
namespace {
void ovalSlab(const RenderContext& ctx, float cx, float y, float cz,
              float rx, float rz, float thickness, float r, float g, float b, float shine) {
    constexpr int n = 112;
    setMaterial(ctx, r, g, b, shine);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 1, 0);
    glVertex3f(cx, y, cz);
    for (int i = 0; i <= n; ++i) {
        const float a = -2.0f * PI * i / n;
        glVertex3f(cx + std::cos(a) * rx, y, cz + std::sin(a) * rz);
    }
    glEnd();
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= n; ++i) {
        const float a = 2.0f * PI * i / n;
        glNormal3f(std::cos(a) / rx, 0, std::sin(a) / rz);
        const float x = cx + std::cos(a) * rx, z = cz + std::sin(a) * rz;
        glVertex3f(x, y, z);
        glVertex3f(x, y - thickness, z);
    }
    glEnd();
}

void ovalRing(const RenderContext& ctx, float cx, float y, float cz,
              float rxo, float rzo, float rxi, float rzi,
              float r, float g, float b, float shine) {
    constexpr int n = 112;
    setMaterial(ctx, r, g, b, shine);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= n; ++i) {
        const float a = -2.0f * PI * i / n, c = std::cos(a), s = std::sin(a);
        glNormal3f(c, 0, s);
        glVertex3f(cx + c * rxo, y, cz + s * rzo);
        glVertex3f(cx + c * rxi, y + 0.005f, cz + s * rzi);
    }
    glEnd();
}

void drawCurvedGlass(const RenderContext& ctx, float cx, float cz, float rx, float rz,
                     float yBottom, float yTop, float alpha, bool mullions) {
    if (ctx.shadowPass) return;
    constexpr int panels = 56;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    for (int i = 0; i < panels; ++i) {
        const float a0 = 2.0f * PI * i / panels, a1 = 2.0f * PI * (i + 1) / panels, am = (a0 + a1) * 0.5f;
        const float x0 = cx + std::cos(a0) * rx, x1 = cx + std::cos(a1) * rx;
        const float z0 = cz + std::sin(a0) * rz, z1 = cz + std::sin(a1) * rz;
        quad(ctx, {x0,yBottom,z0}, {x1,yBottom,z1}, {x1,yTop,z1}, {x0,yTop,z0},
             std::cos(am), 0, std::sin(am), 0.18f, 0.38f, 0.48f, 125.0f, alpha);
        if (mullions) cylinder(ctx, x0, yBottom, z0, 0.045f, yTop-yBottom,
                               0.46f, 0.50f, 0.52f, 10, 105.0f);
    }
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void drawFrontGlassWall(const RenderContext& ctx) {
    if (ctx.shadowPass) return;
    const int panels = 18;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    for (int i = 0; i < panels; ++i) {
        const float x0 = -8.9f + 17.8f * i / panels;
        const float x1 = -8.9f + 17.8f * (i + 1) / panels;
        quad(ctx, {x0,0.70f,6.92f}, {x1,0.70f,6.92f}, {x1,4.55f,6.92f}, {x0,4.55f,6.92f},
             0,0,1, 0.17f,0.34f,0.44f, 120.0f,0.25f);
        box(ctx, x0, 2.62f, 6.96f, 0.055f, 3.85f, 0.075f, 0.34f,0.39f,0.42f,95.0f);
        if (i % 3 == 0) {
            quad(ctx, {x0+0.14f,0.90f,6.97f}, {x0+0.34f,0.90f,6.97f},
                 {x1-0.10f,4.35f,6.97f}, {x1-0.28f,4.35f,6.97f},
                 0,0,1, 0.78f,0.90f,0.95f, 120.0f,0.10f);
        }
    }
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void drawSupportPylons(const RenderContext& ctx) {
    for (int side : {-1, 1}) for (int i = 0; i < 2; ++i) {
        glPushMatrix();
        glTranslatef(side * (8.2f + i * 3.0f), 2.35f, 5.0f - i * 1.6f);
        glRotatef(side * (i == 0 ? -13.0f : 12.0f), 0, 0, 1);
        box(ctx,0,0,0,0.86f,5.0f,0.86f,0.73f,0.76f,0.76f,48.0f);
        box(ctx,0,2.0f,0,1.02f,0.18f,1.02f,0.84f,0.86f,0.85f,62.0f);
        glPopMatrix();
    }
}

void drawWorkshop(const RenderContext& ctx) {
    const auto& tex = getTextures();
    texturedBox(ctx, tex.concrete,0.42f,0.0f,0.38f,-0.8f,21.0f,0.42f,13.8f,0.72f,0.75f,0.74f,58.0f);
    texturedBox(ctx, tex.concrete,0.36f,-9.1f,2.45f,-0.7f,2.3f,4.1f,13.0f,0.78f,0.80f,0.79f,48.0f);
    texturedBox(ctx, tex.concrete,0.36f,9.1f,2.45f,-0.7f,2.3f,4.1f,13.0f,0.78f,0.80f,0.79f,48.0f);
    texturedBox(ctx, tex.wood,0.62f,0.0f,4.45f,-6.65f,16.6f,0.18f,1.0f,0.48f,0.31f,0.18f,42.0f);
    for (float x : {-8.0f,-4.0f,0.0f,4.0f,8.0f}) {
        texturedBox(ctx,tex.brushedMetal,0.45f,x,2.35f,6.08f,0.18f,3.65f,0.18f,0.22f,0.25f,0.27f,100.0f);
        box(ctx,x,4.15f,6.08f,0.22f,0.12f,0.22f,0.88f,0.67f,0.34f,110.0f);
    }

    // Experimental roadster parked in the transparent garage.
    box(ctx,-4.8f,0.92f,0.7f,3.55f,0.70f,5.10f,0.48f,0.06f,0.075f,118.0f);
    box(ctx,-4.8f,1.44f,0.45f,2.55f,0.82f,2.65f,0.10f,0.14f,0.18f,120.0f);
    for (float x : {-6.1f,-3.5f}) for (float z : {-1.0f,2.3f}) {
        glPushMatrix();
        glTranslatef(x,0.69f,z);
        glRotatef(90,0,1,0);
        cylinder(ctx,0,0,0,0.43f,0.16f,0.035f,0.04f,0.05f,24,32.0f);
        torusRing(ctx,0,0,0,0.035f,0.25f,0.70f,0.73f,0.76f,8,22,90.0f);
        glPopMatrix();
    }
    box(ctx,-4.8f,0.65f,3.29f,2.5f,0.12f,0.10f,0.95f,0.14f,0.10f,95.0f,0.75f,0.05f,0.03f);

    texturedBox(ctx,tex.wood,0.7f,3.9f,1.18f,-4.0f,5.4f,0.16f,1.6f,0.34f,0.22f,0.13f,48.0f);
    for (int i=0;i<7;++i) {
        const float x=1.7f+i*0.72f;
        box(ctx,x,2.8f,-5.72f,0.48f,1.5f,0.08f,0.055f,0.10f,0.14f,88.0f,0.02f,0.16f,0.24f);
        line3(ctx,{x-0.13f,2.25f,-5.65f},{x+0.13f,3.3f,-5.65f},2.0f,0.24f,0.75f,0.96f);
    }

    // Glowing reactor-inspired display and a red/gold armor silhouette.
    cylinder(ctx,6.0f,0.75f,-1.0f,0.75f,0.22f,0.15f,0.17f,0.19f,32,95.0f);
    torusRing(ctx,6.0f,2.30f,-1.0f,0.055f,0.12f,0.32f,0.83f,1.0f,12,32,110.0f);
    glowSphere(ctx,6.0f,2.30f,-1.0f,0.18f,0.18f,0.80f,1.0f,3.8f,0.62f);
    box(ctx,6.0f,2.85f,-1.0f,0.06f,3.9f,0.06f,0.55f,0.62f,0.64f,100.0f);
    sphere(ctx,6.0f,4.20f,-1.0f,0.43f,0.48f,0.40f,0.70f,0.12f,0.08f,105.0f);
    box(ctx,6.0f,3.10f,-1.0f,1.08f,1.35f,0.65f,0.70f,0.12f,0.08f,105.0f);
    box(ctx,6.0f,3.42f,-1.34f,0.62f,0.48f,0.08f,0.86f,0.62f,0.18f,100.0f);
    glowSphere(ctx,6.0f,3.12f,-1.37f,0.16f,0.20f,0.84f,1.0f,3.0f,0.58f);
    for (int side : {-1,1}) {
        box(ctx,6.0f+side*0.72f,3.05f,-1.0f,0.42f,1.22f,0.48f,0.70f,0.12f,0.08f,102.0f);
        box(ctx,6.0f+side*0.72f,1.95f,-1.0f,0.32f,0.95f,0.42f,0.72f,0.66f,0.24f,95.0f);
        box(ctx,6.0f+side*0.30f,1.32f,-1.0f,0.40f,0.92f,0.48f,0.72f,0.12f,0.08f,100.0f);
    }
    glPushMatrix();
    glTranslatef(3.3f,1.35f,0.8f);
    glRotatef(-24.0f,0,0,1);
    box(ctx,0,0.72f,0,0.18f,1.35f,0.18f,0.46f,0.50f,0.52f,100.0f);
    glRotatef(54.0f,0,0,1);
    box(ctx,0,0.68f,0,0.16f,1.10f,0.16f,0.50f,0.55f,0.57f,100.0f);
    sphere(ctx,0,1.22f,0,0.19f,0.19f,0.19f,0.10f,0.12f,0.14f,95.0f);
    glPopMatrix();
}

void drawLivingRoom(const RenderContext& ctx) {
    const auto& tex=getTextures();
    ovalSlab(ctx,0.0f,5.18f,-0.3f,15.5f,9.2f,0.62f,0.78f,0.80f,0.79f,66.0f);
    texturedBox(ctx,tex.wood,0.55f,0.0f,9.07f,-6.25f,18.2f,0.12f,1.4f,0.55f,0.36f,0.22f,45.0f);
    ovalSlab(ctx,0.0f,9.55f,-0.45f,13.8f,8.25f,0.58f,0.84f,0.86f,0.85f,76.0f);
    ovalRing(ctx,0.0f,9.56f,-0.45f,13.35f,7.82f,12.85f,7.35f,0.96f,0.98f,0.98f,96.0f);
    ovalSlab(ctx,0.0f,10.06f,-0.45f,13.5f,8.0f,0.24f,0.12f,0.15f,0.17f,82.0f);
    ovalRing(ctx,0.0f,9.84f,-0.45f,13.2f,7.72f,12.72f,7.24f,0.52f,0.34f,0.21f,38.0f);
    texturedBox(ctx,tex.concrete,0.38f,-11.65f,7.48f,-0.5f,1.08f,3.55f,12.4f,0.79f,0.81f,0.80f,52.0f);
    texturedBox(ctx,tex.concrete,0.38f,11.65f,7.48f,-0.5f,1.08f,3.55f,12.4f,0.79f,0.81f,0.80f,52.0f);

    texturedBox(ctx,tex.wood,0.75f,-4.8f,5.37f,0.35f,5.8f,0.10f,3.3f,0.55f,0.34f,0.20f,42.0f);
    box(ctx,-4.8f,5.80f,0.15f,4.3f,0.54f,1.42f,0.82f,0.80f,0.76f,24.0f);
    box(ctx,-4.8f,6.24f,-0.35f,4.3f,0.62f,0.20f,0.78f,0.76f,0.72f,24.0f);
    box(ctx,-6.55f,5.80f,0.75f,0.82f,0.50f,2.6f,0.84f,0.82f,0.78f,22.0f);
    box(ctx,-3.05f,5.80f,0.75f,0.82f,0.50f,2.6f,0.84f,0.82f,0.78f,22.0f);
    texturedBox(ctx,tex.marble,0.8f,-4.8f,5.57f,2.10f,2.3f,0.12f,1.25f,0.91f,0.90f,0.86f,92.0f);
    for(float x : {-5.65f,-3.95f}) cylinder(ctx,x,5.18f,2.10f,0.055f,0.36f,0.82f,0.68f,0.40f,12,96.0f);
    texturedBox(ctx,tex.concrete,0.45f,6.2f,5.85f,0.1f,4.6f,0.95f,1.45f,0.68f,0.71f,0.70f,88.0f);
    box(ctx,6.2f,6.42f,0.1f,3.9f,0.06f,1.32f,0.94f,0.95f,0.93f,112.0f);
    box(ctx,0.0f,6.3f,-6.1f,7.3f,1.4f,0.22f,0.08f,0.10f,0.12f,110.0f);
    box(ctx,0.0f,5.92f,-5.94f,2.2f,0.18f,0.10f,1.0f,0.44f,0.14f,42.0f,0.75f,0.23f,0.04f);
    drawCurvedGlass(ctx,0.0f,-0.3f,15.0f,8.9f,5.65f,6.62f,0.14f,false);
    for(float x : {-12.0f,-8.0f,-4.0f,0.0f,4.0f,8.0f,12.0f})
        glowSphere(ctx,x,9.30f,6.65f,0.065f,1.0f,0.78f,0.48f,2.6f,0.27f*ctx.warmLightStrength());
}

void drawFlightDeck(const RenderContext& ctx) {
    const float hx=9.15f, hz=-2.8f, top=10.10f;
    cylinder(ctx,hx,9.88f,hz,3.0f,0.22f,0.20f,0.23f,0.25f,64,75.0f);
    torusRing(ctx,hx,top+0.03f,hz,0.045f,2.48f,0.92f,0.76f,0.28f,14,72,105.0f);
    box(ctx,hx-0.62f,top+0.045f,hz,0.18f,0.035f,1.82f,0.96f,0.80f,0.36f,100.0f,0.45f,0.30f,0.08f);
    box(ctx,hx+0.62f,top+0.045f,hz,0.18f,0.035f,1.82f,0.96f,0.80f,0.36f,100.0f,0.45f,0.30f,0.08f);
    box(ctx,hx,top+0.045f,hz,1.38f,0.035f,0.18f,0.96f,0.80f,0.36f,100.0f,0.45f,0.30f,0.08f);
    const float pulse=0.55f+0.45f*std::sin(ctx.timeSec*2.8f);
    for(int i=0;i<12;++i) {
        const float a=2.0f*PI*i/12.0f;
        glowSphere(ctx,hx+std::cos(a)*2.78f,top+0.11f,hz+std::sin(a)*2.78f,0.075f,
                   (i%2)?0.24f:1.0f,(i%2)?0.86f:0.70f,(i%2)?1.0f:0.20f,2.5f,0.38f*pulse);
    }
    sphere(ctx,hx,top+0.66f,hz,0.78f,0.42f,1.40f,0.12f,0.15f,0.18f,112.0f);
    box(ctx,hx,top+0.76f,hz+0.24f,1.24f,0.18f,0.62f,0.68f,0.15f,0.10f,105.0f);
    for(float side : {-1.0f,1.0f}) {
        cylinder(ctx,hx+side*1.30f,top+0.62f,hz,0.07f,0.24f,0.55f,0.58f,0.60f,12,95.0f);
        glPushMatrix();
        glTranslatef(hx+side*1.30f,top+0.88f,hz);
        glRotatef(ctx.timeSec*(side>0?110.0f:-110.0f),0,1,0);
        box(ctx,0,0,0,3.5f,0.035f,0.13f,0.12f,0.14f,0.16f,90.0f);
        glPopMatrix();
    }
    glowSphere(ctx,hx-0.70f,top+0.62f,hz+0.45f,0.07f,1.0f,0.10f,0.08f,2.8f,0.42f);
    glowSphere(ctx,hx+0.70f,top+0.62f,hz+0.45f,0.07f,0.12f,0.92f,0.40f,2.8f,0.42f);
}

void drawPoolDeck(const RenderContext& ctx) {
    const auto& tex=getTextures();
    texturedBox(ctx,tex.concrete,0.32f,-8.3f,0.10f,11.4f,16.6f,0.20f,7.0f,0.76f,0.78f,0.77f,66.0f);
    texturedBox(ctx,tex.concrete,0.35f,-8.3f,0.28f,11.8f,15.2f,0.24f,5.6f,0.52f,0.58f,0.60f,78.0f);
    texturedBox(ctx,tex.marble,0.48f,-8.3f,0.40f,11.8f,14.5f,0.08f,4.95f,0.60f,0.74f,0.76f,102.0f);
    for(float x : {-15.4f,-11.8f,-8.2f,-4.6f,-1.0f})
        glowSphere(ctx,x,0.48f,14.18f,0.075f,0.30f,0.84f,1.0f,2.8f,ctx.isNight()?0.58f:0.22f);
    box(ctx,-15.1f,0.70f,9.5f,2.0f,0.30f,0.88f,0.84f,0.82f,0.77f,20.0f);
    box(ctx,-12.2f,0.70f,9.5f,2.0f,0.30f,0.88f,0.84f,0.82f,0.77f,20.0f);
}

void drawPoolWater(const RenderContext& ctx) {
    if(ctx.shadowPass) return;
    const float t=ctx.timeSec;
    constexpr float xmin=-15.35f,xmax=-1.25f,zmin=9.45f,zmax=14.05f;
    constexpr int nx=36,nz=18;
    auto wave=[t](float x,float z) {
        return 0.035f*std::sin(x*1.8f+t*2.3f)*std::cos(z*1.5f-t*1.8f)
             +0.014f*std::sin((x+z)*3.2f+t*3.0f);
    };
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glDisable(GL_LIGHTING);
    for(int iz=0;iz<nz;++iz) {
        const float z0=lerp(zmin,zmax,static_cast<float>(iz)/nz);
        const float z1=lerp(zmin,zmax,static_cast<float>(iz+1)/nz);
        glBegin(GL_QUAD_STRIP);
        for(int ix=0;ix<=nx;++ix) {
            const float x=lerp(xmin,xmax,static_cast<float>(ix)/nx);
            const float h=0.5f+wave(x,z0);
            const float highlight=0.5f+0.5f*std::sin(x*2.7f+z0*1.3f+t*2.5f);
            glColor4f(0.025f+0.05f*highlight,0.40f+0.18f*highlight,0.56f+0.20f*highlight,0.88f);
            glVertex3f(x,h,z0);
            glVertex3f(x,0.5f+wave(x,z1),z1);
        }
        glEnd();
    }
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

void drawResidenceStructure(const RenderContext& ctx) {
    const auto& tex=getTextures();
    drawWorkshop(ctx);
    drawSupportPylons(ctx);
    drawPoolDeck(ctx);
    drawLivingRoom(ctx);

    texturedBox(ctx,tex.concrete,0.36f,-13.0f,3.05f,-0.3f,1.2f,5.0f,8.4f,0.76f,0.78f,0.77f,54.0f);
    texturedBox(ctx,tex.concrete,0.36f,13.0f,3.05f,-0.3f,1.2f,5.0f,8.4f,0.76f,0.78f,0.77f,54.0f);
    cylinder(ctx,0.0f,0.7f,-6.3f,1.55f,4.2f,0.70f,0.73f,0.72f,48,55.0f);

    glPushMatrix();
    glTranslatef(-1.8f,9.95f,-1.0f);
    glScalef(3.2f,0.28f,2.15f);
    setMaterial(ctx,0.10f,0.15f,0.18f,110.0f);
    glutSolidSphere(1.0,48,24);
    glPopMatrix();
    ovalRing(ctx,-1.8f,10.02f,-1.0f,3.55f,2.45f,3.15f,2.05f,0.74f,0.80f,0.82f,105.0f);
    for(int i=0;i<36;++i) {
        const float a=2.0f*PI*i/36.0f;
        glowSphere(ctx,std::cos(a)*13.15f,9.84f,-0.45f+std::sin(a)*7.76f,0.055f,
                   1.0f,0.78f,0.52f,2.3f,0.22f*ctx.warmLightStrength());
    }
    drawFlightDeck(ctx);
}
} // namespace

void drawStarkResidenceOpaque(const RenderContext& ctx) {
    drawResidenceStructure(ctx);
}
void drawStarkResidenceShadowCasters(const RenderContext& ctx) {
    if(ctx.shadowPass) drawResidenceStructure(ctx);
}
void drawStarkResidenceTransparent(const RenderContext& ctx) {
    if(ctx.shadowPass) return;
    drawFrontGlassWall(ctx);
    drawCurvedGlass(ctx,0.0f,-0.3f,12.35f,7.18f,5.72f,9.40f,0.23f,true);
    drawCurvedGlass(ctx,0.0f,-0.3f,15.0f,8.9f,5.65f,6.62f,0.14f,false);
    drawPoolWater(ctx);
}
} // namespace aurelia
