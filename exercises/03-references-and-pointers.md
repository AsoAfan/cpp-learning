# Exercises — Lesson 03: References and Pointers

> Attempt first. No solutions here by design. Tell me when done and I'll review. Stuck after a real attempt? Ask for a hint.

Work inside `projects/lesson-03-playground/` for the practice/debugging exercises.

---

## A. Practice Exercises

**A1 — The three parameter styles.**
Write three functions over `std::vector<std::uint8_t>`:

- `setFirstByValue(std::vector<std::uint8_t> buf)`
- `setFirstByRef(std::vector<std::uint8_t>& buf)`
- `setFirstByConstRef(const std::vector<std::uint8_t>& buf)`
  Each tries to set `buf[0] = 255`. Predict which compile and which actually change the caller's data, then verify. In `notes.md`, explain the result using the word "copy".

**A2 — Reference basics.**
Create `int a = 1;`, bind `int& ref = a;`, then change `a` through `ref` and change `ref` through `a`. Print both each time. Confirm they are always equal — explain why in one sentence.

**A3 — Pointer basics.**
Create `int n = 42;` and `int* p = &n;`. Print: `n`, `&n`, `p`, `*p`, and `sizeof(p)`. Then write `*p = 99;` and reprint `n`. Annotate what each line means.

**A4 — Pass-by-reference swap.**
Write `void swap(int& a, int& b)` that exchanges two ints. Prove it works on two variables in `main`. (Then think: why is this *impossible* to write with pass-by-value?)

## B. Debugging Exercises

**B1 — The silent copy.**
You wrote `void blur(std::vector<std::uint8_t> img)` and the caller's image never changes, plus profiling shows the function is slow. What are the **two** distinct problems, and what's the one-character-ish fix for each? Demonstrate both behaviors.

**B2 — Dangling reference.**
Compile this with `-Wall -Wextra`:

```cpp
int& makeValue() {
    int local = 5;
    return local;     // returning a reference to a local
}
int main() { int& r = makeValue(); /* use r */ }
```

- What does the compiler warn? Copy it down.
- Why is `r` dangerous to use? What's the term for what `local` becomes?
- Fix it.

**B3 — Null dereference.**
Write a program with `int* p = nullptr;` then `*p = 5;`. Run it. What happens (signal/message)? Then run it under the debugger:

```bash
g++ -g -O0 nulldemo.cpp -o nulldemo
gdb ./nulldemo      # then: run, then: bt
```

Record what `gdb` reports and which line it blames. (This is your first real debugging-tool exercise.)

**B4 — const violation.**
Take a `const std::vector<std::uint8_t>&` parameter and try to write to it inside the function. Copy the compiler error. In one sentence: who is this error protecting, and from what?

## C. Optimization / Investigation Challenge

**C1 — Cost of the copy.**
Make a `std::vector<std::uint8_t>` of 6,220,800 bytes (an FHD RGB frame). Write a function that reads its `.front()` value, once by value and once by `const&`. Using the `.data()` address trick from the lesson, prove which one copies. Then argue (numerically) how much memory traffic the by-value version wastes if called 30×/second.

**C2 — When is a reference *slower*?**
Explain why we pass `int` by value but `std::vector` by `const&`. At roughly what object size does `const&` start to win? (No exact answer expected — reason about copy cost vs. one pointer indirection.)

## D. Conceptual Questions (own words)

1. A reference "is" the object; a pointer "points to" the object. Give one concrete consequence of that difference (something a pointer can do that a reference cannot).
2. Why can a reference never be null in well-defined C++ code, and why does that make it safer than a pointer?
3. Your function takes `const cv::Mat& image`. Two separate guarantees are being made — what are they? (Hint: one about copying, one about modifying.)
4. When would you *deliberately* choose a `T*` parameter over a `T&` parameter?

---

## Long-Term Project Assignment — VisionKit Gets Functions

**Objective:** Break VisionKit's monolithic `main` into well-designed **free functions** with correct parameter passing. This is your first taste of *interface design* — deciding how data flows in and out of a function.

**Location:** `projects/visionkit/` (evolve it; keep everything in `src/main.cpp` for now — splitting into headers is Lesson 05).

**Requirements:**

1. Add these free functions **above `main`** (you may adjust names/signatures, but the *parameter-passing intent* must be correct):
   
   - `std::string versionString(int major, int minor, int patch);` — small ints **by value**; returns the `"v0.1.0"` string. (You'll need `#include <string>`; building the string is fine with `std::to_string`.)
   - `std::size_t imageBytes(std::int32_t width, std::int32_t height, std::uint8_t channels, std::size_t elementSize);` — returns total bytes, **overflow-safe** (apply the widen-*first* rule from Lesson 02).
   - `void printImageSpec(std::int32_t width, std::int32_t height, std::uint8_t channels);` — prints the pixel/byte/MB report by calling `imageBytes`.
   - One function that takes a **pixel buffer by `const&`** and returns something read-only, e.g.
     `double meanPixel(const std::vector<std::uint8_t>& pixels);`
   - One function that takes a **pixel buffer by `&`** and modifies it, e.g.
     `void fillPixels(std::vector<std::uint8_t>& pixels, std::uint8_t value);`

2. `main` becomes a thin coordinator: build a small `std::vector<std::uint8_t>` (say 12 pixels), `fillPixels` it, print `meanPixel`, print the version and the image spec via the functions.

3. Keep it **warning-free** (`-Wall -Wextra`), C++17, out-of-source.

**Constraints & best practices to apply:**

- Small built-ins **by value**; the pixel buffer **by `const&` to read, `&` to modify**.
- No function should copy the pixel buffer.
- `imageBytes` must not overflow (widen the first operand).
- `meanPixel`: watch the integer-division and `uint8_t` promotion traps from Lesson 02 when summing.

**Concepts you must demonstrate:** pass-by-value vs `&` vs `const&`, returning by value, no accidental copies, correct numeric types.

**Stretch (optional):** Add `const std::uint8_t* firstPixelPtr(const std::vector<std::uint8_t>& pixels)` returning a pointer to the first pixel, and in `main` read a couple of pixels by *pointer arithmetic* (`*(p+1)`). This previews how OpenCV's `mat.data` pixel access works. Be ready to explain why the pointer is `const std::uint8_t*` and not `std::uint8_t*`.

**Definition of done:** builds warning-free; `main` is a thin coordinator; the buffer is never copied; output shows version, image spec, filled buffer mean. Show me `main.cpp` + output, and I'll review before Lesson 04 (const correctness).
