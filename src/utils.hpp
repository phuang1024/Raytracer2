// Global utilities.

#pragma once

using Float = float;

struct Vec3 {
    Float x, y, z;
};

constexpr int WIDTH = 1920, HEIGHT = 1080;

// Camera location.
constexpr Float CAM_X = 0, CAM_Y = -5, CAM_Z = 1;
// Hori FOV in rad.
constexpr Float FOV = 1.287;
// Camera pixel width in "rad" (assuming ray normal is 1).
constexpr Float PX_SIZE = FOV / WIDTH;
