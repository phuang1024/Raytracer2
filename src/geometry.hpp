// Object intersection, reflection, and transmission.

#pragma once

#include "utils.hpp"


void get_prim_ray(int px_x, int px_y, Vec3& origin, Vec3& ray);


// Information about intersection.
struct Intersect {
    bool sect;
    Float t;
    Vec3 loc;
    Vec3 nrm;
};

// Ray-plane intersection.
Intersect sect_plane(Vec3 origin, Vec3 ray);

// Sphere-plane intersection.
Intersect sect_sphere(Vec3 origin, Vec3 ray, Vec3 sphere_center, Float sphere_radius);

// Ray reflection about normal.
Vec3 reflect_ray(Vec3 normal, Vec3 ray);
