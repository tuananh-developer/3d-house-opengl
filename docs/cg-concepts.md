# VKU Computer Graphics — implementation map

This document maps the course topics supplied with the project to concrete code.
It distinguishes what AURELIA calculates itself from what remains the responsibility
of the OpenGL compatibility pipeline.

## Synthetic camera, transforms and viewing pipeline (CG.2 / CG.4)

| Topic | Implementation |
|---|---|
| Homogeneous 2D transforms: translation, scale, rotation and shear | src/cg_math.hpp — Mat3 |
| 3D affine transforms: translation, scale and X/Y/Z or arbitrary-axis rotation | src/cg_math.hpp — Mat4 |
| Synthetic camera / viewing transform | Mat4::lookAt builds the view matrix from eye, target and up |
| Perspective and orthographic projection | Mat4::perspective and Mat4::orthographic |
| World/view/clip/device mapping | transformPoint and ndcToDevice |
| Live render integration | src/main.cpp uploads hand-built view and perspective matrices with glLoadMatrixf |

Matrices use column-major storage and column vectors because that matches OpenGL.
The VKU slide convention uses row vectors; the corresponding matrices are transposes,
so the represented geometric transforms are equivalent.

## Rasterization, clipping and 2D transforms (CG.3)

- bresenhamLine: integer error-term line rasterization for all octants.
- midpointCircle and midpointEllipse: midpoint decision algorithms with symmetry.
- clipCohenSutherland: four-bit outcodes and iterative boundary intersections.
- Mat3: homogeneous 2D translation, scale, rotation and shear.

These are CPU reference algorithms for learning and tests. The displayed villa scene
continues to use OpenGL drawing calls rather than replacing the GPU rasterizer.

## Color models (CG.1 / CG.2 supporting theory)

- RGB ↔ CMY (subtractive complement).
- RGB ↔ HSV and HSL (hue is expressed in degrees; S/V/L are normalized to [0, 1]).
- sRGB ↔ CIE XYZ using the sRGB/D65 matrices, with transfer-function linearization.
- XYZ → normalized CIE chromaticity (x, y, z).

The code does not claim that a display's RGB gamut covers all visible colors, nor does
it implement a printer-specific CMYK profile or full color-management pipeline.

## Curves and surfaces (CG.5)

- evaluateBezier uses De Casteljau linear interpolation.
- sampleBezier creates a polyline approximation.
- makeBezierPatch tessellates a tensor-product Bézier surface.
- makeRuledSurface and makeSurfaceOfRevolution generate parametric triangle meshes.
- makeUvSphere, makeTorus and the tapered-cylinder primitive generate common surfaces
  using trigonometric equations.

The sphere and torus meshes are used by the villa renderer; the general Bézier/ruled/
revolution builders are reusable examples and regression-tested.

## Visibility and illumination (CG.6)

- isBackFacing: object-space back-face classification using cross and dot products.
- DepthBuffer: CPU reference for the nearest-depth test (newDepth < storedDepth).
- shadeLambert and shadePhong: ambient + diffuse and ambient + diffuse + specular terms.

AURELIA's live frame still uses OpenGL's GPU depth buffer (GL_DEPTH_TEST) and its
fixed-function lighting/material state. Its projected ground shadow matrix is already
calculated manually in src/main.cpp. The new CPU functions make the course formulas
inspectable and independently testable; they are not a replacement software renderer
or a custom z-buffered rasterization pipeline.

## Build and verify

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure
