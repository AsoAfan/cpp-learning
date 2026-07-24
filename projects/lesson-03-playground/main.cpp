#include <iostream>
#include <vector>
#include <cstdint>


void printVars(int a, int ref){
        std::cout<< "a = "<< a << "\nref = " << ref << "\n";
}



void a2(){

    int a = 1;
    int& ref = a;

    std::cout<< "Initial:\n";
    printVars(a, ref);
    ref = 5;
    std::cout<< "Change a through ref:\n";
    printVars(a, ref);

    std::cout << "Change ref through a:\n";
    a = 7;
    printVars(a, ref);

}

void a3(){
    int n = 43;
    int* p = &n;
    std::cout << "n = "<< n << ", &n = " << &n << ", p = " << p << ", *p = " << *p << " and sizeof(p) = " << sizeof(p)<< "\n";
    *p = 99;
    std::cout << "n = " << n << "\n";
}


void swap(int& a, int& b){
    int c = a;
    a = b;
    b = c;
}

void a4(){

    int n1 = 7;
    int n2 = 5;
    std::cout << "Before swap:\n";
    std::cout<< "n1 = "<< n1 << "\nn2 = " << n2 << "\n";
    
    swap(n1, n2);
    
    std::cout << "After swap:\n";
    std::cout<< "n1 = "<< n1 << "\nn2 = " << n2 << "\n";
    

}

// int& makeValue() {
//     int local = 5;
//     return local;     // returning a reference to a local
// }

void b2(){
    // int& r = makeValue(); /* use r */ 
}

void b3(){

    int* p = nullptr;
    *p = 5;


}

void b4(const std::vector<std::uint8_t>& v){

    // v.push_back(12);


}

// i do not undrestand this one, if you can create explain it more clear and place it in my-notes/ 
std::uint8_t frontByValue(std::vector<std::uint8_t> frame){
    std::cout << "By value:  " << static_cast<const void*>(frame.data()) << '\n';
    return frame.front();
}

std::uint8_t frontByConstRef(const std::vector<std::uint8_t>& frame){
    std::cout << "By const&: " << static_cast<const void*>(frame.data()) << '\n';
    return frame.front();
}

void c1(){

    // std::cout << "F: " << static_cast<const void*>(getFront(frame)) << "\n";
    for (int i=0; i<30; i++){
        std::vector<std::uint8_t> frame(6'220'800);

        frontByValue(frame);
        frontByConstRef(frame);
}
}

int main(){
    // std::vector<std::uint8_t> vec{1,2,3,4};
    c1();

    return 0;
}