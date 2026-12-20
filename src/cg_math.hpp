#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

namespace aurelia::cg {

// Small, dependency-free math layer. Matrices are column-major and multiply
// column vectors, matching OpenGL. This is the transpose-equivalent of the
// row-vector convention used in the VKU lecture notes.
struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;
};

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

inline Vec2 operator+(Vec2 a, Vec2 b) { return {a.x + b.x, a.y + b.y}; }
inline Vec2 operator-(Vec2 a, Vec2 b) { return {a.x - b.x, a.y - b.y}; }
inline Vec2 operator*(Vec2 v, float s) { return {v.x * s, v.y * s}; }
inline Vec3 operator+(Vec3 a, Vec3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline Vec3 operator-(Vec3 a, Vec3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline Vec3 operator-(Vec3 v) { return {-v.x, -v.y, -v.z}; }
inline Vec3 operator*(Vec3 v, float s) { return {v.x * s, v.y * s, v.z * s}; }
inline Vec3 operator*(float s, Vec3 v) { return v * s; }
inline Vec3 operator/(Vec3 v, float s) { return s == 0.0f ? Vec3{} : Vec3{v.x / s, v.y / s, v.z / s}; }

inline float dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vec3 cross(Vec3 a, Vec3 b) {
    return {a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x};
}
inline float length(Vec3 v) { return std::sqrt(dot(v, v)); }
inline Vec3 normalized(Vec3 v) {
    const float magnitude = length(v);
    return magnitude > 1.0e-7f ? v / magnitude : Vec3{};
}
inline Vec3 hadamard(Vec3 a, Vec3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
inline float clamp01(float value) { return std::clamp(value, 0.0f, 1.0f); }

struct Mat3 {
    std::array<float, 9> values{};

    const float* data() const { return values.data(); }
    float* data() { return values.data(); }

    float at(int row, int column) const {
        return values[static_cast<std::size_t>(column * 3 + row)];
    }

    static Mat3 identity() {
        Mat3 result{};
        result.values = {1, 0, 0, 0, 1, 0, 0, 0, 1};
        return result;
    }

    static Mat3 translation(float tx, float ty) {
        Mat3 result = identity();
        result.values[6] = tx;
        result.values[7] = ty;
        return result;
    }

    static Mat3 scale(float sx, float sy) {
        Mat3 result = identity();
        result.values[0] = sx;
        result.values[4] = sy;
        return result;
    }

    static Mat3 rotation(float radians) {
        Mat3 result = identity();
        const float c = std::cos(radians);
        const float s = std::sin(radians);
        result.values[0] = c;
        result.values[1] = s;
        result.values[3] = -s;
        result.values[4] = c;
        return result;
    }

    static Mat3 shear(float xByY, float yByX) {
        Mat3 result = identity();
        result.values[3] = xByY;
        result.values[1] = yByX;
        return result;
    }
};

inline Mat3 operator*(const Mat3& a, const Mat3& b) {
    Mat3 result{};
    for (int column = 0; column < 3; ++column) {
        for (int row = 0; row < 3; ++row) {
            for (int k = 0; k < 3; ++k) {
                result.values[static_cast<std::size_t>(column * 3 + row)] +=
                    a.at(row, k) * b.at(k, column);
            }
        }
    }
    return result;
}

inline Vec2 transformPoint(const Mat3& matrix, Vec2 point) {
    const float x = matrix.at(0, 0) * point.x + matrix.at(0, 1) * point.y + matrix.at(0, 2);
    const float y = matrix.at(1, 0) * point.x + matrix.at(1, 1) * point.y + matrix.at(1, 2);
    const float w = matrix.at(2, 0) * point.x + matrix.at(2, 1) * point.y + matrix.at(2, 2);
    if (std::abs(w) <= 1.0e-7f) return {x, y};
    return {x / w, y / w};
}

struct Mat4 {
    std::array<float, 16> values{};

    const float* data() const { return values.data(); }
    float* data() { return values.data(); }

    float at(int row, int column) const {
        return values[static_cast<std::size_t>(column * 4 + row)];
    }

    static Mat4 identity() {
        Mat4 result{};
        result.values = {1, 0, 0, 0,
                         0, 1, 0, 0,
                         0, 0, 1, 0,
                         0, 0, 0, 1};
        return result;
    }

    static Mat4 translation(float tx, float ty, float tz) {
        Mat4 result = identity();
        result.values[12] = tx;
        result.values[13] = ty;
        result.values[14] = tz;
        return result;
    }

    static Mat4 scale(float sx, float sy, float sz) {
        Mat4 result = identity();
        result.values[0] = sx;
        result.values[5] = sy;
        result.values[10] = sz;
        return result;
    }

    static Mat4 rotationX(float radians) {
        Mat4 result = identity();
        const float c = std::cos(radians), s = std::sin(radians);
        result.values[5] = c;
        result.values[6] = s;
        result.values[9] = -s;
        result.values[10] = c;
        return result;
    }

    static Mat4 rotationY(float radians) {
        Mat4 result = identity();
        const float c = std::cos(radians), s = std::sin(radians);
        result.values[0] = c;
        result.values[2] = -s;
        result.values[8] = s;
        result.values[10] = c;
        return result;
    }

    static Mat4 rotationZ(float radians) {
        Mat4 result = identity();
        const float c = std::cos(radians), s = std::sin(radians);
        result.values[0] = c;
        result.values[1] = s;
        result.values[4] = -s;
        result.values[5] = c;
        return result;
    }

    static Mat4 rotationAxis(Vec3 axis, float radians) {
        axis = normalized(axis);
        if (length(axis) <= 1.0e-7f) return identity();

        const float c = std::cos(radians);
        const float s = std::sin(radians);
        const float oneMinusC = 1.0f - c;
        const float x = axis.x, y = axis.y, z = axis.z;

        Mat4 result = identity();
        result.values[0] = c + x * x * oneMinusC;
        result.values[4] = x * y * oneMinusC - z * s;
        result.values[8] = x * z * oneMinusC + y * s;
        result.values[1] = y * x * oneMinusC + z * s;
        result.values[5] = c + y * y * oneMinusC;
        result.values[9] = y * z * oneMinusC - x * s;
        result.values[2] = z * x * oneMinusC - y * s;
        result.values[6] = z * y * oneMinusC + x * s;
        result.values[10] = c + z * z * oneMinusC;
        return result;
    }

    // OpenGL clip-space perspective matrix (NDC z in [-1, +1]).
    static Mat4 perspective(float verticalFovRadians, float aspect, float nearPlane, float farPlane) {
        Mat4 result{};
        if (aspect <= 0.0f || nearPlane <= 0.0f || farPlane <= nearPlane) return result;
        const float tangent = std::tan(verticalFovRadians * 0.5f);
        if (std::abs(tangent) <= 1.0e-7f) return result;
        const float f = 1.0f / tangent;
        result.values[0] = f / aspect;
        result.values[5] = f;
        result.values[10] = (farPlane + nearPlane) / (nearPlane - farPlane);
        result.values[11] = -1.0f;
        result.values[14] = (2.0f * farPlane * nearPlane) / (nearPlane - farPlane);
        return result;
    }

    static Mat4 orthographic(float left, float right, float bottom, float top,
                             float nearPlane, float farPlane) {
        Mat4 result{};
        if (right == left || top == bottom || farPlane == nearPlane) return result;
        result.values[0] = 2.0f / (right - left);
        result.values[5] = 2.0f / (top - bottom);
        result.values[10] = -2.0f / (farPlane - nearPlane);
        result.values[12] = -(right + left) / (right - left);
        result.values[13] = -(top + bottom) / (top - bottom);
        result.values[14] = -(farPlane + nearPlane) / (farPlane - nearPlane);
        result.values[15] = 1.0f;
        return result;
    }

    // Equivalent to gluLookAt: eye becomes the origin and the camera faces -Z.
    static Mat4 lookAt(Vec3 eye, Vec3 target, Vec3 up) {
        const Vec3 forward = normalized(target - eye);
        Vec3 side = normalized(cross(forward, up));
        if (length(side) <= 1.0e-7f) {
            const Vec3 fallbackUp = std::abs(forward.y) > 0.98f ? Vec3{0, 0, 1} : Vec3{0, 1, 0};
            side = normalized(cross(forward, fallbackUp));
        }
        const Vec3 trueUp = cross(side, forward);

        Mat4 result = identity();
        result.values[0] = side.x;
        result.values[4] = side.y;
        result.values[8] = side.z;
        result.values[12] = -dot(side, eye);

        result.values[1] = trueUp.x;
        result.values[5] = trueUp.y;
        result.values[9] = trueUp.z;
        result.values[13] = -dot(trueUp, eye);

        result.values[2] = -forward.x;
        result.values[6] = -forward.y;
        result.values[10] = -forward.z;
        result.values[14] = dot(forward, eye);
        return result;
    }
};

inline Mat4 operator*(const Mat4& a, const Mat4& b) {
    Mat4 result{};
    for (int column = 0; column < 4; ++column) {
        for (int row = 0; row < 4; ++row) {
            for (int k = 0; k < 4; ++k) {
                result.values[static_cast<std::size_t>(column * 4 + row)] +=
                    a.at(row, k) * b.at(k, column);
            }
        }
    }
    return result;
}

inline Vec3 transformPoint(const Mat4& matrix, Vec3 point) {
    const float x = matrix.at(0, 0) * point.x + matrix.at(0, 1) * point.y +
                    matrix.at(0, 2) * point.z + matrix.at(0, 3);
    const float y = matrix.at(1, 0) * point.x + matrix.at(1, 1) * point.y +
                    matrix.at(1, 2) * point.z + matrix.at(1, 3);
    const float z = matrix.at(2, 0) * point.x + matrix.at(2, 1) * point.y +
                    matrix.at(2, 2) * point.z + matrix.at(2, 3);
    const float w = matrix.at(3, 0) * point.x + matrix.at(3, 1) * point.y +
                    matrix.at(3, 2) * point.z + matrix.at(3, 3);
    if (std::abs(w) <= 1.0e-7f) return {x, y, z};
    return {x / w, y / w, z / w};
}

struct Viewport {
    int x = 0;
    int y = 0;
    int width = 1;
    int height = 1;
};

// Convert OpenGL NDC (-1..1, bottom-left origin) to top-left-origin pixels.
inline Vec2 ndcToDevice(Vec2 ndc, const Viewport& viewport) {
    const float width = static_cast<float>(std::max(1, viewport.width));
    const float height = static_cast<float>(std::max(1, viewport.height));
    return {
        static_cast<float>(viewport.x) + (ndc.x + 1.0f) * 0.5f * width,
        static_cast<float>(viewport.y) + (1.0f - ndc.y) * 0.5f * height
    };
}

}  // namespace aurelia::cg
