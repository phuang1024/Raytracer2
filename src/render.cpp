#include <cmath>
#include <cstdint>

#include "render.hpp"
#include "scene.hpp"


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
// Records resulting intersection data and object.
// If no intersection, object is nullptr.
void sect_scene(Scene::Scene& scene, Vec3 origin, Vec3 ray,
        Intersect& sect_result, int& obj_index) {
    Float min_dist = 1e9;
    obj_index = -1;
    for (int i = 0; i < scene.objs.size(); i++) {
        // Intersect with object.
        const Scene::Object& obj = scene.objs[i];
        Intersect obj_sect;

        if (obj.geo_type == Scene::SPHERE) {
            auto sphere = (Scene::Sphere*)obj.geo;
            obj_sect = sect_sphere(origin, ray, sphere->loc, sphere->size);

        } else if (obj.geo_type == Scene::GROUND_PLANE) {
            obj_sect = sect_plane(origin, ray);
        }

        // Check if closer.
        if (obj_sect.sect && obj_sect.t < min_dist) {
            min_dist = obj_sect.t;
            sect_result = obj_sect;
            obj_index = i;
        }
    }
}


void render_px(Scene::Scene& scene, Image& image, int px_x, int px_y) {
    Vec3 origin, ray;
    get_prim_ray(px_x, px_y, origin, ray);

    uint8_t r = 0, g = 0, b = 0;
    while (true) {
        Intersect sect;
        int obj_index;
        sect_scene(scene, origin, ray, sect, obj_index);

        if (obj_index == -1) {
            break;

        } else {
            const Scene::Object& obj = scene.objs[obj_index];
            if (obj.geo_type == Scene::GROUND_PLANE) {
                shade_plane(sect.loc, r, g, b);
                break;
    
            } else if (obj.geo_type == Scene::SPHERE) {
                ray = reflect_ray(sect.nrm, ray * -1);
                origin = sect.loc + ray * 0.001;
            }
        }
    }

    image.set_px(px_x, px_y, r, g, b);
}


void render_image(Scene::Scene& scene, Image& image) {
    for (int px_y = 0; px_y < HEIGHT; px_y++) {
        for (int px_x = 0; px_x < WIDTH; px_x++) {
            render_px(scene, image, px_x, px_y);
        }
    }
}
