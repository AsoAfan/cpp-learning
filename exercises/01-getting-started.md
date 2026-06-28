# Exercises — Lesson 01: Getting Started

> Attempt these yourself first. Solutions are **not** provided here by design. When you finish, tell me and I'll review your work like a senior engineer. If you get truly stuck after a serious attempt, ask and I'll give a hint, then more.

Work inside `projects/lesson-01-playground/` for the practice exercises (keep experiments out of the VisionKit project).

---

## A. Practice Exercises

**A1 — Hello, pipeline.**
Write `hello.cpp` that prints a line of your choice. Compile it with `g++ -std=c++17 -Wall -Wextra -o hello hello.cpp` and run it. Confirm the output.

**A2 — See the four stages.**
Run the preprocess, compile-to-assembly, and assemble steps separately:

```bash
g++ -E hello.cpp -o hello.ii
g++ -S hello.cpp -o hello.s
g++ -c hello.cpp -o hello.o
```

Then answer (in a short `notes.md`):

- Roughly how many lines is `hello.ii` vs `hello.cpp`? Why the difference?
- Open `hello.s`. You won't understand all of it — just locate the string you printed.

**A3 — Optimization changes the output binary.**
Compile the same file at `-O0` and `-O2`:

```bash
g++ -std=c++17 -O0 -S hello.cpp -o hello_O0.s
g++ -std=c++17 -O2 -S hello.cpp -o hello_O2.s
```

Do the two assembly files differ? Write one sentence on why optimization level matters even though the source is identical.

## B. Debugging Exercises

**B1 — Trigger a compiler error.**
Delete a semicolon (or misspell `std::cout`). Compile. **Read the message:** which file and line does it point to? Write down the exact error text and what fixed it.

**B2 — Trigger a linker error.**
Add this line *before* `main`, then call `mystery();` inside `main`:

```cpp
void mystery();   // declared, but never defined
```

Compile with `g++ -std=c++17 hello.cpp -o hello`. You should get `undefined reference to 'mystery()'`.

- Does the error name a line number? Why not?
- Is this a compiler error or a linker error? How can you tell?
- Fix it two different ways and describe each.

**B3 — Two mains.**
Create a second file `extra.cpp` that also contains an `int main()`. Try `g++ hello.cpp extra.cpp -o app`. Capture the error. Is it a compiler or linker error? Explain in one sentence.

## C. Optimization / Investigation Challenge

**C1 —** Find out which C++ standards your compiler supports. Try building with `-std=c++20` and `-std=c++23`. Do they work with g++ 13? Note which standard you'd choose for a CV project that must also build on older machines, and why.

## D. Conceptual Questions (answer in your own words)

1. Why does C++ have header files when Python just has `import`?
2. A coworker says "it compiles, so it works." What's wrong with that statement in C++?
3. When you eventually link against OpenCV and see `undefined reference to cv::imread`, which build stage failed, and what category of fix do you reach for (vs. a missing `#include`)?

---

## Long-Term Project Assignment — VisionKit Skeleton

**Objective:** Create the initial, buildable skeleton of `VisionKit`, the CV library we'll grow all course long. This establishes the structure every future lesson plugs into.

**Location:** `projects/visionkit/`

**Requirements:**

1. Create this structure:
   
   ```
   projects/visionkit/
   ├── CMakeLists.txt
   ├── README.md
   ├── .gitignore          # ignore build/
   └── src/
       └── main.cpp
   ```

2. `src/main.cpp` prints a startup banner including a hard-coded version string, e.g. `VisionKit v0.1.0`.

3. `CMakeLists.txt` must:
   
   - require CMake ≥ 3.16 and declare a `project(VisionKit LANGUAGES CXX)`;
   - set the standard to **C++17**, required, with extensions **off**;
   - define an executable target named `visionkit` from `src/main.cpp`;
   - enable `-Wall -Wextra` on that target.

4. Build **out-of-source** and run:
   
   ```bash
   cmake -S projects/visionkit -B projects/visionkit/build
   cmake --build projects/visionkit/build
   ./projects/visionkit/build/visionkit
   ```

5. `README.md`: 3–5 lines stating what VisionKit is and the exact build/run commands.

**Constraints & best practices to apply:**

- Compile cleanly with **zero warnings**.
- Do not commit the `build/` directory (that's what `.gitignore` is for).
- Pin the standard in CMake — don't rely on the compiler default.

**Concepts from this lesson you must demonstrate:** the build pipeline, the standard flag, warning flags, and out-of-source CMake builds.

**Stretch (optional):** Add a second build configuration and report the difference:

```bash
cmake -S projects/visionkit -B projects/visionkit/build-release -DCMAKE_BUILD_TYPE=Release
```

What optimization flags did Release add? (Hint: `cmake --build ... --verbose`, or inspect the build files.)

**Definition of done:** the `visionkit` binary builds with no warnings and prints your banner. Tell me when it's done and I'll review the `CMakeLists.txt` and `main.cpp` before we start Lesson 02.
