#include <cmath>
#include <cstdint>

#include "render.hpp"
#include "geometry.hpp"


// Get plane checkerboard color at location.
void shade_plane(Vec3 sect_loc, uint8_t& r, uint8_t& g, uint8_t& b) {
    r = g = b = 0;

    int x = std::floor(sect_loc.x);
    int y = std::floor(sect_loc.y);
    if (-5 <= x && x < 5 && -5 <= y && y < 5) {
        if ((x & 1) ^ (y & 1))
            r = 255;
        else
            b = 255;
    }
}


// Nearest intersection with all objects in scene.
void sect_scene(Vec3 origin, Vec3 ray, Intersect& result, int& object) {
    Intersect sphere = sect_sphere(origin, ray, {0, 0, 1}, 1);
    Intersect plane = sect_plane(origin, ray);

    Float closest = 1e9;
    object = -1;
    if (sphere.sect && sphere.t < closest) {
        result = sphere;
        closest = sphere.t;
        object = 1;
    }
    if (plane.sect && plane.t < closest) {
        result = plane;
        closest = plane.t;
        object = 0;
    }
}


void render_px(Image& image, int px_x, int px_y) {
    Vec3 origin, ray;
    get_prim_ray(px_x, px_y, origin, ray);

    uint8_t r = 0, g = 0, b = 0;
    while (true) {
        Intersect sect;
        int object;
        sect_scene(origin, ray, sect, object);
    
        if (object == -1) {
            break;
        } else if (object == 0) {
            shade_plane(sect.loc, r, g, b);
            break;
        } else if (object == 1) {
            ray = reflect_ray(sect.nrm, ray * -1);
            origin = sect.loc + ray * 0.001;
        }
    }

    image.set_px(px_x, px_y, r, g, b);
}


void render_image(Image& image) {
    for (int px_y = 0; px_y < HEIGHT; px_y++) {
        for (int px_x = 0; px_x < WIDTH; px_x++) {
            render_px(image, px_x, px_y);
        }
    }
}
