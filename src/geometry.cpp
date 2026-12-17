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
    Float ray_dot_disp = ray.dot(disp);
    Float nabla = ray_dot_disp * ray_dot_disp - disp.norm2() + sphere_radius * sphere_radius;

    Intersect ret;
    ret.sect = false;
    if (nabla > 0) {
        nabla = std::sqrt(nabla);
        Float t1 = nabla - ray_dot_disp,
              t2 = -nabla - ray_dot_disp;

        // Minimum nonnegative t.
        ret.t = 1e9;
        if (t1 > 0 && t1 < ret.t)
            ret.t = t1;
        if (t2 > 0 && t2 < ret.t)
            ret.t = t2;

        if (ret.t < 0.9e9) {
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
