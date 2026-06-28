#include <iostream>

int main() {
    // My way
    // std::cout << "================================" << std::endl;
    // std::cout << "   Welcome to the VisionKit!" << std::endl;
    // std::cout << "             v1.0.0"          << std::endl;
    // std::cout << "================================" << std::endl;
    // better way 

    std::cout << R"(================================
   Welcome to VisionKit
             v0.1.0
================================
)";
    return 0;
}