# Lesson 02 — Variables, Types, and the Memory Model

> Self-contained reference. Revisit without rereading the chat.

## Learning Objectives

By the end of this lesson you can:

1. Explain **static typing** and what it buys you vs. Python/PHP's dynamic typing.
2. Name the fundamental types, know that their sizes are **not all fixed**, and use **fixed-width types** (`<cstdint>`) when size matters.
3. Explain **signed vs. unsigned**, wraparound, and the signed/unsigned comparison trap.
4. Reason about **how a value sits in memory** (`sizeof`, bytes, no runtime type tag).
5. Predict the result of **implicit conversions, integer promotion, integer division, and narrowing**, and convert explicitly with `static_cast`.
6. Initialize variables the **modern way** (brace `{}` init) and explain why it's safer.

## Prerequisites

- Lesson 01 (compilation model, building with CMake).
- The pixel-type discussion: `uint8_t` for storage, wider types for compute.

## Key Concepts

### 1. Static typing — the type belongs to the *variable*, at compile time

In Python/PHP a value carries its type at **runtime**; a name can rebind to any type:

```python
x = 255      # int
x = "hello"  # now a str — fine
```

In C++, the type is a **compile-time property of the variable**, fixed forever:

```cpp
int x = 255;
x = "hello";   // COMPILE ERROR — x is, and always will be, an int
```

Consequences:

- **Errors caught before the program runs** (the compiler rejects type mismatches).
- **No per-value type tag in memory.** An `int` is just 4 raw bytes — there's no hidden "I am an int" label like Python objects carry. This is a big reason C++ data is compact and fast.
- The compiler knows every type, so it can generate optimal machine code and lay out memory tightly.

### 2. Fundamental types — and the portability trap

| Type     | Typical size        | Notes                                          |
| -------- | ------------------- | ---------------------------------------------- |
| `bool`   | 1 byte              | `true`/`false`                                 |
| `char`   | 1 byte              | a character *or* a small integer               |
| `int`    | **usually** 4 bytes | only a *minimum* is guaranteed, not exact size |
| `long`   | 4 or 8 bytes        | platform-dependent!                            |
| `float`  | 4 bytes             | ~7 significant digits (IEEE-754 single)        |
| `double` | 8 bytes             | ~15 digits (IEEE-754 double)                   |

**The trap:** the C++ standard only guarantees *minimum* sizes for `int`/`long`/etc. `int` is 4 bytes on your machine but the language doesn't promise it. When the exact size matters — pixel buffers, file formats, network packets, model tensors — **do not use `int`. Use fixed-width types** from `<cstdint>`:

| Fixed-width type | Size           | CV/AI use                                 |
| ---------------- | -------------- | ----------------------------------------- |
| `std::uint8_t`   | 1 byte, 0..255 | **pixel channel** (OpenCV `CV_8U`)        |
| `std::int16_t`   | 2 bytes        | audio, some depth maps                    |
| `std::int32_t`   | 4 bytes        | indices, coordinates                      |
| `std::int64_t`   | 8 bytes        | tensor shape dims (ONNX Runtime)          |
| `float` (32-bit) | 4 bytes        | **model input/output tensors** (`CV_32F`) |

Use `sizeof(T)` to ask the compiler how many bytes a type occupies.

### 3. Signed vs. unsigned

- **Unsigned** (`unsigned`, `uint8_t`, `size_t`) holds only non-negative values and **wraps around** (modular arithmetic) on overflow. `uint8_t(200) + uint8_t(100)` → wraps to `44`. This is *defined* behavior, just usually not what you want.
- **Signed** overflow is **undefined behavior (UB)** — the compiler may assume it never happens; the result is not "wrap", it's "anything".
- **The signed/unsigned comparison trap:** mixing them in a comparison silently converts the signed value to unsigned. `std::vector::size()` returns an **unsigned** `size_t`, so this is a real bug magnet:

```cpp
for (int i = 0; i < vec.size(); ++i)   // -Wextra warns: signed/unsigned comparison
```

Use a matching type (`std::size_t i`) or a range-based loop (Lesson 07/19).

### 4. The memory model (intro)

A variable is a **name for a location in memory** holding a fixed number of bytes. The *type* tells the compiler (a) how many bytes and (b) how to interpret them. The same bytes mean different things under different types — that's all a "type" is at the hardware level.

```cpp
std::uint8_t  a;   // 1 byte
std::int32_t  b;   // 4 bytes
double        c;   // 8 bytes
```

There is no runtime type information stored alongside `a`, `b`, `c` — just bytes. (Endianness — the *order* of those bytes — exists but rarely bites in CV work; we'll note it if it ever matters.)

### 5. Conversions — where surprises live

- **Integer promotion:** in arithmetic, types smaller than `int` are promoted to `int` first. That's *why* `uint8_t + uint8_t` is computed as `int` (and why the overflow only bites when you store back into `uint8_t`).
- **Integer division:** `int / int` is integer division. `7 / 2 == 3`. The result type is decided by the operands, **before** any assignment. `float r = 7 / 2;` gives `3.0`, not `3.5`.
- **Narrowing:** assigning a wider/incompatible type loses data. `int n = 3.7;` silently becomes `3`. `uint8_t p = 300;` silently wraps.
- **`static_cast<T>(value)`** makes a conversion **explicit and intentional** — both for correctness and to tell the reader "I meant to do this":

```cpp
float ratio = static_cast<float>(7) / 2;   // 3.5 — promote BEFORE dividing
int pixel = 200;
float norm = pixel / 255.0f;               // 0.784 — one float operand is enough
```

### 6. Initialization — prefer braces `{}` (modern C++)

Three syntaxes exist:

```cpp
int a = 5;    // copy initialization
int b(5);     // direct initialization
int c{5};     // brace / "uniform" initialization  ← prefer this
```

**Why braces win:** they **forbid narrowing** at compile time.

```cpp
int x = 3.7;   // compiles, silently becomes 3   (bug hides)
int y{3.7};    // COMPILE ERROR: narrowing — the compiler catches your mistake
```

Also: an **uninitialized local is garbage**, not zero:

```cpp
int n;             // indeterminate value — reading it is undefined behavior
int n{};           // value-initialized to 0  ← safe default
```

Unlike Python (no uninitialized state) or PHP, forgetting to initialize is a real, common bug. **Always initialize.**

### 7. Two modern tools (brief)

- **`auto`** — let the compiler deduce the type: `auto n = vec.size();` deduces `size_t`. Still 100% static typing; it just saves you typing long type names. Don't use it for plain numbers where the explicit type documents intent.

- **`constexpr`** — a value computed at **compile time**, zero runtime cost. Perfect for constants like a version number or fixed image dimensions:
  
  ```cpp
  constexpr int kVersionMajor = 0;
  ```

## Professional Best Practices

- Use **fixed-width types** (`<cstdint>`) whenever the byte size is semantically meaningful (pixels, buffers, tensors, file/network data).
- **Always initialize**; prefer **brace `{}`** to catch narrowing.
- Use `static_cast` for intentional conversions — never rely on silent ones in important math.
- Don't mix signed/unsigned in comparisons. Watch `.size()`.
- `double` for general floating math; **`float` for big tensors/pixels** (half the memory, wider SIMD).
- Mark compile-time constants `constexpr`.

## Common Mistakes

| Mistake                                      | Result                           | Fix                                  |
| -------------------------------------------- | -------------------------------- | ------------------------------------ |
| Assuming `int` is exactly 4 bytes everywhere | Portability/format bugs          | `int32_t` when size matters          |
| `uint8_t` arithmetic overflow                | Bright pixels wrap dark          | Compute in `int`/`float`, clamp back |
| Printing `uint8_t` with `cout`               | Prints a character, not a number | `static_cast<int>(pixel)`            |
| Integer division in normalization            | All values collapse to 0         | Divide by `255.0f`                   |
| Signed/unsigned comparison                   | Off-by-huge loop bugs            | Match types / range-for              |
| Uninitialized local                          | Garbage value, UB                | `int n{};`                           |
| `int x = 3.7;`                               | Silent truncation                | `int x{...}` to catch narrowing      |

## Performance Considerations

- **Type size drives footprint, cache occupancy, memory bandwidth, and SIMD width** — the four reasons `uint8_t` beats `int` for pixels (Lesson 01 discussion; full treatment in Lessons 22–23).
- **`float` vs `double`:** `double` is 2× the memory and halves SIMD throughput. For multi-megabyte tensors, `float` is the CV/AI default; reserve `double` for accumulation where precision matters.
- **`constexpr`** shifts work to compile time → no runtime cost at all.
- Integer promotion is essentially free, but be conscious of overflow when you store results back into narrow types.

## How This Applies to Computer Vision & AI

- **Pixels → `uint8_t`. Model tensors → `float` (float32). Indices/coords → `int`/`int32_t`. Tensor shape dims → `int64_t`.** These choices are not stylistic — they match the data's nature and the hardware.
- OpenCV's `cv::Mat` "depth" constants are literally these C++ types: `CV_8U` = `uint8_t`, `CV_32F` = `float`, `CV_64F` = `double`, `CV_16S` = `int16_t`. Knowing the type *is* knowing the Mat.
- The **uint8 → float32, divide by 255** normalization step is the first line of every inference preprocessing pipeline, and it lives or dies on the integer-division rule from this lesson.
- ONNX Runtime expresses tensor shapes as `std::int64_t` arrays — fixed-width types are how you'll speak to the inference API.

## Complete Example

```cpp
#include <cstdint>
#include <iostream>

int main() {
    // 1. Sizes are a property the compiler knows:
    std::cout << "sizeof(int)      = " << sizeof(int)           << " bytes\n";
    std::cout << "sizeof(double)   = " << sizeof(double)        << " bytes\n";
    std::cout << "sizeof(uint8_t)  = " << sizeof(std::uint8_t)  << " bytes\n";

    // 2. Brace init forbids narrowing (uncomment to see the compile error):
    // int bad{3.7};
    int good{3};

    // 3. The integer-division rule, applied to pixel normalization:
    std::uint8_t pixel = 200;
    float normalized = pixel / 255.0f;          // correct: one float operand
    std::cout << "normalized pixel = " << normalized << "\n";

    // 4. uint8_t prints as a character unless you cast:
    std::cout << "pixel value      = " << static_cast<int>(pixel) << "\n";

    (void)good;
    return 0;
}
```

## Summary

- C++ types are **static** and belong to the variable at compile time; there's **no runtime type tag**, which is why C++ data is compact and fast.
- `int`/`long` sizes are **not fixed** — use **`<cstdint>`** fixed-width types when bytes matter (`uint8_t` pixels, `int64_t` shapes, `float` tensors).
- **Unsigned wraps; signed overflow is UB.** Don't mix signed/unsigned (`.size()` is unsigned).
- Expression type is set by **operands**: `7 / 2 == 3`. Convert intentionally with `static_cast`.
- **Always initialize; prefer `{}`** to catch narrowing. `constexpr` for compile-time constants.

## Related Lessons

- **Prev → Lesson 01:** the compilation model.
- **Next → Lesson 03:** References and Pointers (how to refer to a value without copying it).
- **Lesson 22–23** return to types from the performance angle (cache, SIMD).

## Exercises

See [`exercises/02-variables-and-types.md`](../exercises/02-variables-and-types.md).

## Long-Term Project Assignment

Replace VisionKit's hard-coded version string with **typed `constexpr` version constants** and print a typed image-spec summary using fixed-width types. Full spec in the exercise file.
