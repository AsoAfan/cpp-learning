# Lesson 03 — References and Pointers

> Self-contained reference. Revisit without rereading the chat.

## Learning Objectives

By the end of this lesson you can:

1. Explain C++'s **pass-by-value** default and why it's a problem for large objects.
2. Use **references** (`T&`) to alias a variable and pass without copying.
3. Use **`const` references** (`const T&`) to pass large objects read-only — the #1 CV idiom.
4. Use **pointers** (`T*`): address-of `&`, dereference `*`, `nullptr`, and reseating.
5. Choose **reference vs. pointer vs. value** deliberately.
6. Recognize **dangling references/pointers** and null dereferences before they crash you.

## Prerequisites

- Lesson 02 (types, memory model, `sizeof`, `static_cast`).
- The fact that C++ passes arguments by value (copies) by default.

## Key Concepts

### 1. The problem: pass-by-value copies everything

```cpp
void brighten(int pixel) { pixel += 50; }   // operates on a COPY
int p = 100;
brighten(p);                                // p is still 100
```

For an `int` the copy is 4 bytes — fine. For a 6 MB image, **every call duplicates 6 MB**. In a 30 fps pipeline that's gigabytes of pointless copying per second. We need a way to hand a function *the original data*, not a copy.

### 2. References — an alias for an existing object

A reference is **another name for an existing variable**. It is not a copy and not a separate object — it *is* the original, under a second name.

```cpp
int x = 100;
int& r = x;     // r is bound to x, forever
r = 200;        // changes x
// x is now 200
```

Rules that make references safe and simple:

- **Must be initialized** when declared (`int& r;` is illegal — no "null reference").
- **Can never be reseated** — once `r` refers to `x`, it always refers to `x`.
- Using `r` *is* using `x`. No special syntax to "dereference."

**Pass-by-reference** lets a function modify the caller's object:

```cpp
void brighten(int& pixel) { pixel += 50; }   // pixel IS the caller's variable
int p = 100;
brighten(p);                                  // p is now 150
```

### 3. `const` references — read without copying (the workhorse)

If a function only needs to *read* a large object, pass it by **`const` reference**: no copy, and the compiler guarantees the function can't modify it.

```cpp
void process(const std::vector<std::uint8_t>& image) {
    // image is the caller's data (no copy)
    // image[0] = 0;  // COMPILE ERROR — const = read-only
}
```

This is the single most common parameter style in professional C++:

> **Pass small built-in types by value; pass large objects by `const&` (or `&` if you must modify).**

OpenCV functions are full of `const cv::Mat&` parameters for exactly this reason — they read your image without duplicating it.

### 4. Pointers — a variable that holds an address

A pointer is a *separate variable* whose value is the **memory address** of another object.

```cpp
int x = 100;
int* p = &x;     // & = "address of": p now holds where x lives
*p = 300;        // * = "dereference": go to that address and write
// x is now 300
std::cout << p;  // prints an address like 0x7ffd...
std::cout << *p; // prints 300 (the value at that address)
```

Unlike references, pointers:

- **Can be null:** `int* p = nullptr;` (points at nothing). Dereferencing null = crash.
- **Can be reseated:** `p = &y;` makes it point elsewhere.
- **Are themselves objects** with a size (`sizeof(int*) == 8` on 64-bit) — they hold an address, nothing more.
- **Require explicit `*` to access the value** and `&` to take an address.

### 5. Reference vs. pointer — when to use which

|                     | Reference `T&`                      | Pointer `T*`                                        |
| ------------------- | ----------------------------------- | --------------------------------------------------- |
| Can be null?        | No                                  | Yes (`nullptr`)                                     |
| Must initialize?    | Yes                                 | No                                                  |
| Can reseat?         | No                                  | Yes                                                 |
| Syntax to use value | `r` (transparent)                   | `*p` (explicit)                                     |
| Best for            | "Always refers to one valid object" | Nullable / optional / reseatable / C APIs / buffers |

**Modern C++ default:** prefer **references** — they can't be null and can't dangle from reseating, so they're safer and read cleaner. Reach for raw pointers when you genuinely need *nullable* ("there might be no image"), *reseatable*, or you're touching a C API or a raw pixel buffer. (Ownership of heap memory is a *third* category — that's `unique_ptr`/`shared_ptr`, Lessons 09–10. Don't manage `new`/`delete` by hand.)

### 6. The memory picture

```
   int x = 100;          int& r = x;            int* p = &x;
   ┌──────────┐          (no new storage:        ┌──────────┐
x: │   100    │ @0x..b0   r is just the name     │  100     │ x @0x..b0
   └──────────┘           "x" again)             └──────────┘
                                              p: │ 0x..b0   │ @0x..c8   (p stores x's ADDRESS)
                                                 └──────────┘
```

A reference adds **no storage** — it's a compile-time alias. A pointer is **real storage** holding an address. (In practice a reference is usually implemented *as* an address under the hood, but the language treats it as an alias — you can't get a "null reference" in well-defined code.)

## Professional Best Practices

- Pass **small built-ins by value** (`int`, `float`, `bool`, `uint8_t`, a pointer/handle).
- Pass **large objects by `const&`** to read, `&` to modify. Rule of thumb: if it's bigger than ~2 pointers (16 bytes) and you're not copying it on purpose, take it by `const&`.
- **Prefer references over raw pointers** unless you need null/reseat/C-API/ownership.
- Never return a reference or pointer to a **local variable** (it dies when the function returns → dangling).
- Initialize pointers; use `nullptr` (never `NULL` or `0`) to mean "no object," and check before dereferencing.

## Common Mistakes

| Mistake                                          | Symptom                              | Fix                                                 |
| ------------------------------------------------ | ------------------------------------ | --------------------------------------------------- |
| Forgetting `&` on a big parameter                | Silent expensive copy each call      | Take `const T&`                                     |
| Returning reference/pointer to a local           | Dangling → garbage / crash           | Return by value, or reference a longer-lived object |
| Dereferencing `nullptr` or a freed pointer       | Segmentation fault                   | Check for null; don't use-after-free                |
| Expecting a value-parameter to mutate the caller | "My function didn't change anything" | Pass by `&`                                         |
| `const&` to a temporary, then keeping it         | Dangling after the temporary dies    | Don't store references to temporaries               |

## Performance Considerations

- A reference/pointer is **one address (8 bytes)** regardless of how big the pointee is. Passing a 6 MB image by `const&` moves 8 bytes; by value moves 6,000,000.
- `const&` is the primary tool for **eliminating copies** of large objects — often the single biggest easy win in CV code.
- Indirection has a tiny cost (a memory load to follow the address) and can hinder some optimizations, so for *small* types a copy is actually faster than a reference. That's why you pass `int` by value, not `const int&`.
- Raw pixel access in hot loops is done through a **pointer walking contiguous memory** (`uint8_t* p = mat.data;`) — pointers are how you get cache-friendly, branch-free pixel throughput.

## How This Applies to Computer Vision & AI

- **`const cv::Mat&`** is the default way images flow between functions in OpenCV — share, don't copy. (Note: `cv::Mat` *also* uses reference-counted shared pixel data, so even a by-value `cv::Mat` is cheap — but you still pass `const cv::Mat&` to express intent and avoid refcount churn.)
- **`cv::Mat::data` is a `uchar*`** (`unsigned char*` = pointer to `uint8_t`). Fast filters index pixels through that raw pointer.
- ONNX Runtime / TensorRT hand you tensors as **raw pointers** (`float*`) into pre-allocated buffers — you read/write model I/O through pointers.
- Passing a frame by value in a video loop is a classic performance bug; passing by `const&` is the fix. This lesson is where you start writing CV code that doesn't secretly copy megabytes.

## Complete Example

```cpp
#include <cstdint>
#include <iostream>
#include <vector>

// read-only, no copy
std::uint8_t firstPixel(const std::vector<std::uint8_t>& img) {
    return img.front();
}
// modifies the caller's buffer, no copy
void fill(std::vector<std::uint8_t>& img, std::uint8_t value) {
    for (std::uint8_t& px : img) px = value;   // reference in a range-for: writes through
}

int main() {
    std::vector<std::uint8_t> image(4, 10);     // 4 pixels = 10

    fill(image, 200);                            // mutates original (by &)
    std::cout << "first pixel = " << static_cast<int>(firstPixel(image)) << "\n";  // 200

    int x = 5;
    int& r = x;        // alias
    int* p = &x;       // address
    r = 6;             // x == 6
    *p = 7;            // x == 7
    std::cout << "x = " << x << ", sizeof(p) = " << sizeof(p) << "\n";
    return 0;
}
```

## Summary

- C++ **copies arguments by default**; that's ruinous for large objects.
- A **reference (`T&`)** is an alias — same object, no copy, can't be null, can't reseat. Use it to pass-by-reference and mutate the caller's object.
- A **`const&`** passes large objects **read-only with no copy** — the dominant CV parameter style.
- A **pointer (`T*`)** holds an address; supports `nullptr` and reseating; needs `*`/`&`. Use it for nullable/reseatable/C-API/raw-buffer cases.
- **Prefer references; reach for pointers when you need what only they offer.** Never return a reference/pointer to a local.

## Related Lessons

- **Prev → Lesson 02:** types & memory model.
- **Next → Lesson 04:** `const` correctness (we used `const&` here; next we make `const` a discipline).
- **Lessons 09–10:** smart pointers & move semantics — owning heap memory safely (the third category of indirection).

## Exercises

See [`exercises/03-references-and-pointers.md`](../exercises/03-references-and-pointers.md).

## Long-Term Project Assignment

Refactor VisionKit from one big `main` into **free functions** that pass data correctly: small values by value, the pixel buffer by `const&`/`&`. Full spec in the exercise file.
