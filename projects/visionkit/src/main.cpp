#include <iostream>
#include <string>
#include <cstdint>
#include <cstddef>
#include <numeric>
#include <vector>

std::string versionString(int major, int minor, int patch) {
    return std::to_string(major) + "." + std::to_string(minor) + "." + std::to_string(patch);
}

std::size_t imageBytes(std::int32_t width, std::int32_t height, std::uint8_t channels, std::size_t elementSize) {
    return static_cast<std::size_t>(width) * static_cast<std::size_t>(height) * static_cast<std::size_t>(channels) *
           elementSize;
}

void printImageSpec(std::int32_t width, std::int32_t height, std::uint8_t channels) {
    std::size_t pixels{static_cast<std::size_t>(width * height)};
    std::size_t bytes{imageBytes(width, height, channels, 1)};
    float mb{static_cast<float>(bytes) / (1024 * 1024)};

    std::cout << "Pixels: " << pixels << "\n";
    std::cout << "Bytes: " << bytes << "\n";
    std::cout << "Megabytes: " << mb << "\n";
}

double meanPixel(const std::vector<std::uint8_t> &pixels) {
    double sum = std::accumulate(pixels.begin(), pixels.end(), 0.0);

    return pixels.empty() ? 0.0 : sum / static_cast<double>(pixels.size());
}

void fillPixels(std::vector<std::uint8_t>& pixels, std::uint8_t value) {
    for (auto& pixel : pixels) {
        pixel = value;
    }
}


const std::uint8_t* firstPixelPtr(const std::vector<std::uint8_t>& pixels) {
    return pixels.data();
}

int main() {
    constexpr int kVersionMajor = 0;
    constexpr int kVersionMinor = 1;
    constexpr int kVersionPatch = 0;

    std::cout << "================================\n";
    std::cout << "   Welcome to the VisionKit\n";
    std::cout << "             v" << versionString(kVersionMajor, kVersionMinor, kVersionPatch) << "\n";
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

    std::cout << "total MegaBytes in uint8: " << static_cast<float>(totalBytesInInt8) / (1024 * 1024) << "\n";

    std::vector<std::uint8_t> frame(3 * 4);

    fillPixels(frame, 114);
    std::cout << "mean pixel: " << meanPixel(frame) << "\n";
    printImageSpec(3, 4, 1);

    std::cout << "Reading 5 pixels\n";

    for (int i = 0; i < 5; ++i) {
        const std::uint8_t* ptr{firstPixelPtr(frame) + i};
        std::uint8_t pixel = *ptr;
        std::cout << "pixel " << i + 1 << " " << static_cast<int>(pixel) << "\n";

    }


    return 0;
}
