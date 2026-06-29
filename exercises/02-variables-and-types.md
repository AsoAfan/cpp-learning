# Exercises — Lesson 02: Variables, Types, and the Memory Model

> Attempt first. No solutions here by design. Tell me when done and I'll review. Stuck after a real attempt? Ask for a hint.

Work inside `projects/lesson-02-playground/` for the practice/debugging exercises.

---

## A. Practice Exercises

**A1 — Size explorer.**
Write a program that prints `sizeof` for: `bool`, `char`, `int`, `long`, `float`, `double`, `std::uint8_t`, `std::int32_t`, `std::int64_t`, `std::size_t`. Run it and record the output in a `notes.md`. Which ones surprised you?

**A2 — Memory math for real images.**
Without a computer first, then verify with code: how many **bytes** does each image need, stored as `uint8_t`?

- A 1920×1080 **RGB** image (3 channels)
- A 1920×1080 **grayscale** image (1 channel)
- A 640×640 RGB tensor as **`float`** (4 bytes/value) — the typical detector input
  Print all three in MB. Which is biggest, and why is the *float* one larger than the FHD RGB one despite fewer pixels?

**A3 — Correct normalization.**
Write a function-free snippet that takes `std::uint8_t pixel = 137;` and prints its normalized `[0,1]` `float` value correctly. Then deliberately write the *wrong* (integer-division) version and print both side by side.

**A4 — Brace init vs narrowing.**
Write `int a = 3.9;` and `int b{3};`. Then *try* to write `int c{3.9};` and compile. Copy the exact compiler message into your notes. What is the term the compiler uses?

## B. Debugging Exercises

**B1 — The unsigned loop trap.**
This loop is meant to count down and stop. Predict what it does, then run it:

```cpp
#include <cstddef>
#include <iostream>
int main() {
    for (std::size_t i = 5; i >= 0; --i)
        std::cout << i << ' ';
}
```

- What actually happens, and why? (Hint: what is `size_t` when you subtract 1 from 0?)
- Fix it two different ways.

**B2 — Signed/unsigned comparison.**
Compile this with `-Wall -Wextra`:

```cpp
#include <vector>
int main() {
    std::vector<int> v{1, 2, 3};
    for (int i = 0; i < v.size(); ++i) {}   // warning here
}
```

Record the warning text. Why does it warn? Give the idiomatic fix.

**B3 — Uninitialized read.**
Write `int n;` (no initializer), print it, run the program a few times — and also compile with `-O2` vs `-O0`. Does the value change? What does that tell you about relying on uninitialized memory? (This is *undefined behavior* — describe in your notes why that's dangerous beyond "wrong number".)

**B4 — uint8_t prints wrong.**
Make a program that sets `std::uint8_t brightness = 250;` and prints `"brightness = " << brightness`. Explain the output, then fix it so it prints `250`.

## C. Optimization / Investigation Challenge

**C1 — float vs double footprint.**
A YOLO-style model input is `1×3×640×640` floats. Compute its size in MB as `float` and as `double`. For a model running at 30 fps, how much extra **memory bandwidth per second** does `double` cost? Write the numbers down. When, if ever, would `double` be worth it?

**C2 — constexpr.**
Make a `constexpr int` for an image width and height, and a `constexpr int` total pixel count computed from them. Confirm it compiles. Why can the total be computed without running the program?

## D. Conceptual Questions (own words)

1. Python stores a type tag with every value; C++ does not. Give one performance advantage and one safety disadvantage of C++'s choice.
2. Why does `uint8_t(200) + uint8_t(100)` not overflow during the addition itself, yet `uint8_t sum = uint8_t(200) + uint8_t(100)` gives `44`?
3. Your teammate writes `float scale = 1 / 3;` and wonders why `scale` is `0`. Diagnose it and give two fixes.
4. When would you choose `int32_t` over `int`, and `int64_t` over `int`?

---

## Long-Term Project Assignment — Typed VisionKit

**Objective:** Apply types properly to VisionKit: replace the magic version string with compile-time typed constants, and add a typed image-spec summary that computes memory correctly.

**Location:** `projects/visionkit/` (evolve the existing project — do not start over).

**Requirements:**

1. Introduce **`constexpr`** version components near the top of `main.cpp`:
   
   ```cpp
   constexpr int kVersionMajor = 0;
   constexpr int kVersionMinor = 1;
   constexpr int kVersionPatch = 0;
   ```
   
   Build the banner's version string from these (so the version lives in *one* place, typed, not duplicated in a raw string).

2. Add an **image-spec report**. Using **fixed-width types** (`<cstdint>`), declare a hypothetical image:
   
   - `width` and `height` as `std::int32_t` (e.g. 1920 × 1080)
   - `channels` as `std::uint8_t` (e.g. 3)
     Then compute and print:
   - total pixel count
   - total bytes if stored as `uint8_t`
   - total bytes if stored as `float` (model-tensor style)
   - the `uint8_t` size in **MB** as a `float`
   
   **Watch the types:** the byte computation must not overflow and the MB conversion must not fall into the integer-division trap. Think about which type each intermediate result needs.

3. Keep the build **warning-free** (`-Wall -Wextra`), C++17, out-of-source.

**Constraints & best practices to apply:**

- Use **brace initialization**.
- Use `static_cast` where a conversion is intentional (e.g. printing a `uint8_t` channel count as a number, or converting bytes → MB).
- No magic numbers for the version — derive the string from the `constexpr` constants.
- `constexpr` for anything knowable at compile time.

**Concepts you must demonstrate:** fixed-width types, integer-division avoidance, `static_cast`, brace init, `constexpr`, `uint8_t` printing.

**Stretch (optional):** Make the total-bytes computation safe for an 8K image (7680×4320×3). Does `int32_t` still hold the byte count? If not, which type do you need, and why? (Hint: multiply it out.)

**Definition of done:** builds warning-free; prints the version from typed constants and a correct image-spec report with right byte/MB numbers. Show me `main.cpp` and the program output, and I'll review before Lesson 03 (References & Pointers).
