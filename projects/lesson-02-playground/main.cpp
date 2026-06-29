#include <iostream>
#include <cstdint>  
#include <vector>


int calculateBytes_uint8(int w, int h, std::uint8_t c) {
    int per_value_size = sizeof(std::uint8_t);
    return w  * h *c * per_value_size;
}

int calculateBytes_float(int w, int h, std::uint8_t c) {
    int per_value_size = sizeof(float);
    return w * h * c * per_value_size;
}

int calculateBytes_double(int w, int h, std::uint8_t c) {
    int per_value_size = sizeof(double);
    return (w * per_value_size) * (h * per_value_size) * (c * per_value_size);
}

void normalize(std::uint8_t pixel){
    std::cout << "Normalized with uint8_t: " << pixel / 255 << "\n";
    std::cout << "Normalized with float: " << pixel / 255.0f << "\n";
    
}

int main() {
    // std::cout << R"(Sizes in bytes of some data types:)"
    //           << "\n=======================================\n";
    // std::cout<< "bool: "<< sizeof(bool) << "\n"; 
    // std::cout<< "char: "<< sizeof(char) << "\n"; 
    // std::cout<< "int: "<< sizeof(int) << "\n"; 
    // std::cout<< "long: "<< sizeof(long) << "\n"; 
    // std::cout<< "float: "<< sizeof(float) << "\n"; 
    // std::cout<< "double: "<< sizeof(double) << "\n"; 
    // std::cout<< "uint_8: "<< sizeof(std::uint8_t) << "\n"; 
    // std::cout<< "uint_32: "<< sizeof(std::uint32_t) << "\n"; 
    // std::cout<< "uint_64: "<< sizeof(std::uint64_t) << "\n"; 
    // std::cout<< "size_t: "<< sizeof(std::size_t) << "\n"; 
    
    std::cout << "\n\nCalculating the number of bytes for a 3D array of uint8_t and float types:\n";
    std::cout << "uint8_t array (1920x1080x3): " << calculateBytes_uint8(1920, 1080, 3) / (1024 * 1024) << " MB\n";
    std::cout << "uint8_t array (1920x1080x1): " << calculateBytes_uint8(1920, 1080, 1) / (1024 * 1024) << " MB\n";
    std::cout << "float array (640x640x3): " << calculateBytes_float(640, 640, 3) / (1024 * 1024) << " MB\n";

    // std::uint8_t pixel_value = 137;
    // std::cout << "\n\nNormalizing pixel value: " << static_cast<int>(pixel_value) << "\n";
    // normalize(pixel_value);

    // std::cout << "\n\nDemonstrating the Brace Initialization and narrowing conversion:\n";
    // int a = 3.9;
    // int b{3};
    // int c{3.9}; gives a compilation error due to narrowing conversion

    // std::cout << "\n\nDemonstrating the for loop with unsigned integer:\n";
    // for (std::size_t i = 5; i >= 0; --i)
    //     std::cout << i << ' ';


    // std::vector<int> v{1, 2, 3};
    // for (int i = 0; i < v.size(); ++i) {}   // warning here

    // int n;
    // std::cout << n;

    // std::uint8_t brightness = 250;
    // std::cout << "brightness = " << brightness << "\n";
    // std::cout << "brightness = " << static_cast<int>(brightness) << "\n";

    std::cout << "yolo input size in float: " << calculateBytes_float(640, 640, 3) / (1024 * 1024) << " MB\n";
    std::cout << "yolo input size in double: " << calculateBytes_double(640, 640, 3) / (1024 * 1024) << " MB\n";

    std::cout << "30fps extra memory bandwidth in double: " << ((calculateBytes_double(640, 640, 3) - calculateBytes_float(640, 640, 3)) / (1024 * 1024)) * 30 << " MB\n";

    std::cout << "\n\nDemonstrating constexpr:\n";
    constexpr int width = 640;
    constexpr int height = 640;
    constexpr int total_pixels = width * height;
    std::cout << "Total pixels in a " << width << "x" << height << " image: " << total_pixels << "\n";

    return 0;
}