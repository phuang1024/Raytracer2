/**
 * Image struct.
 * (H, W, 3) shape, RGB one byte per channel.
 */

#pragma once

#include <cstdint>
#include <string>


struct Image {
    uint8_t* data;
    int width, height;

    inline Image(int width, int height) {
        this->width = width;
        this->height = height;
        data = new uint8_t[width * height * 3];
    }

    inline void set_px_channel(int x, int y, int ch, uint8_t value) {
        int idx = 3 * (width * y + x) + ch;
        data[idx] = value;
    }

    inline void set_px(int x, int y, uint8_t r, uint8_t g, uint8_t b) {
        set_px_channel(x, y, 0, r);
        set_px_channel(x, y, 1, g);
        set_px_channel(x, y, 2, b);
    }
};


/**
 * Save image to PPM file.
 */
void write_ppm(Image& image, std::string path);
