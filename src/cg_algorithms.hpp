#pragma once

#include "cg_math.hpp"

#include <cstdint>
#include <functional>
#include <vector>

namespace aurelia::cg {

struct Pixel {
    int x = 0;
    int y = 0;
    bool operator==(const Pixel& other) const { return x == other.x && y == other.y; }
};

std::vector<Pixel> bresenhamLine(int x0, int y0, int x1, int y1);
std::vector<Pixel> midpointCircle(int radius);
std::vector<Pixel> midpointEllipse(int radiusX, int radiusY);

struct Rect2 {
    float left = 0.0f;
    float bottom = 0.0f;
    float right = 1.0f;
    float top = 1.0f;
};

// Cohen-Sutherland: modifies the segment to its visible part; false means rejected.
bool clipCohenSutherland(Vec2& start, Vec2& end, const Rect2& window);

struct RGB { float r = 0.0f, g = 0.0f, b = 0.0f; };
struct CMY { float c = 0.0f, m = 0.0f, y = 0.0f; };
struct HSV { float h = 0.0f, s = 0.0f, v = 0.0f; };  // hue in degrees
struct HSL { float h = 0.0f, s = 0.0f, l = 0.0f; };  // hue in degrees
struct XYZ { float x = 0.0f, y = 0.0f, z = 0.0f; };
struct Chromaticity { float x = 0.0f, y = 0.0f, z = 0.0f; };

CMY rgbToCmy(RGB rgb);
RGB cmyToRgb(CMY cmy);
HSV rgbToHsv(RGB rgb);
RGB hsvToRgb(HSV hsv);
HSL rgbToHsl(RGB rgb);
RGB hslToRgb(HSL hsl);
XYZ rgbToXyz(RGB srgb);
RGB xyzToRgb(XYZ xyz);
Chromaticity xyzToChromaticity(XYZ xyz);

struct Vertex {
    Vec3 position;
    Vec3 normal;
};

struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<std::uint32_t> indices;
};

Mesh makeUvSphere(float radius, int slices, int stacks);
Mesh makeTorus(float majorRadius, float minorRadius, int majorSegments, int minorSegments);
Vec3 evaluateBezier(const std::vector<Vec3>& controlPoints, float t);
std::vector<Vec3> sampleBezier(const std::vector<Vec3>& controlPoints, int segments);
Mesh makeBezierPatch(const std::vector<std::vector<Vec3>>& controlGrid, int stepsU, int stepsV);
Mesh makeRuledSurface(const std::function<Vec3(float)>& firstBoundary,
                      const std::function<Vec3(float)>& secondBoundary,
                      int stepsU, int stepsV);
Mesh makeSurfaceOfRevolution(const std::function<Vec2(float)>& radiusHeightProfile,
                             int profileSegments, int aroundSegments);

// Back-face test for a triangle and a viewpoint. The triangle is culled when
// its normal points away from the eye (consistent with CCW front faces).
bool isBackFacing(Vec3 a, Vec3 b, Vec3 c, Vec3 eye);

Vec3 shadeLambert(RGB albedo, Vec3 normal, Vec3 lightDirection,
                  RGB ambientLight, RGB directLight, float diffuseCoefficient);
Vec3 shadePhong(RGB albedo, RGB specularColor, Vec3 normal, Vec3 lightDirection,
                Vec3 viewDirection, RGB ambientLight, RGB directLight,
                float diffuseCoefficient, float specularCoefficient, float shininess);

// CPU reference for the depth comparison performed by the GPU depth buffer.
class DepthBuffer {
public:
    DepthBuffer(int width, int height);
    void clear(float depth = 1.0f);
    bool testAndSet(int x, int y, float depth);
    float at(int x, int y) const;
    int width() const { return width_; }
    int height() const { return height_; }

private:
    int width_;
    int height_;
    std::vector<float> depths_;
};

}  // namespace aurelia::cg
