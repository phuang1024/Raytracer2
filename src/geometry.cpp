#include <iostream>

#include "geometry.hpp"


// TODO assuming cam faces +y.
void get_prim_ray(int px_x, int px_y, Vec3& origin, Vec3& ray) {
    origin = {CAM_X, CAM_Y, CAM_Z};
    ray.x = (px_x - WIDTH / 2 + 0.5) * PX_SIZE;
    ray.y = 1;
    ray.z = (HEIGHT / 2 + 0.5 - px_y) * PX_SIZE;
    ray = ray.normalize();
}


// TODO assumes plane at Z=0.
void sect_plane(Vec3 origin, Vec3 ray, bool &sect, Vec3 &loc, Vec3 &normal) {
    Float t = -1 * origin.z / ray.z;
    if (t < 0) {
        sect = false;
    } else {
        sect = true;
        loc = origin + ray * t;
        normal = {0, 0, 1};
    }
}


void sect_sphere(Vec3 origin, Vec3 ray, Vec3 sphere_center, Float sphere_radius,
        bool &sect, Vec3 &loc, Vec3 &normal) {
    // Using Wikipedia formula.
    Vec3 disp = origin - sphere_center;
    Float nabla = ray.dot(disp);
    nabla = nabla * nabla - disp.norm2() + sphere_radius * sphere_radius;

    sect = false;
    if (nabla > 0) {
        Float t = -1 * ray.dot(disp) - std::sqrt(nabla);
        if (t > 0) {
            sect = true;
            loc = origin + ray * t;
            normal = (loc - sphere_center).normalize();
        }
    }
}
