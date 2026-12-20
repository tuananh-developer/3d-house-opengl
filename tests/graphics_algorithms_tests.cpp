#include "cg_algorithms.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

using namespace aurelia::cg;

namespace {
int failures = 0;

void expect(bool condition, const std::string& message) {
    if (!condition) {
        ++failures;
        std::cerr << "[FAIL] " << message << '\n';
    }
}

bool near(float a, float b, float tolerance = 1.0e-4f) {
    return std::abs(a - b) <= tolerance;
}
}  // namespace

int main() {
    const Mat4 moved = Mat4::translation(3, 4, 5) * Mat4::scale(2, 2, 2);
    const Vec3 transformed = transformPoint(moved, {1, 1, 1});
    expect(near(transformed.x, 5) && near(transformed.y, 6) && near(transformed.z, 7),
           "4x4 affine transformation order");

    const Mat4 view = Mat4::lookAt({0, 0, 5}, {0, 0, 0}, {0, 1, 0});
    const Vec3 eyeInView = transformPoint(view, {0, 0, 5});
    expect(near(eyeInView.x, 0) && near(eyeInView.y, 0) && near(eyeInView.z, 0),
           "lookAt maps eye to camera origin");

    const Mat4 projection = Mat4::perspective(45.0f * 3.14159265f / 180.0f, 1.0f, 1.0f, 10.0f);
    const Vec3 nearNdc = transformPoint(projection, {0, 0, -1});
    const Vec3 farNdc = transformPoint(projection, {0, 0, -10});
    expect(near(nearNdc.z, -1) && near(farNdc.z, 1), "perspective maps near/far to OpenGL NDC");
    expect(near(transformPoint(Mat4::rotationZ(3.14159265f / 2.0f), {1, 0, 0}).y, 1),
           "4x4 Z rotation");

    const Vec2 transformed2d = transformPoint(
        Mat3::translation(10, 0) * Mat3::rotation(3.14159265f / 2.0f), {1, 0});
    expect(near(transformed2d.x, 10) && near(transformed2d.y, 1),
           "2D homogeneous transform composition");

    const auto line = bresenhamLine(0, 0, 5, 2);
    expect(line.size() == 6 && line.front() == Pixel{0, 0} && line.back() == Pixel{5, 2},
           "Bresenham line includes both endpoints");
    const auto steepLine = bresenhamLine(2, 1, 0, 7);
    expect(steepLine.size() == 7 && steepLine.front() == Pixel{2, 1} &&
           steepLine.back() == Pixel{0, 7}, "Bresenham handles steep negative-x octant");

    const auto circle = midpointCircle(5);
    bool hasEast = false, hasNorth = false;
    for (const Pixel p : circle) {
        if (p == Pixel{5, 0}) hasEast = true;
        if (p == Pixel{0, 5}) hasNorth = true;
    }
    expect(hasEast && hasNorth, "midpoint circle emits eight-way symmetric points");
    const auto ellipse = midpointEllipse(7, 3);
    expect(!ellipse.empty() && std::find(ellipse.begin(), ellipse.end(), Pixel{7, 0}) != ellipse.end(),
           "midpoint ellipse reaches horizontal extrema");

    Vec2 clippedA{-5, 5}, clippedB{15, 5};
    expect(clipCohenSutherland(clippedA, clippedB, {0, 0, 10, 10}) &&
           near(clippedA.x, 0) && near(clippedB.x, 10), "Cohen-Sutherland clips a crossing segment");
    Vec2 rejectedA{-5, 12}, rejectedB{15, 12};
    expect(!clipCohenSutherland(rejectedA, rejectedB, {0, 0, 10, 10}),
           "Cohen-Sutherland rejects a segment outside one common region");

    const RGB source{0.18f, 0.52f, 0.81f};
    const RGB fromHsv = hsvToRgb(rgbToHsv(source));
    const RGB fromHsl = hslToRgb(rgbToHsl(source));
    const RGB fromXyz = xyzToRgb(rgbToXyz(source));
    const RGB fromCmy = cmyToRgb(rgbToCmy(source));
    expect(near(source.r, fromHsv.r) && near(source.g, fromHsv.g) && near(source.b, fromHsv.b),
           "RGB <-> HSV round trip");
    expect(near(source.r, fromHsl.r) && near(source.g, fromHsl.g) && near(source.b, fromHsl.b),
           "RGB <-> HSL round trip");
    expect(near(source.r, fromXyz.r, 2.0e-3f) && near(source.g, fromXyz.g, 2.0e-3f) &&
           near(source.b, fromXyz.b, 2.0e-3f), "sRGB <-> CIE XYZ (D65) round trip");
    expect(near(source.r, fromCmy.r) && near(source.g, fromCmy.g) && near(source.b, fromCmy.b),
           "RGB <-> CMY round trip");
    const Chromaticity white = xyzToChromaticity({0.95047f, 1.0f, 1.08883f});
    expect(near(white.x + white.y + white.z, 1.0f), "CIE chromaticity coordinates normalize to one");

    const std::vector<Vec3> controls{{0, 0, 0}, {1, 2, 0}, {2, 0, 0}};
    const Vec3 midpoint = evaluateBezier(controls, 0.5f);
    expect(near(midpoint.x, 1) && near(midpoint.y, 1), "De Casteljau evaluates a quadratic Bezier curve");
    expect(sampleBezier(controls, 8).size() == 9, "Bezier curve sampling includes both endpoints");

    const Mesh sphere = makeUvSphere(1.0f, 12, 8);
    const Mesh torus = makeTorus(3.0f, 0.5f, 12, 8);
    expect(!sphere.vertices.empty() && sphere.indices.size() == 12u * 8u * 6u,
           "parametric UV sphere mesh topology");
    expect(!torus.vertices.empty() && torus.indices.size() == 12u * 8u * 6u,
           "parametric torus mesh topology");

    const std::vector<std::vector<Vec3>> patchControls{
        {{0, 0, 0}, {0, 1, 0}},
        {{1, 0, 0}, {1, 1, 1}}
    };
    const Mesh patch = makeBezierPatch(patchControls, 4, 4);
    expect(patch.vertices.size() == 25 && patch.indices.size() == 96,
           "Bezier patch is tessellated into a triangle mesh");

    const Mesh ruled = makeRuledSurface(
        [](float u) { return Vec3{u, 0, 0}; },
        [](float u) { return Vec3{u, 0, 2}; }, 4, 3);
    expect(ruled.vertices.size() == 20, "ruled surface mesh generation");

    const Mesh revolution = makeSurfaceOfRevolution(
        [](float t) { return Vec2{1.0f, t * 2.0f}; }, 4, 8);
    expect(revolution.vertices.size() == 45, "surface of revolution mesh generation");

    expect(!isBackFacing({-1, -1, 0}, {1, -1, 0}, {0, 1, 0}, {0, 0, 2}),
           "front-facing triangle is retained");
    expect(isBackFacing({-1, -1, 0}, {0, 1, 0}, {1, -1, 0}, {0, 0, 2}),
           "reversed triangle is classified as a back face");

    const Vec3 lambert = shadeLambert({1, 1, 1}, {0, 0, 1}, {0, 0, 1},
                                      {0.1f, 0.1f, 0.1f}, {1, 1, 1}, 0.8f);
    expect(near(lambert.x, 0.9f), "Lambert ambient + diffuse illumination");
    const Vec3 phong = shadePhong({0.7f, 0.7f, 0.7f}, {1, 1, 1}, {0, 0, 1},
                                  {0, 0, 1}, {0, 0, 1}, {0.1f, 0.1f, 0.1f},
                                  {1, 1, 1}, 0.8f, 0.5f, 24.0f);
    expect(phong.x > lambert.x, "Phong adds a specular highlight");

    DepthBuffer depth(2, 2);
    expect(depth.testAndSet(0, 0, 0.7f), "depth buffer accepts first fragment");
    expect(!depth.testAndSet(0, 0, 0.8f), "depth buffer rejects farther fragment");
    expect(depth.testAndSet(0, 0, 0.2f) && near(depth.at(0, 0), 0.2f),
           "depth buffer replaces stored depth with nearer fragment");

    if (failures != 0) {
        std::cerr << failures << " graphics algorithm test(s) failed.\n";
        return EXIT_FAILURE;
    }
    std::cout << "All graphics algorithm tests passed.\n";
    return EXIT_SUCCESS;
}
