#ifndef IMAGE_INCLUDE_HPP
#define IMAGE_INCLUDE_HPP
#include "load_image.hpp"
class Image {
    private:
        int width;
        int height;
        int channels;
        unsigned char* data;
        bool owns_data;
    
    public:
        Image(int w, int h, int c);
        Image(const Image&) = delete;
        Image& operator=(const Image&) = delete;
        void setPixel(int x, int y, unsigned char r, unsigned char g, unsigned char b);
        void load_image_from_file(const char* filename);
        Image* grayscale();
        Image* red_channel();
        Image* green_channel();
        Image* blue_channel();
        Image* alpha_channel();
        void setData(unsigned char* new_data, bool take_ownership);
        unsigned char* getData();
        ~Image();
};

#endif