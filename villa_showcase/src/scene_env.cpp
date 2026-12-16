#include "scene_env.hpp"
#include "stark_environment.hpp"

#include <GL/glut.h>
#include <GL/glu.h>
#include <algorithm>
#include <cmath>

namespace aurelia {
namespace {

void skyColorAt(const RenderContext& ctx, float t, float& r, float& g, float& b) {
    static const float day[4][3] = {
        {0.78f,0.88f,0.94f}, {0.52f,0.76f,0.90f},
        {0.29f,0.58f,0.85f}, {0.13f,0.35f,0.68f}
    };
    static const float sunset[4][3] = {
        {0.98f,0.62f,0.34f}, {0.90f,0.43f,0.42f},
        {0.44f,0.28f,0.50f}, {0.11f,0.13f,0.29f}
    };
    static const float night[4][3] = {
        {0.06f,0.10f,0.20f}, {0.035f,0.065f,0.145f},
        {0.02f,0.038f,0.095f}, {0.01f,0.018f,0.055f}
    };
    const float (*stops)[3] = day;
    if (ctx.mode == LightingMode::Sunset) stops = sunset;
    else if (ctx.mode == LightingMode::Evening) stops = night;

    const float scaled = clamp01(t) * 3.0f;
    const int index = std::min(2, static_cast<int>(scaled));
    const float blend = smoothstep(scaled - static_cast<float>(index));
    r = lerp(stops[index][0], stops[index + 1][0], blend);
    g = lerp(stops[index][1], stops[index + 1][1], blend);
    b = lerp(stops[index][2], stops[index + 1][2], blend);
}

void softSkyEllipse(float cx, float cy, float rx, float ry, float alpha,
                    float red, float green, float blue) {
    constexpr int segments = 56;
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
    if (ctx.mode == LightingMode::Daylight) {
        const float sx = width * 0.79f, sy = height * 0.81f;
        softSkyEllipse(sx,sy,width*0.15f,height*0.20f,0.11f,1.0f,0.94f,0.76f);
        softSkyEllipse(sx,sy,width*0.068f,height*0.092f,0.19f,1.0f,0.97f,0.88f);
        softSkyEllipse(sx,sy,width*0.021f,width*0.021f,0.74f,1.0f,0.99f,0.94f);
    } else if (ctx.mode == LightingMode::Sunset) {
        const float sx = width * 0.76f, sy = height * 0.33f;
        softSkyEllipse(sx,sy,width*0.26f,height*0.30f,0.24f,1.0f,0.52f,0.20f);
        softSkyEllipse(sx,sy,width*0.12f,height*0.15f,0.36f,1.0f,0.76f,0.40f);
        softSkyEllipse(sx,sy,width*0.034f,width*0.034f,0.92f,1.0f,0.94f,0.76f);
    } else {
        glPointSize(2.0f);
        glBegin(GL_POINTS);
        for (int i = 0; i < 220; ++i) {
            const float hx = hash2D(i,11), hy = hash2D(i,37);
            const float phase = hash2D(i,73) * 6.28f;
            const float twinkle = 0.42f + 0.58f * (0.5f + 0.5f * std::sin(ctx.timeSec*1.9f+phase));
            const float brightness = (0.35f + 0.65f * hash2D(i,91)) * twinkle;
            glColor4f(0.88f,0.93f,1.0f,brightness);
            glVertex2f(width*hx,height*(0.26f+0.72f*hy));
        }
        glEnd();
        const float mx=width*0.80f,my=height*0.79f;
        softSkyEllipse(mx,my,width*0.12f,height*0.16f,0.13f,0.56f,0.70f,0.95f);
        softSkyEllipse(mx,my,width*0.048f,height*0.064f,0.24f,0.80f,0.88f,1.0f);
        softSkyEllipse(mx,my,width*0.020f,width*0.020f,0.94f,0.96f,0.98f,1.0f);
    }
}

} // namespace

void drawSkyAndBackdrop(const RenderContext& ctx) {
    GLint viewport[4] = {0,0,1440,960};
    glGetIntegerv(GL_VIEWPORT,viewport);
    const float width=static_cast<float>(std::max(1,viewport[2]));
    const float height=static_cast<float>(std::max(1,viewport[3]));

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glShadeModel(GL_SMOOTH);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0,width,0.0,height);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glBegin(GL_QUAD_STRIP);
    for(int y=0;y<=static_cast<int>(height);y+=6) {
        float r,g,b;
        skyColorAt(ctx,static_cast<float>(y)/height,r,g,b);
        glColor3f(r,g,b);
        glVertex2f(0.0f,static_cast<float>(y));
        glVertex2f(width,static_cast<float>(y));
    }
    glEnd();

    glBegin(GL_QUAD_STRIP);
    for(int y=0;y<=static_cast<int>(height*0.25f);y+=6) {
        const float t=static_cast<float>(y)/(height*0.25f);
        const float alpha=(ctx.isNight()?0.06f:0.16f)*(1.0f-t);
        if(ctx.isSunset()) glColor4f(0.98f,0.68f,0.42f,alpha);
        else if(ctx.isNight()) glColor4f(0.14f,0.22f,0.36f,alpha);
        else glColor4f(0.84f,0.91f,0.94f,alpha);
        glVertex2f(0.0f,static_cast<float>(y));
        glVertex2f(width,static_cast<float>(y));
    }
    glEnd();

    drawSunOrMoon(ctx,width,height);
    const float drift1=std::fmod(ctx.timeSec*4.5f,width*1.3f)-width*0.15f;
    const float drift2=std::fmod(ctx.timeSec*2.8f+width*0.45f,width*1.3f)-width*0.15f;
    const float drift3=std::fmod(ctx.timeSec*3.5f+width*0.85f,width*1.3f)-width*0.15f;
    if(ctx.mode==LightingMode::Daylight) {
        softCloudBank(drift1,height*0.77f,width*0.16f,height*0.050f,0.22f,
                      0.99f,0.995f,1.0f,0.50f,0.62f,0.74f);
        softCloudBank(drift2,height*0.88f,width*0.12f,height*0.036f,0.16f,
                      0.99f,0.995f,1.0f,0.52f,0.64f,0.76f);
        softCloudBank(drift3,height*0.64f,width*0.14f,height*0.042f,0.18f,
                      0.98f,0.99f,1.0f,0.50f,0.62f,0.72f);
    } else if(ctx.mode==LightingMode::Sunset) {
        softCloudBank(drift1,height*0.74f,width*0.17f,height*0.052f,0.24f,
                      1.0f,0.76f,0.58f,0.44f,0.24f,0.38f);
        softCloudBank(drift2,height*0.85f,width*0.13f,height*0.038f,0.18f,
                      0.98f,0.68f,0.56f,0.36f,0.20f,0.34f);
        softCloudBank(drift3,height*0.58f,width*0.15f,height*0.044f,0.20f,
                      1.0f,0.82f,0.52f,0.48f,0.28f,0.36f);
    } else {
        softCloudBank(drift1,height*0.76f,width*0.16f,height*0.045f,0.10f,
                      0.18f,0.25f,0.38f,0.06f,0.09f,0.16f);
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
    drawStarkEnvironmentOpaque(ctx);
}
void drawEnvironmentShadowCasters(const RenderContext& ctx) {
    drawStarkEnvironmentShadowCasters(ctx);
}
void drawEnvironmentTransparent(const RenderContext& ctx) {
    drawStarkEnvironmentTransparent(ctx);
}

} // namespace aurelia
