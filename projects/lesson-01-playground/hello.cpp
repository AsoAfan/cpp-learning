#include <iostream>
// second way of fixing the error is to import the function declaration.

void mystery();   // declared, but never defined

// Way 1 of fixing the error is to define the function before it is called in main().
void mystery() {
    std::cout << "This is a mystery function!" << std::endl;
}



int main() {
    mystery();
    std::cout << "Hello, World!" << std::endl;
    return 0;
}