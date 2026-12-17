// Scene objects, lights, and materials data class.

#pragma once

#include <vector>

#include "utils.hpp"


namespace Scene {

struct Material {
};

struct Sphere {
    Vec3 loc;
    Float size;
};

enum GeoType {
    SPHERE,
    GROUND_PLANE,
};

struct Object {
    GeoType geo_type;
    void* geo;
    Material* mat;
};

struct Scene {
    std::vector<Object> objs;
    std::vector<Material> mats;
};

}
