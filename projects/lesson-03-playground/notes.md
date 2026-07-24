## A. Practice Exercises

**A1 — The three parameter styles.**

- `void setFirstByValue(std::vector<std::uint8_t> buf)` : this copies the value passed to it with a new reference occupying additional space in memory  and this is the default

- `void setFirstByValue(std::vector<std::uint8_t>& buf)`: this does not copy the value into the function, it just creates a new reference for passed value, this means changs inside the function effects the variable passed to

- `void setFirstByValue(const std::vector<std::uint8_t>& buf)`: this gives error, because it trys to change a read-only location which set by `const`

**A2 — Reference basics.**

```bash
Initial:
a = 1
ref = 1
Change a through ref:
a = 5
ref = 5
Change ref through a:
a = 7
ref = 7
```

**A3 — Pointer basics.**
```bash
n = 43, &n = 0x7ffdf04dd6fc, p = 0x7ffdf04dd6fc, *p = 43 and sizeof(p) = 8
n = 99
```
n is the actual value, &n is the reference or location that the n's value saved in
p is the variable that includes the location of the n
*p is the value that is in the location of the p
sizeof(p) is the address size or width i am not sure, but it is the size of the address that stored in p 


**A4 — Pass-by-reference swap**:
```bash
Before swap:
n1 = 7
n2 = 5
After swap:
n1 = 5
n2 = 7
```

**B1 — The silent copy**:
the function's param is passed by value which is copy the argument passed to and creating its own copy of that data, so with this, first the changes that will be done on the parameter does not effect on original image data because it is a copy not itself, and the function is indeed slow, because it has to copy the whole image data passed to on every call, both can be fixed simply by adding `&` after param type, which make the process by reference not value and this avoid the nightmare of copy

**B2 — Dangling reference**:
- 
```bash 
main.cpp: In function ‘int& makeValue()’:
main.cpp:61:12: warning: reference to local variable ‘local’ returned [-Wreturn-local-addr]
   61 |     return local;     // returning a reference to a local
      |            ^~~~~
main.cpp:60:9: note: declared here
   60 |     int local = 5;
      | 
```

- the `r` is referencing a destroyed location, the local is created with function start and destructed with the function end

- return a value directly(without `&` for method return type)


**B3 — Null dereference**:
- it gives segfault
- gdb message:
```bash
Program received signal SIGSEGV, Segmentation fault.
0x000055555555560e in b3 () at main.cpp:71
71          *p = 5;
(gdb) next

Program terminated with signal SIGSEGV, Segmentation fault.
The program no longer exists.
```



**B4 — const violation**:
```bash
main.cpp: In function ‘void b3(const std::vector<unsigned char>&)’:
main.cpp:70:16: error: passing ‘const std::vector<unsigned char>’ as ‘this’ argument discards qualifiers [-fpermissive]
   70 |     v.push_back(12);
      |     ~~~~~~~~~~~^~~~
In file included from /usr/include/c++/13/vector:66,
                 from main.cpp:2:
/usr/include/c++/13/bits/stl_vector.h:1298:7: note:   in call to ‘void std::vector<_Tp, _Alloc>::push_back(value_type&&) [with _Tp = unsigned char; _Alloc = std::allocator<unsigned char>; value_type = unsigned char]’
 1298 |       push_back(value_type&& __x)
```

this is protects the function from touching the reference passed into it 


> Not undrestand C1 

**C2 — When is a reference slower?**
it's slower for primitives such as int, we use it for vector so it is not explodes our memory with a copy, when the size gets larger Mb for example.

## D. Conceptual Questions (own words)

1. a reference can not be null, but for pointer has nulptr.
2. it will give random value each time, pointers can cause segfault in later instructions.
3. one is that the passed value never be copied, and the passed reference never be changed.
4. use pointer when the parameter is optional, and reference when required