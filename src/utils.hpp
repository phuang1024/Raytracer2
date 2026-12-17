// Global utilities.

#pragma once

#include <cmath>


using Float = float;

struct Vec3 {
    Float x, y, z;

    inline Float dot(const Vec3& other) {
        return x * other.x + y * other.y + z * other.z;
    }

    inline Float norm2() {
        return dot(*this);
    }

    inline Vec3 operator+(const Vec3& other) {
        return {x + other.x, y + other.y, z + other.z};
    }

    inline Vec3 operator-(const Vec3& other) {
        return {x - other.x, y - other.y, z - other.z};
    }

    inline Vec3 operator*(const Float fac) {
        return {x * fac, y * fac, z * fac};
    }

    inline Vec3 operator/(const Float fac) {
        return {x / fac, y / fac, z / fac};
    }

    inline Vec3 normalize() {
        return *this / std::sqrt(norm2());
    }
};

constexpr int WIDTH = 1920, HEIGHT = 1080;

// Camera location.
constexpr Float CAM_X = 0, CAM_Y = -5, CAM_Z = 1;
// Hori FOV in rad.
constexpr Float FOV = 1.287;
// Camera pixel width in "rad" (assuming ray normal is 1).
constexpr Float PX_SIZE = FOV / WIDTH;
