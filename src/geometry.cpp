#include "geometry.hpp"


// TODO assuming cam faces +y.
Vec3 get_prim_ray(int px_x, int px_y) {
    Vec3 ray;
    ray.y = 1;
    ray.x = (px_x - WIDTH / 2 + 0.5) * PX_SIZE;
    ray.z = (HEIGHT / 2 + 0.5 - px_y) * PX_SIZE;
    return ray;
}


// TODO assumes plane at Z=0.
void sect_plane(Vec3 origin, Vec3 ray, bool &sect, Vec3 &loc, Vec3 &normal) {
    Float t = -1 * origin.z / ray.z;
    if (t < 0) {
        sect = false;
    } else {
        sect = true;
        loc.x = origin.x + t * ray.x;
        loc.y = origin.y + t * ray.y;
        loc.z = 0;
        normal.x = 0;
        normal.y = 0;
        normal.z = 1;
    }
}
