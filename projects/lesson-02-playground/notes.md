## A. Practice Exercises

**A1 — Size explorer.**

```bash
Sizes in bytes of some data types:
=======================================
bool: 1
char: 1
int: 4
long: 8
float: 4
double: 8
uint_8: 1
uint_32: 4
uint_64: 8
size_t: 8
```

TBH no one was suprising 

**A2 — Memory math for real images.** Without a computer first, then verify with code: how many **bytes** does each image need, stored as `uint8_t`?

- A 1920×1080 **RGB** image (3 channels): $1920 * 1080 * 3 = 6220800 \text{bytes}$ which's about $5 \text{MB}$

- A 1920×1080 **grayscale** image (1 channel): $1920 * 1080 * 1 = 2073600 \text{bytes}$ which's about $1 \text{MB}$

- A 640×640 RGB tensor as **`float`** (4 bytes/value) — the typical detector input: $640 * 640 * 3 * 12 = 78643200 \text{bytes}$ which's about $75 \text{MB}$

- float one is not biggest one but it is about same size of FHD size because each float size is 4x larger than the uint8
  
  ```bash
  Calculating the number of bytes for a 3D array of uint8_t and float types:
  uint8_t array (1920x1080x3): 5 MB
  uint8_t array (1920x1080x1): 1 MB
  float array (640x640x3): 4 MB
  ```

**A3 — Correct normalization.**

```bash
Normalizing pixel value: 137
Normalized with uint8_t: 0
Normalized with float: 0.537255
```

**A4 — Brace init vs narrowing.**

```bash
main.cpp:47:11: error: narrowing conversion of ‘3.8999999999999999e+0’ from ‘double’ to ‘int’ 
```

## B. Debugging Exercises

**B1 — The unsigned loop trap.**

- infinte loop, because it converts signed value to unsigned value, when `i` reachs $0$ and `i--` executes, the usigned type will wrap around not giving $-1$ as programmer may expects, this cause the condition never be false 

- first way is using simple `int` for type of `i` instead of `size_t`, or second way is to remove `=` in the condition, and $5$ must be $6$ to get same number of iterations

**B2 — Signed/unsigned comparison.**

```bash
comparison of integer expressions of different signedness: ‘int’ and ‘std::vector<int>::size_type’ {aka ‘long unsigned int’}
```

it warns because `v.size()` returns `size_t` which is unsigned and it compared with signed `int`, to fix easily change type of `i` to `size_t` instead of that `int`

**B3 — Uninitialized read.**

indeed it changed, when using `-O0` it printed random number, but when i used `-O2` it printed $0$ everytime, it may cause anything(memory croupt, program unrelible)

**B4 — uint8_t prints wrong.**

it prints a random character that terminal outputted as something like ?, this is because compiler treats uint8 as character since both have same size of 1 byte, to fix it static_cast it to <int>

## C. Optimization / Investigation Challenge

**C1 — float vs double footprint.**

```bash
yolo input size in float: 75 MB
yolo input size in double: 600 MB
30fps extra memory bandwidth in double: 15750 MB
```

i think using double is bad idea at all 

**C2 — constexpr.**

because `constexpr` will be computed at compile time not run time

## D. Conceptual Questions (own words)

1. with this compiler knows how much exactly memory to use, it is static and an int never able to hold string 
2. The addition itself gives result in `int`, but when that `int` value assigned to a smaller type such as `uint8` it will derrives the value to fit into it and it will wrap round making it result $44$
3. both operands are `int`, so the result of the operation will be `int` and rounds to $0$, that `int` which is $0$ will be stored into `float` giving $0.0$, to fix it either make at least one operand float, or static_cast to float for operands
4. when `int` was small for values that i work with

## Long-Term Project Assignment — Typed VisionKit

**Stretch (optional):**

uint32 handled it and i got my output:

```bash
================================
   Welcome to the VisionKit
             v0.1.0
================================
total pixels: 33177600
total bytes in uint8: 99532800
total bytes in float: 2075131904
total MegaBytes in uint8: 94.9219
```
