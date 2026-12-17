// Object intersection, reflection, and transmission.

#pragma once

#include "utils.hpp"


void get_prim_ray(int px_x, int px_y, Vec3& origin, Vec3& ray);


// Ray-plane intersection.
void sect_plane(Vec3 origin, Vec3 ray,
    bool& sect, Vec3& loc, Vec3& normal);

// Sphere-plane intersection.
void sect_sphere(Vec3 origin, Vec3 ray, Vec3 sphere_center, Float sphere_radius,
    bool& sect, Vec3& loc, Vec3& normal);
