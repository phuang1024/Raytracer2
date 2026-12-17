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
Intersect sect_plane(Vec3 origin, Vec3 ray) {
    Intersect ret;
    ret.t = -1 * origin.z / ray.z;
    if (ret.t < 0) {
        ret.sect = false;
    } else {
        ret.sect = true;
        ret.loc = origin + ray * ret.t;
        ret.nrm = {0, 0, 1};
    }
    return ret;
}


Intersect sect_sphere(Vec3 origin, Vec3 ray, Vec3 sphere_center, Float sphere_radius) {
    // Using Wikipedia formula.
    Vec3 disp = origin - sphere_center;
    Float nabla = ray.dot(disp);
    nabla = nabla * nabla - disp.norm2() + sphere_radius * sphere_radius;

    Intersect ret;
    ret.sect = false;
    if (nabla > 0) {
        ret.t = -1 * ray.dot(disp) - std::sqrt(nabla);
        if (ret.t > 0) {
            ret.sect = true;
            ret.loc = origin + ray * ret.t;
            ret.nrm = (ret.loc - sphere_center).normalize();
        }
    }
    return ret;
}


Vec3 reflect_ray(Vec3 normal, Vec3 ray) {
    Vec3 proj = normal * normal.dot(ray);
    Vec3 diff = proj - ray;
    return ray + diff * 2;
}
