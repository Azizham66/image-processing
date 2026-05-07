#ifndef LOAD_IMAGE_HPP
#define LOAD_IMAGE_HPP

extern "C" unsigned char* stbi_load(const char* filename, int* x, int* y, int* channels_in_file, int desired_channels);
extern "C" void stbi_image_free(void* retval_from_stbi_load);

unsigned char* load_image(const char* filename, int* w, int* h, int* channels);
void free_image(unsigned char* data);

#endif // LOAD_IMAGE_HPP