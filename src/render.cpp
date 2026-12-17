#include <cmath>

#include "render.hpp"


void render_px(Image& image, int px_x, int px_y) {
    Vec3 origin, ray;
    get_prim_ray(px_x, px_y, origin, ray);

    uint8_t r = 0, g = 0, b = 0;

    // Test sphere sect.
    bool sect;
    Vec3 sect_loc, sect_nrm;
    sect_sphere(origin, ray, {0, 0, 1}, 1, sect, sect_loc, sect_nrm);

    if (sect) {
        g = 255;
    } else {
        // Test plane sect, and draw checker.
        sect_plane(origin, ray, sect, sect_loc, sect_nrm);

        if (sect) {
            int x = std::floor(sect_loc.x);
            int y = std::floor(sect_loc.y);
            if (-5 <= x && x < 5 && -5 <= y && y < 5) {
                if ((x & 1) ^ (y & 1))
                    r = 255;
                else
                    b = 255;
            }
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
