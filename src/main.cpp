// Main module.

#include <cstdint>

#include "image.hpp"
#include "render.hpp"


// Test writing checkerboard image.
void test_checker() {
    Image image(1920, 1080);
    for (int y = 0; y < image.height; y++) {
        for (int x = 0; x < image.width; x++) {
            uint8_t value = ((x >> 5) & 1) ^ ((y >> 5) & 1);
            if (value)
                value = 255;
            image.set_px(x, y, value, value, value);
        }
    }

    write_ppm(image, "checker.ppm");
}


int main() {
    Image image(WIDTH, HEIGHT);
    render_image(image);
    write_ppm(image, "render.ppm");

    //test_checker();
    return 0;
}
