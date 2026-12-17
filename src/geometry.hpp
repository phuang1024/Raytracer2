// Object intersection, reflection, and transmission.

#pragma once

#include "utils.hpp"


Vec3 get_prim_ray(int px_x, int px_y);

// Test ray-plane intersection.
void sect_plane(Vec3 origin, Vec3 ray, bool& sect, Vec3& loc, Vec3& normal);
