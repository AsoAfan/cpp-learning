# Exercises — Lesson 04: `const` Correctness

> Attempt first. No solutions here by design. Tell me when done and I'll review.
> Stuck after a real attempt? Ask for a hint.

Work inside `projects/lesson-04-playground/` for the practice/debugging exercises.

---

## A. Practice Exercises

**A1 — Read the three pointer-consts.**
For each declaration below, in `notes.md` state (a) can you write through it, (b) can you
reseat it, and (c) one CV situation where you'd want exactly that form:

```cpp
const std::uint8_t* a;
std::uint8_t* const b = &x;
const std::uint8_t* const c = &x;
```

Then write a tiny program that *proves* each answer by trying the illegal operation,
reading the compiler error, and commenting it out. Copy the errors into `notes.md`.

**A2 — `const` catches a bug.**
Write `double meanPixel(const std::vector<std::uint8_t>& px)`. Inside it, *accidentally*
try to `px.push_back(0);`. Copy the compiler error. In one sentence: whose data did `const`
just protect, and from whom?

**A3 — Propagation.**
Write `const std::uint8_t* firstPixelPtr(const std::vector<std::uint8_t>& px)` that returns
`px.data()`. Now change the return type to `std::uint8_t*` (drop the `const`) and compile.
Copy the error. Explain in one sentence why the `const` on the *parameter* forces the
`const` on the *return type*.

**A4 — `const` vs `constexpr`.**
Declare `constexpr int kWidth = 1920;` and `const int runtimeW = someFunction();` (a
function returning an int). Then try `constexpr int bad = someFunction();`. Copy the error.
Then try to declare a C-style array `int buf[kWidth];` and `int buf2[runtimeW];` — which
compiles, which doesn't, and why? (This is the concrete difference between the two.)

## B. Debugging Exercises

**B1 — The `const_cast` trap.**
Take a `const std::vector<std::uint8_t>&` parameter, then use `const_cast` to strip the
const and write to it. Does it compile? Does it run? Now make the *original* object in
`main` genuinely `const` (`const std::vector<...> v = ...;`) and do the same. Explain in
`notes.md`: why is the second case undefined behavior while the first "works," and why is
`const_cast` still the wrong tool in both?

**B2 — Const overload resolution.**
Given `std::vector<std::uint8_t> v{1,2,3};` and `const std::vector<std::uint8_t> cv{4,5,6};`,
call `.front()` on each and try to assign to the result (`v.front() = 9;` and
`cv.front() = 9;`). One compiles, one doesn't. Copy the error and explain which overload of
`front()` each object selected and why.

**B3 — East vs west const.**
Are `const std::uint8_t* p;` and `std::uint8_t const* p;` the same type? Prove it by
assigning one to the other and seeing whether the compiler complains. What about
`std::uint8_t* const p;` — is that the same as either? Record the reasoning.

## C. Optimization / Investigation Challenge

**C1 — Does `const` make it faster?**
Take your `meanPixel`. Compile it once with the `const&` parameter and once by value
(`std::vector<...>`), both at `-O2`. Time them on a 6.2 MB buffer over many calls. Which is
faster and *why*? Then answer: did the `const` keyword itself change the speed, or was it
the *reference*? (This nails down what `const` does and doesn't buy you.)

## D. Conceptual Questions (own words)

1. `const` is called a "promise." Who makes the promise, who enforces it, and when is it
   checked (compile time or run time)?
2. Explain the right-to-left rule for `const std::uint8_t* const p` in your own words —
   name what each `const` protects.
3. Why does returning `const` *by value* (e.g. `const std::string f()`) buy you nothing and
   even hurt? (One-line answer is fine; the full "why" comes in Lesson 11.)
4. Your teammate adds `const_cast` to fix a compile error and it works. Why is this a code
   smell, and what's the correct fix 90% of the time?

---

## Long-Term Project Assignment — VisionKit Goes const-Correct (+ carry-over fixes)

**Objective:** Make every VisionKit function's const-ness *tell the truth*, and fix the two
correctness bugs identified in the Lesson 03 review.

**Location:** `projects/visionkit/` (still one `src/main.cpp` — splitting into headers is
Lesson 05).

**Carry-over bug fixes (do these first):**

1. **`meanPixel` accumulator width.** Summing `uint8_t` into an `int32_t` overflows on real
   frames (8K × 255 ≈ 8.4 billion > int32 max). Use a wide accumulator (`std::uint64_t`, or
   accumulate into a `double`). Guard the empty case so you never divide by zero.
2. **`printImageSpec` pixels vs bytes.** A *pixel* is `width*height`; *bytes* is
   `width*height*channels*elementSize`. Right now both lines compute the same value. Make
   `pixels = width*height` and `bytes = imageBytes(...)`, and prove the fix by calling it
   with `channels = 3` (the two numbers must now differ).

**Const-correctness requirements:**

3. Audit **every** function signature. Any parameter you only read must be `const&` (large
   objects) or plain value (small built-ins). Any function that mutates must take `&` and
   say so by *not* being const. Confirm `meanPixel` and `firstPixelPtr` take `const&`, and
   `fillPixels` takes `&`.
4. Keep `firstPixelPtr` returning `const std::uint8_t*` and be ready to explain (in a
   comment) *why the parameter's const forces the return's const* — propagation.
5. Route `main`'s byte math through `imageBytes(...)` for both the uint8 and float lines
   (one source of truth; no re-implementing the multiplication inline).
6. Mark true compile-time constants `constexpr` (version numbers, dimensions if fixed) and
   runtime-immutable locals `const`. `main` should have **no** non-const local that is never
   reassigned — if you don't change it, mark it `const`.

**Constraints & best practices:**

- Warning-free (`-Wall -Wextra`), C++17, out-of-source build.
- No `const_cast` anywhere.
- No accidental copies of the pixel buffer (Lesson 03 still applies).
- Every local you never reassign should be `const` — make const the default, mutability the
  exception.

**Concepts you must demonstrate:** `const&` reader vs `&` mutator parameters, low-level
const on a returned pointer, const propagation, `const` vs `constexpr` locals, and the two
bug fixes.

**Stretch (optional):** Add
`std::uint8_t maxPixel(const std::vector<std::uint8_t>& pixels)` using a `const` iterator
(`for (auto it = pixels.cbegin(); it != pixels.cend(); ++it)`), and explain why `cbegin()`
returns a `const_iterator` even though `pixels` is already `const&` here.

**Definition of done:** builds warning-free; both bugs fixed (prove `printImageSpec` with
`channels=3`); every signature's const-ness matches its behavior; no `const_cast`; every
never-reassigned local is `const`/`constexpr`. Show me `main.cpp` + output and I'll review
before Lesson 05 (headers & translation units).
