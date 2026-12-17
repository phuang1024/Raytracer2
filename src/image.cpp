#include <fstream>
#include <string>

#include "image.hpp"


void write_ppm(Image& image, std::string path) {
    std::ofstream fp(path, std::ios::out | std::ios::binary);
    // Header.
    fp << "P6\n";
    fp << image.width << ' ' << image.height << '\n';
    fp << "255\n";
    // Data.
    fp.write((char*)image.data, image.width * image.height * 3);
}
