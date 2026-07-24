# Lesson 04 — `const` Correctness

> Self-contained reference. Revisit without rereading the chat.

## Learning Objectives

By the end of this lesson you can:

1. Explain what `const` guarantees and that it is a **compile-time, enforced promise**.
2. Apply `const` to variables, function **parameters**, and **return types** correctly.
3. Read and write all three pointer-const forms (`const T*`, `T* const`, `const T* const`).
4. Understand how const **propagates** through an interface ("const-correctness") and why
   `const_cast` is a red flag, not a fix.
5. Distinguish `const` (runtime-immutable) from `constexpr` (compile-time constant).
6. Design a small CV interface where each function's const-ness documents whether it
   reads or mutates the data.

## Prerequisites

- Lesson 03 (references & pointers; you already used `const T&`).
- Lesson 02 (`constexpr` constants, `sizeof`, `static_cast`).

## Key Concepts

### 1. `const` is an enforced promise

`const` means: **this name may not be used to modify this object.** It is checked by the
compiler — violating it is a *compile error*, not a runtime surprise.

```cpp
const int width = 1920;
width = 1280;              // ERROR: assignment of read-only variable 'width'
```

It is not primarily a performance feature. Its value is **correctness** (bugs caught at
compile time) and **documentation that cannot lie** (the signature tells the truth about
what a function does to its arguments).

### 2. `const` on parameters — the intent switch

```cpp
double meanPixel(const std::vector<std::uint8_t>& pixels);  // "I only READ your buffer"
void   fillPixels(std::vector<std::uint8_t>& pixels, ...);   // "I WILL modify your buffer"
```

A caller reading these two signatures knows exactly what happens to their data — and the
compiler enforces it. Pass small built-ins by value; when they're by value, top-level
`const` on the parameter (`int f(const int n)`) only affects the function body and is
usually omitted from declarations.

### 3. `const` with pointers — read right-to-left

A pointer has **two** things that could be const: the pointee and the pointer itself.

```cpp
const std::uint8_t* p;          // pointer to const   : can't write *p, CAN reseat p
std::uint8_t* const p = &x;     // const pointer      : CAN write *p, can't reseat p
const std::uint8_t* const p=&x; // const ptr to const : can't do either
```

| Declaration                    | Write `*p`? | Reseat `p`? | CV meaning                          |
| ------------------------------ | ----------- | ----------- | ----------------------------------- |
| `const std::uint8_t* p`        | ❌          | ✅          | read-only view walking a buffer     |
| `std::uint8_t* const p`        | ✅          | ❌          | fixed cursor into a writable buffer |
| `const std::uint8_t* const p`  | ❌          | ❌          | read-only, fixed                    |

**Rule:** `const` applies to whatever is immediately to its **left**; if nothing is to its
left, it applies to what's on its right. So in `const std::uint8_t*`, the `const` binds to
`std::uint8_t` → *pointer to const uint8_t*. (The "east const" style
`std::uint8_t const*` makes the left-binding rule literal and is unambiguous, but
`const std::uint8_t*` is more common in practice — recognize both.)

### 4. Const propagates through an interface

If you hold a buffer by `const&`, everything you do to it must be const-safe:

```cpp
double meanPixel(const std::vector<std::uint8_t>& px) {
    px.size();      // OK: size() is a const member function
    px.front();     // OK: const overload returns a read-only reference
    // px.push_back(0);  // ERROR: push_back is non-const (it mutates)
    return /* ... */ 0.0;
}
```

This is why the STL provides **const overloads** (`begin() const`, `at() const`, ...).
When you mark an interface const, correctness spreads outward through every function it
calls. The failure mode — one missing `const` forcing you to strip const everywhere — is
called **const poisoning**; the fix is always to add `const` at the *root*, never to
`const_cast` it away.

### 5. `const` return types

- **Return by value:** return a plain value (`std::string versionString(...)`). Do **not**
  write `const std::string` — it's pointless and disables move semantics (Lesson 11).
- **Return a pointer/reference into data you don't own or shouldn't let callers mutate:**
  make it low-level const.

```cpp
const std::uint8_t* firstPixelPtr(const std::vector<std::uint8_t>& px) {
    return px.data();     // must be const uint8_t*: px is const, so we can only
}                         // promise a read-only pointer. const-ness propagates.
```

Trying to return a plain `std::uint8_t*` here is a **compile error** — you cannot launder
away the const the caller relies on.

### 6. `const` vs `constexpr`

| Keyword     | Means                                   | When is the value fixed? | Usable as array size / template arg? |
| ----------- | --------------------------------------- | ------------------------ | ------------------------------------ |
| `const`     | won't change after initialization       | possibly at **runtime**  | only if also a constant expression   |
| `constexpr` | a **compile-time** constant expression  | at **compile time**      | yes                                  |

```cpp
const     int a = readConfig();  // OK: runtime value, then frozen
constexpr int b = readConfig();  // ERROR: not known at compile time
constexpr int kWidth = 1920;     // OK: compile-time constant
```

`constexpr` is strictly stronger than `const`. Use `constexpr` for true compile-time
constants (image dimensions, version numbers); use `const` for "computed once, then
immutable."

### 7. `mutable` and `const_cast` (know they exist)

- **`mutable`** lets one member of an otherwise-const object stay writable (e.g. a cache or
  a mutex). Rare; you'll meet it with classes (Lesson 13+).
- **`const_cast`** removes const. Writing through it to a genuinely-const object is
  **undefined behavior**. It exists mainly to interface with old C APIs that forgot const.
  In your own code, needing `const_cast` almost always means a `const` is missing upstream.

## Professional Best Practices

- Make parameters `const&` (or `const T*`) **by default** unless the function must mutate.
- Mark member functions `const` when they don't modify the object (you'll do this from
  Lesson 13 on) — it's what lets callers use them on `const` objects.
- Prefer `constexpr` for compile-time constants; `const` for runtime-immutable values.
- **Never** `const_cast` away const to "make it compile." Add the missing const instead.
- Don't return `const` by value; do use low-level const on returned pointers/references
  that expose internal read-only data.
- Apply const **at the root** and let it propagate — designing const-correct interfaces up
  front is far cheaper than retrofitting.

## Common Mistakes

| Mistake                                             | Symptom                                   | Fix                                        |
| --------------------------------------------------- | ----------------------------------------- | ------------------------------------------ |
| Misreading `const uint8_t*` as a const *pointer*    | Confusion about what you can reseat/write | Read right-to-left; use the table above    |
| `const_cast` to silence an error                    | UB / mysterious corruption                | Add const at the source of the data        |
| `const std::string f()` (const by-value return)     | Kills move semantics; no benefit          | Return plain `std::string`                 |
| Forgetting const on a read-only method/param        | Can't call it on a `const` object         | Add `const`                                |
| Confusing `const` with `constexpr`                  | "why can't I use this as an array size?"  | Use `constexpr` for compile-time constants |

## Performance Considerations

- `const` by itself rarely makes code directly faster — its payoff is correctness and
  clarity. (A compiler usually can't assume a `const&` parameter's target won't change via
  another path — aliasing — so it's not a magic optimization hint.)
- The real speed wins nearby are: `const&` **avoiding copies** (Lesson 03) and `constexpr`
  **moving work to compile time**.
- Const-correct interfaces make it *safe* to share data across threads without copying
  (readers can't mutate), which is a genuine performance enabler in pipelines (Lesson 24).

## How This Applies to Computer Vision & AI

- Every OpenCV read API takes **`const cv::Mat&`** — the signature promises "I won't alter
  your frame."
- `mat.at<std::uint8_t>(y, x)` has **two overloads**: a `const` one returning a read-only
  reference and a non-const one returning a writable reference. The compiler picks based on
  whether your `Mat` is `const` — const-correctness driving overload resolution.
- Inference engines expose model **inputs as `const float*`** (read your input tensor) and
  **outputs as `float*`** (write results) — const encodes the data-flow direction.
- In a multi-stage, multi-threaded pipeline, marking a stage's frame parameter `const&`
  is how you declare "this stage is a pure reader," which is what makes sharing the frame
  across threads safe without a copy.

## Complete Example

```cpp
#include <cstdint>
#include <iostream>
#include <vector>

// read-only view: const propagates from the parameter to the returned pointer
const std::uint8_t* firstPixelPtr(const std::vector<std::uint8_t>& img) {
    return img.data();               // must be const uint8_t*
}

// pure reader: const& in, const-safe operations only
double meanPixel(const std::vector<std::uint8_t>& img) {
    std::uint64_t sum = 0;           // wide accumulator: no overflow on real frames
    for (std::uint8_t px : img) sum += px;
    return img.empty() ? 0.0 : static_cast<double>(sum) / img.size();
}

// mutator: non-const & says "I change your data"
void fill(std::vector<std::uint8_t>& img, std::uint8_t value) {
    for (std::uint8_t& px : img) px = value;
}

int main() {
    std::vector<std::uint8_t> image(4);
    fill(image, 200);

    const std::uint8_t* p = firstPixelPtr(image);   // pointer to const
    // *p = 0;                                       // ERROR: can't write through const*
    std::cout << "first  = " << static_cast<int>(*p) << "\n";      // 200
    std::cout << "mean   = " << meanPixel(image) << "\n";          // 200

    constexpr int kWidth = 1920;      // compile-time constant
    const int computed = kWidth * 2;  // runtime-immutable (here also constant, fine)
    std::cout << "kWidth = " << kWidth << ", computed = " << computed << "\n";
    return 0;
}
```

## Summary

- `const` is a **compile-time, enforced promise** not to modify through that name; its
  worth is correctness and honest interfaces, not raw speed.
- Put `const` on **parameters** (`const&`/`const T*`) to declare "reader," omit it to
  declare "mutator."
- Read pointer-const **right-to-left**: `const T*` = pointer to const (can reseat, can't
  write); `T* const` = const pointer (can write, can't reseat).
- Const **propagates**: a `const` source can only yield `const` views. Fix violations by
  adding const at the root, never with `const_cast`.
- `constexpr` (compile-time) is strictly stronger than `const` (runtime-immutable).

## Related Lessons

- **Prev → Lesson 03:** references & pointers (we used `const&`; here we made it a discipline).
- **Next → Lesson 05:** functions, headers & translation units (split VisionKit into files;
  const-correct declarations live in the headers).
- **Lesson 11:** move semantics — why `const` by-value returns are harmful.
- **Lesson 13+:** classes — `const` member functions and `mutable`.

## Exercises

See [`exercises/04-const-correctness.md`](../exercises/04-const-correctness.md).

## Long-Term Project Assignment

Make VisionKit **const-correct** end to end, and fix the two correctness bugs carried over
from Lesson 03 (`meanPixel` accumulator width; `printImageSpec` pixels-vs-bytes). Full spec
in the exercise file.
