**A2 — See the four stages.**

- 36588, because it copies iostream in place of `#include`

- 

**A3 — Optimization changes the output binary.**

- yes, because when we deploy projects to production, it must be as fast as possible, optimized compilation helps us with that, using `-O2` is several times faster than `-O0`, however this is not sencable for a simple hello world program

**B1 — Trigger a compiler error.**

```bash
hello.cpp: In function ‘int main()’:
hello.cpp:4:46: error: expected ‘;’ before ‘return’
    4 |     std::cout << "Hello, World!" << std::endl
      |                                              ^
      |                                              ;
    5 |     return 0;
      |     ~~~
```

adding a `;` at the end of the line before line of `return` fixes it

**B2 — Trigger a linker error.**

- No, because it is a linker error, not compile
- Linker error, because it says undefined reference, not a bad file with line number
- weather two define it in the file, or include it from external

**B3 — Two mains.**

- linker error, because the error message is not about bad file or line numbers

## C. Optimization / Investigation Challenge

**C1 —**: it worked, knowing which opencv version and which standard you choose is important, because if they are not compatable(opencv uses different std version than you chose), may give compaltion errors

## D. Conceptual Questions (answer in your own words)

1. c++ just copy-pasts the included files, while python loads them
2. if compiled it indicates that the source is bug-free but it may has linked error 
3. 4th, it is a linked error, i should investigate linking way
