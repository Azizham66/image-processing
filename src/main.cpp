#include <iostream>
#include <filesystem>
#include "Image.hpp"

int main() {
    std::cout << "Starting image loading..." << std::endl;
    std::cout << "Current working directory: " << std::filesystem::current_path() << std::endl;
    
    // Create a dummy image - will be replaced by loaded image
    Image img(1, 1, 3);
    std::cout << "Image object created (1x1x3)" << std::endl;
    
    const char* filepath = "images/screenshot_gear.png";
    std::cout << "Attempting to load: " << filepath << std::endl;
    
    img.load_image_from_file(filepath);
    
    std::cout << "load_image_from_file() completed" << std::endl;
    
    // Get image data
    unsigned char* raw_data = img.getData();
    if (!raw_data) {
        std::cerr << "Failed to load image or image is empty" << std::endl;
        return 1;
    }
    
    std::cout << "Image loaded successfully!" << std::endl;
    
    // Convert to grayscale
    std::cout << "Converting to grayscale..." << std::endl;
    Image* gray = img.grayscale();
    if (!gray) {
        std::cerr << "Failed to convert to grayscale" << std::endl;
        return 1;
    }
    
    unsigned char* gray_data = gray->getData();
    if (!gray_data) {
        std::cerr << "Grayscale conversion produced empty data" << std::endl;
        delete gray;
        return 1;
    }
    
    std::cout << "Grayscale conversion successful!" << std::endl;
    std::cout << "\nGrayscale pixel data (first 100 pixels):" << std::endl;
    for (int i = 0; i < 100; ++i) {
        std::cout << (int)gray_data[i];
        if ((i + 1) % 10 == 0) {
            std::cout << std::endl;
        } else {
            std::cout << " ";
        }
    }
    std::cout << std::endl;
    
    delete gray;
    std::cout << "Done!" << std::endl;
    return 0;
}
