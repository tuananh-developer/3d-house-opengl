#include "cg_algorithms.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <tuple>

namespace aurelia::cg {
namespace {

constexpr float kEpsilon = 1.0e-6f;

RGB clampRgb(RGB color) {
    return {clamp01(color.r), clamp01(color.g), clamp01(color.b)};
}

float hueToRgb(float p, float q, float t) {
    if (t < 0.0f) t += 1.0f;
    if (t > 1.0f) t -= 1.0f;
    if (t < 1.0f / 6.0f) return p + (q - p) * 6.0f * t;
    if (t < 1.0f / 2.0f) return q;
    if (t < 2.0f / 3.0f) return p + (q - p) * (2.0f / 3.0f - t) * 6.0f;
    return p;
}

int outCode(Vec2 point, const Rect2& window) {
    constexpr int inside = 0;
    constexpr int left = 1;
    constexpr int right = 2;
    constexpr int bottom = 4;
    constexpr int top = 8;

    int code = inside;
    if (point.x < window.left) code |= left;
    else if (point.x > window.right) code |= right;
    if (point.y < window.bottom) code |= bottom;
    else if (point.y > window.top) code |= top;
    return code;
}

template <typename Surface>
Mesh buildSurfaceGrid(Surface&& surface, int stepsU, int stepsV, bool reverseNormal = false) {
    if (stepsU < 1 || stepsV < 1) throw std::invalid_argument("Surface tessellation steps must be positive");

    Mesh mesh;
    mesh.vertices.reserve(static_cast<std::size_t>((stepsU + 1) * (stepsV + 1)));
    mesh.indices.reserve(static_cast<std::size_t>(stepsU * stepsV * 6));

    const float epsilonU = 1.0f / static_cast<float>(std::max(stepsU * 100, 1000));
    const float epsilonV = 1.0f / static_cast<float>(std::max(stepsV * 100, 1000));

    for (int i = 0; i <= stepsU; ++i) {
        const float u = static_cast<float>(i) / static_cast<float>(stepsU);
        for (int j = 0; j <= stepsV; ++j) {
            const float v = static_cast<float>(j) / static_cast<float>(stepsV);
            const Vec3 position = surface(u, v);
            const float u0 = std::max(0.0f, u - epsilonU);
            const float u1 = std::min(1.0f, u + epsilonU);
            const float v0 = std::max(0.0f, v - epsilonV);
            const float v1 = std::min(1.0f, v + epsilonV);
            const Vec3 tangentU = surface(u1, v) - surface(u0, v);
            const Vec3 tangentV = surface(u, v1) - surface(u, v0);
            Vec3 normal = reverseNormal ? cross(tangentV, tangentU) : cross(tangentU, tangentV);
            mesh.vertices.push_back({position, normalized(normal)});
        }
    }

    const std::uint32_t rowStride = static_cast<std::uint32_t>(stepsV + 1);
    for (int i = 0; i < stepsU; ++i) {
        for (int j = 0; j < stepsV; ++j) {
            const std::uint32_t a = static_cast<std::uint32_t>(i) * rowStride + static_cast<std::uint32_t>(j);
            const std::uint32_t b = a + rowStride;
            const std::uint32_t c = b + 1;
            const std::uint32_t d = a + 1;
            if (reverseNormal) {
                mesh.indices.insert(mesh.indices.end(), {a, d, c, a, c, b});
            } else {
                mesh.indices.insert(mesh.indices.end(), {a, b, c, a, c, d});
            }
        }
    }
    return mesh;
}

Vec3 rgbToVec3(RGB color) { return {color.r, color.g, color.b}; }

}  // namespace

std::vector<Pixel> bresenhamLine(int x0, int y0, int x1, int y1) {
    std::vector<Pixel> pixels;
    const int dx = std::abs(x1 - x0);
    const int sx = x0 < x1 ? 1 : -1;
    const int dy = -std::abs(y1 - y0);
    const int sy = y0 < y1 ? 1 : -1;
    int error = dx + dy;

    while (true) {
        pixels.push_back({x0, y0});
        if (x0 == x1 && y0 == y1) break;
        const int twiceError = 2 * error;
        if (twiceError >= dy) {
            error += dy;
            x0 += sx;
        }
        if (twiceError <= dx) {
            error += dx;
            y0 += sy;
        }
    }
    return pixels;
}

std::vector<Pixel> midpointCircle(int radius) {
    if (radius < 0) throw std::invalid_argument("Circle radius cannot be negative");
    std::vector<Pixel> pixels;
    auto addEight = [&pixels](int x, int y) {
        pixels.insert(pixels.end(), {
            { x,  y}, { y,  x}, {-y,  x}, {-x,  y},
            {-x, -y}, {-y, -x}, { y, -x}, { x, -y}
        });
    };

    int x = 0;
    int y = radius;
    int decision = 1 - radius;
    while (x <= y) {
        addEight(x, y);
        ++x;
        if (decision < 0) {
            decision += 2 * x + 1;
        } else {
            --y;
            decision += 2 * (x - y) + 1;
        }
    }
    std::sort(pixels.begin(), pixels.end(), [](Pixel a, Pixel b) {
        return a.x == b.x ? a.y < b.y : a.x < b.x;
    });
    pixels.erase(std::unique(pixels.begin(), pixels.end()), pixels.end());
    return pixels;
}

std::vector<Pixel> midpointEllipse(int radiusX, int radiusY) {
    if (radiusX < 0 || radiusY < 0) throw std::invalid_argument("Ellipse radii cannot be negative");
    if (radiusX == 0 && radiusY == 0) return {{0, 0}};
    if (radiusX == 0) return bresenhamLine(0, -radiusY, 0, radiusY);
    if (radiusY == 0) return bresenhamLine(-radiusX, 0, radiusX, 0);

    std::vector<Pixel> pixels;
    auto addFour = [&pixels](int x, int y) {
        pixels.insert(pixels.end(), {{x, y}, {-x, y}, {x, -y}, {-x, -y}});
    };

    const double rx2 = static_cast<double>(radiusX) * radiusX;
    const double ry2 = static_cast<double>(radiusY) * radiusY;
    int x = 0;
    int y = radiusY;
    double dx = 0.0;
    double dy = 2.0 * rx2 * y;
    double decision1 = ry2 - rx2 * radiusY + 0.25 * rx2;

    while (dx < dy) {
        addFour(x, y);
        ++x;
        dx += 2.0 * ry2;
        if (decision1 < 0.0) {
            decision1 += ry2 + dx;
        } else {
            --y;
            dy -= 2.0 * rx2;
            decision1 += ry2 + dx - dy;
        }
    }

    double decision2 = ry2 * (x + 0.5) * (x + 0.5) +
                       rx2 * (y - 1.0) * (y - 1.0) - rx2 * ry2;
    while (y >= 0) {
        addFour(x, y);
        --y;
        dy -= 2.0 * rx2;
        if (decision2 > 0.0) {
            decision2 += rx2 - dy;
        } else {
            ++x;
            dx += 2.0 * ry2;
            decision2 += rx2 - dy + dx;
        }
    }

    std::sort(pixels.begin(), pixels.end(), [](Pixel a, Pixel b) {
        return a.x == b.x ? a.y < b.y : a.x < b.x;
    });
    pixels.erase(std::unique(pixels.begin(), pixels.end()), pixels.end());
    return pixels;
}

bool clipCohenSutherland(Vec2& start, Vec2& end, const Rect2& window) {
    if (window.left > window.right || window.bottom > window.top) return false;

    int codeStart = outCode(start, window);
    int codeEnd = outCode(end, window);

    for (int iteration = 0; iteration < 16; ++iteration) {
        if ((codeStart | codeEnd) == 0) return true;
        if ((codeStart & codeEnd) != 0) return false;

        const int outside = codeStart != 0 ? codeStart : codeEnd;
        float x = 0.0f;
        float y = 0.0f;
        if ((outside & 8) != 0) {
            if (std::abs(end.y - start.y) <= kEpsilon) return false;
            y = window.top;
            x = start.x + (end.x - start.x) * (window.top - start.y) / (end.y - start.y);
        } else if ((outside & 4) != 0) {
            if (std::abs(end.y - start.y) <= kEpsilon) return false;
            y = window.bottom;
            x = start.x + (end.x - start.x) * (window.bottom - start.y) / (end.y - start.y);
        } else if ((outside & 2) != 0) {
            if (std::abs(end.x - start.x) <= kEpsilon) return false;
            x = window.right;
            y = start.y + (end.y - start.y) * (window.right - start.x) / (end.x - start.x);
        } else {
            if (std::abs(end.x - start.x) <= kEpsilon) return false;
            x = window.left;
            y = start.y + (end.y - start.y) * (window.left - start.x) / (end.x - start.x);
        }

        if (outside == codeStart) {
            start = {x, y};
            codeStart = outCode(start, window);
        } else {
            end = {x, y};
            codeEnd = outCode(end, window);
        }
    }
    return false;
}

CMY rgbToCmy(RGB rgb) {
    rgb = clampRgb(rgb);
    return {1.0f - rgb.r, 1.0f - rgb.g, 1.0f - rgb.b};
}

RGB cmyToRgb(CMY cmy) {
    return clampRgb({1.0f - cmy.c, 1.0f - cmy.m, 1.0f - cmy.y});
}

HSV rgbToHsv(RGB input) {
    const RGB rgb = clampRgb(input);
    const float maximum = std::max({rgb.r, rgb.g, rgb.b});
    const float minimum = std::min({rgb.r, rgb.g, rgb.b});
    const float delta = maximum - minimum;

    float hue = 0.0f;
    if (delta > kEpsilon) {
        if (maximum == rgb.r) hue = 60.0f * std::fmod((rgb.g - rgb.b) / delta, 6.0f);
        else if (maximum == rgb.g) hue = 60.0f * ((rgb.b - rgb.r) / delta + 2.0f);
        else hue = 60.0f * ((rgb.r - rgb.g) / delta + 4.0f);
    }
    if (hue < 0.0f) hue += 360.0f;
    const float saturation = maximum <= kEpsilon ? 0.0f : delta / maximum;
    return {hue, saturation, maximum};
}

RGB hsvToRgb(HSV hsv) {
    const float hue = std::fmod(std::fmod(hsv.h, 360.0f) + 360.0f, 360.0f);
    const float saturation = clamp01(hsv.s);
    const float value = clamp01(hsv.v);
    const float chroma = value * saturation;
    const float hPrime = hue / 60.0f;
    const float x = chroma * (1.0f - std::abs(std::fmod(hPrime, 2.0f) - 1.0f));
    RGB rgb{};
    if (hPrime < 1.0f) rgb = {chroma, x, 0};
    else if (hPrime < 2.0f) rgb = {x, chroma, 0};
    else if (hPrime < 3.0f) rgb = {0, chroma, x};
    else if (hPrime < 4.0f) rgb = {0, x, chroma};
    else if (hPrime < 5.0f) rgb = {x, 0, chroma};
    else rgb = {chroma, 0, x};
    const float match = value - chroma;
    return clampRgb({rgb.r + match, rgb.g + match, rgb.b + match});
}

HSL rgbToHsl(RGB input) {
    const RGB rgb = clampRgb(input);
    const float maximum = std::max({rgb.r, rgb.g, rgb.b});
    const float minimum = std::min({rgb.r, rgb.g, rgb.b});
    const float delta = maximum - minimum;
    const float lightness = (maximum + minimum) * 0.5f;

    float hue = 0.0f;
    float saturation = 0.0f;
    if (delta > kEpsilon) {
        saturation = delta / (1.0f - std::abs(2.0f * lightness - 1.0f));
        if (maximum == rgb.r) hue = 60.0f * std::fmod((rgb.g - rgb.b) / delta, 6.0f);
        else if (maximum == rgb.g) hue = 60.0f * ((rgb.b - rgb.r) / delta + 2.0f);
        else hue = 60.0f * ((rgb.r - rgb.g) / delta + 4.0f);
    }
    if (hue < 0.0f) hue += 360.0f;
    return {hue, clamp01(saturation), lightness};
}

RGB hslToRgb(HSL hsl) {
    const float hue = std::fmod(std::fmod(hsl.h, 360.0f) + 360.0f, 360.0f) / 360.0f;
    const float saturation = clamp01(hsl.s);
    const float lightness = clamp01(hsl.l);
    if (saturation <= kEpsilon) return {lightness, lightness, lightness};

    const float q = lightness < 0.5f
        ? lightness * (1.0f + saturation)
        : lightness + saturation - lightness * saturation;
    const float p = 2.0f * lightness - q;
    return clampRgb({
        hueToRgb(p, q, hue + 1.0f / 3.0f),
        hueToRgb(p, q, hue),
        hueToRgb(p, q, hue - 1.0f / 3.0f)
    });
}

XYZ rgbToXyz(RGB input) {
    // sRGB / D65 conversion. Linearize the encoded RGB values first.
    const RGB rgb = clampRgb(input);
    auto linearize = [](float channel) {
        return channel <= 0.04045f ? channel / 12.92f
                                   : std::pow((channel + 0.055f) / 1.055f, 2.4f);
    };
    const float r = linearize(rgb.r);
    const float g = linearize(rgb.g);
    const float b = linearize(rgb.b);
    return {
        0.4124564f * r + 0.3575761f * g + 0.1804375f * b,
        0.2126729f * r + 0.7151522f * g + 0.0721750f * b,
        0.0193339f * r + 0.1191920f * g + 0.9503041f * b
    };
}

RGB xyzToRgb(XYZ xyz) {
    const float rLinear =  3.2404542f * xyz.x - 1.5371385f * xyz.y - 0.4985314f * xyz.z;
    const float gLinear = -0.9692660f * xyz.x + 1.8760108f * xyz.y + 0.0415560f * xyz.z;
    const float bLinear =  0.0556434f * xyz.x - 0.2040259f * xyz.y + 1.0572252f * xyz.z;
    auto encode = [](float channel) {
        channel = std::max(0.0f, channel);
        return channel <= 0.0031308f ? 12.92f * channel
                                     : 1.055f * std::pow(channel, 1.0f / 2.4f) - 0.055f;
    };
    return clampRgb({encode(rLinear), encode(gLinear), encode(bLinear)});
}

Chromaticity xyzToChromaticity(XYZ xyz) {
    const float sum = xyz.x + xyz.y + xyz.z;
    if (std::abs(sum) <= kEpsilon) return {};
    const float x = xyz.x / sum;
    const float y = xyz.y / sum;
    return {x, y, 1.0f - x - y};
}

std::vector<Vec3> sampleBezier(const std::vector<Vec3>& controlPoints, int segments) {
    if (segments < 1) throw std::invalid_argument("Bezier sample count must be positive");
    std::vector<Vec3> samples;
    samples.reserve(static_cast<std::size_t>(segments + 1));
    for (int i = 0; i <= segments; ++i) {
        samples.push_back(evaluateBezier(controlPoints, static_cast<float>(i) / segments));
    }
    return samples;
}

Vec3 evaluateBezier(const std::vector<Vec3>& controlPoints, float t) {
    if (controlPoints.empty()) throw std::invalid_argument("Bezier curve needs at least one control point");
    std::vector<Vec3> work = controlPoints;
    t = clamp01(t);
    for (std::size_t level = 1; level < work.size(); ++level) {
        for (std::size_t i = 0; i < work.size() - level; ++i) {
            work[i] = work[i] * (1.0f - t) + work[i + 1] * t;
        }
    }
    return work.front();
}

Mesh makeUvSphere(float radius, int slices, int stacks) {
    radius = std::abs(radius);
    slices = std::max(slices, 3);
    stacks = std::max(stacks, 2);
    Mesh mesh = buildSurfaceGrid([radius](float u, float v) {
        const float longitude = 2.0f * 3.14159265358979323846f * u;
        const float latitude = -0.5f * 3.14159265358979323846f +
                               3.14159265358979323846f * v;
        const float ring = radius * std::cos(latitude);
        return Vec3{ring * std::cos(longitude), radius * std::sin(latitude),
                    ring * std::sin(longitude)};
    }, stacks, slices, false);
    // The longitude tangent collapses at the poles; provide stable pole normals.
    for (int j = 0; j <= slices; ++j) {
        mesh.vertices[static_cast<std::size_t>(j)].normal = {0.0f, -1.0f, 0.0f};
        const std::size_t northPole = static_cast<std::size_t>(stacks) *
                                      static_cast<std::size_t>(slices + 1) +
                                      static_cast<std::size_t>(j);
        mesh.vertices[northPole].normal = {0.0f, 1.0f, 0.0f};
    }
    return mesh;
}

Mesh makeTorus(float majorRadius, float minorRadius, int majorSegments, int minorSegments) {
    majorRadius = std::abs(majorRadius);
    minorRadius = std::abs(minorRadius);
    majorSegments = std::max(majorSegments, 3);
    minorSegments = std::max(minorSegments, 3);
    return buildSurfaceGrid([majorRadius, minorRadius](float u, float v) {
        const float major = 2.0f * 3.14159265358979323846f * u;
        const float minor = 2.0f * 3.14159265358979323846f * v;
        const float ring = majorRadius + minorRadius * std::cos(minor);
        return Vec3{ring * std::cos(major), ring * std::sin(major),
                    minorRadius * std::sin(minor)};
    }, majorSegments, minorSegments, false);
}

Mesh makeBezierPatch(const std::vector<std::vector<Vec3>>& controlGrid, int stepsU, int stepsV) {
    if (controlGrid.size() < 2 || controlGrid.front().size() < 2) {
        throw std::invalid_argument("Bezier patch needs at least a 2x2 control grid");
    }
    const std::size_t columns = controlGrid.front().size();
    for (const auto& row : controlGrid) {
        if (row.size() != columns) throw std::invalid_argument("Bezier patch control grid must be rectangular");
    }

    auto surface = [&controlGrid](float u, float v) {
        std::vector<Vec3> acrossU;
        acrossU.reserve(controlGrid.size());
        for (const auto& row : controlGrid) acrossU.push_back(evaluateBezier(row, v));
        return evaluateBezier(acrossU, u);
    };
    return buildSurfaceGrid(surface, stepsU, stepsV);
}

Mesh makeRuledSurface(const std::function<Vec3(float)>& firstBoundary,
                      const std::function<Vec3(float)>& secondBoundary,
                      int stepsU, int stepsV) {
    if (!firstBoundary || !secondBoundary) throw std::invalid_argument("Ruled surface boundaries are required");
    auto surface = [&firstBoundary, &secondBoundary](float u, float v) {
        const Vec3 a = firstBoundary(u);
        const Vec3 b = secondBoundary(u);
        return a * (1.0f - v) + b * v;
    };
    return buildSurfaceGrid(surface, stepsU, stepsV);
}

Mesh makeSurfaceOfRevolution(const std::function<Vec2(float)>& radiusHeightProfile,
                             int profileSegments, int aroundSegments) {
    if (!radiusHeightProfile) throw std::invalid_argument("Surface-of-revolution profile is required");
    auto surface = [&radiusHeightProfile](float profileT, float angleT) {
        const Vec2 profile = radiusHeightProfile(profileT);
        const float angle = 2.0f * 3.14159265358979323846f * angleT;
        return Vec3{profile.x * std::cos(angle), profile.x * std::sin(angle), profile.y};
    };
    // The parameter order is (profile, revolution angle); reverse the normal
    // so outward-facing normals match the standard cylinder/sphere convention.
    return buildSurfaceGrid(surface, profileSegments, aroundSegments, true);
}

bool isBackFacing(Vec3 a, Vec3 b, Vec3 c, Vec3 eye) {
    const Vec3 normal = cross(b - a, c - a);
    return dot(normal, eye - a) <= 0.0f;
}

Vec3 shadeLambert(RGB albedo, Vec3 normal, Vec3 lightDirection,
                  RGB ambientLight, RGB directLight, float diffuseCoefficient) {
    const Vec3 n = normalized(normal);
    const Vec3 l = normalized(lightDirection);
    const float diffuse = std::max(0.0f, dot(n, l)) * clamp01(diffuseCoefficient);
    const Vec3 ambient = hadamard(rgbToVec3(albedo), rgbToVec3(ambientLight));
    const Vec3 direct = hadamard(rgbToVec3(albedo), rgbToVec3(directLight)) * diffuse;
    return ambient + direct;
}

Vec3 shadePhong(RGB albedo, RGB specularColor, Vec3 normal, Vec3 lightDirection,
                Vec3 viewDirection, RGB ambientLight, RGB directLight,
                float diffuseCoefficient, float specularCoefficient, float shininess) {
    const Vec3 n = normalized(normal);
    const Vec3 l = normalized(lightDirection);
    const Vec3 v = normalized(viewDirection);
    const Vec3 halfway = normalized(l + v);
    const float diffuse = std::max(0.0f, dot(n, l)) * clamp01(diffuseCoefficient);
    const float specular = std::pow(std::max(0.0f, dot(n, halfway)),
                                    std::max(1.0f, shininess)) * clamp01(specularCoefficient);
    const Vec3 ambient = hadamard(rgbToVec3(albedo), rgbToVec3(ambientLight));
    const Vec3 direct = hadamard(rgbToVec3(albedo), rgbToVec3(directLight)) * diffuse;
    const Vec3 highlight = rgbToVec3(specularColor) * specular;
    return ambient + direct + highlight;
}

DepthBuffer::DepthBuffer(int width, int height)
    : width_(std::max(0, width)), height_(std::max(0, height)),
      depths_(static_cast<std::size_t>(width_) * static_cast<std::size_t>(height_), 1.0f) {}

void DepthBuffer::clear(float depth) {
    std::fill(depths_.begin(), depths_.end(), depth);
}

bool DepthBuffer::testAndSet(int x, int y, float depth) {
    if (x < 0 || y < 0 || x >= width_ || y >= height_) return false;
    const std::size_t index = static_cast<std::size_t>(y) * static_cast<std::size_t>(width_) +
                              static_cast<std::size_t>(x);
    if (depth >= depths_[index]) return false;
    depths_[index] = depth;
    return true;
}

float DepthBuffer::at(int x, int y) const {
    if (x < 0 || y < 0 || x >= width_ || y >= height_) {
        return std::numeric_limits<float>::infinity();
    }
    const std::size_t index = static_cast<std::size_t>(y) * static_cast<std::size_t>(width_) +
                              static_cast<std::size_t>(x);
    return depths_[index];
}

}  // namespace aurelia::cg
