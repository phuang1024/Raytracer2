// Main module.

#include <cstdint>

#include "image.hpp"
#include "render.hpp"
#include "scene.hpp"


void make_scene(Scene::Scene& scene) {
    // Ground.
    scene.objs.push_back({Scene::GROUND_PLANE, nullptr, nullptr});
    // Sphere.
    Scene::Sphere* sphere1 = new Scene::Sphere;
    *sphere1 = {{0, 0, 1}, 1};
    scene.objs.push_back({Scene::SPHERE, sphere1, nullptr});
}


int main() {
    Image image(WIDTH, HEIGHT);

    Scene::Scene scene;
    make_scene(scene);

    render_image(scene, image);
    write_ppm(image, "render.ppm");

    //test_checker();
    return 0;
}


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
