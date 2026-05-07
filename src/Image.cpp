#include <iostream>

#include "Image.hpp"
#include "load_image.hpp"

Image::Image (int w, int h, int c) : width(w), height(h), channels(c), owns_data(true) {
    data = new unsigned char[width * height * channels];
}

void Image::setPixel(int x, int y, unsigned char r, unsigned char g, unsigned char b) {
    int index = (y * width + x) * channels;
    // check for bounds
    if (x < 0 || x >= width || y < 0 || y >= height) {
        std::cerr << "Pixel coordinates out of bounds: (" << x << ", " << y << ")" << std::endl;
        return;
    }
    data[index] = r;
    data[index + 1] = g;
    data[index + 2] = b;
}

void Image::load_image_from_file(const char* filename) {
    int w, h, c;
    unsigned char* img_data = load_image(filename, &w, &h, &c);

    if (!img_data) {
        std::cerr << "Failed to load image: " << filename << std::endl;
        return;
    }

    width = w;
    height = h;
    channels = c;
    setData(img_data, false);
}

Image* Image::grayscale() {
    if (!data || channels < 3) {
        return new Image(0, 0, 0);
    }
    unsigned char* gray_data = new unsigned char[width * height];
    for (int i = 0; i < width * height; ++i) {
        int base = i * channels;
        int r = data[base];
        int g = data[base + 1];
        int b = data[base + 2];
        gray_data[i] = static_cast<unsigned char>(r * 0.299 + g * 0.587 + b * 0.114);
    }
    Image* gray_image = new Image(width, height, 1);
    gray_image->setData(gray_data, true);
    return gray_image;
}

Image* Image::red_channel() {
    if (!data || channels < 3) {
        return new Image(0, 0, 0);
    }
    unsigned char* red_data = new unsigned char[width * height];
    for (int i = 0; i < width * height; ++i) {
        red_data[i] = data[i * channels];
    }
    Image* red_image = new Image(width, height, 1);
    red_image->setData(red_data, true);
    return red_image;
}

Image* Image::green_channel() {
    if (!data || channels < 3) {
        return new Image(0, 0, 0);
    }
    unsigned char* green_data = new unsigned char[width * height];
    for (int i = 0; i < width * height; ++i) {
        green_data[i] = data[i * channels + 1];
    }
    Image* green_image = new Image(width, height, 1);
    green_image->setData(green_data, true);
    return green_image;
}

Image* Image::blue_channel() {
    if (!data || channels < 3) {
        return new Image(0, 0, 0);
    }
    unsigned char* blue_data = new unsigned char[width * height];
    for (int i = 0; i < width * height; ++i) {
        blue_data[i] = data[i * channels + 2];
    }
    Image* blue_image = new Image(width, height, 1);
    blue_image->setData(blue_data, true);
    return blue_image;
}

Image* Image::alpha_channel() {
    if (!data || channels < 4) {
        return new Image(0, 0, 0);
    }
    unsigned char* alpha_data = new unsigned char[width * height];
    for (int i = 0; i < width * height; ++i) {
        alpha_data[i] = data[i * channels + 3];
    }
    Image* alpha_image = new Image(width, height, 1);
    alpha_image->setData(alpha_data, true);
    return alpha_image;
}

void Image::setData(unsigned char* new_data, bool take_ownership) {
    if (owns_data) {
        delete[] data;
    } else {
        free_image(data);
    }
    data = new_data;
    owns_data = take_ownership;
}

unsigned char* Image::getData() {
    return data;
}

Image::~Image() {
    if (owns_data) {
        delete[] data;
    } else {
        free_image(data);
    }
}

