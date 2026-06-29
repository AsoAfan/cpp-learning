#include <iostream>
#include <cstdint>
#include <cstddef>
int main() {

    constexpr int kVersionMajor = 0;
    constexpr int kVersionMinor = 1;
    constexpr int kVersionPatch = 0;

    std::cout << "================================\n";
    std::cout << "   Welcome to the VisionKit\n";
    std::cout << "             v" << kVersionMajor << "." << kVersionMinor << "." << kVersionPatch << "\n";
    std::cout << "================================\n";
    
    std::int32_t width{7680};
    std::int32_t height{4320};
    std::uint8_t channels{3};

    constexpr std::size_t int8Size{sizeof(std::uint8_t)};
    constexpr std::size_t floatSize{sizeof(float)};

    size_t totalBytesInInt8{static_cast<size_t>(width) * height * channels * int8Size};
    size_t totalBytesInFloat{static_cast<size_t>(width) * height * channels * floatSize};

    std::cout << "total pixels: " << width * height << "\n";
    std::cout << "total bytes in uint8: " << totalBytesInInt8 << "\n";
    std::cout << "total bytes in float: " << totalBytesInFloat << "\n";

    std::cout << "total MegaBytes in uint8: " << static_cast<float>(totalBytesInInt8) / (1024* 1024) << "\n";


    return 0;
}