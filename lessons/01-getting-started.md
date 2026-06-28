# Lesson 01 — Getting Started: From Source Code to a Running Program

> Self-contained reference. You should be able to revisit this later without rereading the chat.

## Learning Objectives

By the end of this lesson you can:

1. Explain how C++ turns source into a running program, and how that differs from Python/PHP.
2. Name the four stages of the build pipeline and produce the intermediate artifacts yourself.
3. Compile and run a C++ program from the command line with professional warning flags.
4. Explain the difference between a **compiler error** and a **linker error** — and recognize each.
5. Use **CMake** to build a project the way professional C++ teams do.

## Prerequisites

- General programming experience (you have this).
- A working toolchain: `g++`, `cmake`, `make`. (Verified: g++ 13.3.0, CMake 4.3.2.)

## Key Concepts

### 1. Compiled vs. Interpreted — the core mental shift

In **Python** and **PHP**, a runtime reads your source and executes it. There is no separate "build" step you think about; the interpreter is present when your program runs.

In **C++**, a **compiler** translates your source into **native machine code** *ahead of time*. The result is a standalone executable. There is no interpreter and no C++ runtime reading your `.cpp` files at execution time.

```
Python/PHP:   source.py  ──>  [interpreter reads & runs it]      (runtime present)
C++:          source.cpp ──>  [compiler builds machine code] ──>  ./program   (no interpreter)
```

This single fact explains most of what feels different about C++:

|                     | Python / PHP                       | C++                                               |
| ------------------- | ---------------------------------- | ------------------------------------------------- |
| When errors surface | Mostly at runtime                  | Many at **compile time**, before the program runs |
| Types               | Checked at runtime                 | Checked at **compile time** (static typing)       |
| Distribution        | Ship source + interpreter          | Ship one native binary                            |
| Speed               | Interpreter overhead               | Runs as raw machine code                          |
| "It runs" means     | The interpreter accepted this line | It **compiled and linked** successfully           |

### 2. The four-stage build pipeline

What looks like "compiling" is actually four stages:

```
 hello.cpp
    │  (1) PREPROCESS   — expand #include, #define; produces pure C++
    ▼
 hello.ii
    │  (2) COMPILE      — translate C++ → assembly for your CPU
    ▼
 hello.s
    │  (3) ASSEMBLE     — assembly → machine code (an "object file")
    ▼
 hello.o   ┐
 (libs)    │  (4) LINK  — stitch object files + libraries into one executable
    ▼      ┘
 hello      ← runnable program
```

You can run each stage by hand with g++ (great for intuition):

```bash
g++ -E hello.cpp -o hello.ii   # 1. preprocess only
g++ -S hello.cpp -o hello.s    # 2. compile to assembly
g++ -c hello.cpp -o hello.o    # 3. assemble to object file
g++ hello.o     -o hello       # 4. link into an executable
```

Normally you do all four at once: `g++ hello.cpp -o hello`.

### 3. Compiler error vs. linker error (learn to tell them apart)

- A **compiler error** happens in stages 1–3: a single source file is malformed (typo, missing `;`, type mismatch). The message names a **file and line**.
- A **linker error** happens in stage 4: the code is *valid*, but a symbol it refers to (a function, a library) can't be found or is defined twice. Classic message: `undefined reference to 'foo'`. There is **no line number** because it's about wiring pieces together, not parsing one file.

> Misreading a linker error as a code bug is the #1 time-sink for newcomers. We will deliberately trigger both in the exercises.

### 4. `#include` and `main`

```cpp
#include <iostream>     // bring in declarations for std::cout (the preprocessor pastes them in)

int main() {            // THE entry point. Exactly one in a program. Returns an int exit code.
    std::cout << "Hello\n";
    return 0;           // 0 = success (this is the process's exit status)
}
```

- `#include <iostream>` is a **textual** copy-paste done by the preprocessor — not Python's `import` (which loads a module object at runtime). This is why C++ has header files at all; Lesson 05 goes deep here.
- `std::` is a **namespace** qualifier (like a path). `cout` lives in namespace `std` (the standard library).
- `main` returning `int` is the program's exit code, exactly like a shell `$?` — `0` means success.

## Professional Best Practices

- **Always compile with warnings on:** `-std=c++17 -Wall -Wextra`. Treat warnings as real defects. Add `-Werror` in CI to make them fatal.
- **Pin the language standard explicitly** (`-std=c++17`). Never rely on the compiler's default — it varies by version and platform.
- **Use a build system (CMake) from day one.** Typing `g++` by hand does not scale past a couple of files, and every real CV library (OpenCV, ONNX Runtime) ships a CMake integration.
- **Build out-of-source:** generated files go in a `build/` directory, never mixed with source. Keeps the tree clean and `.gitignore`-able.

## Common Mistakes

| Mistake                                     | Symptom                                                 | Fix                                                                      |
| ------------------------------------------- | ------------------------------------------------------- | ------------------------------------------------------------------------ |
| Forgetting `-std=c++17`                     | Modern syntax rejected on older defaults                | Always pass the standard flag (CMake handles this for you)               |
| No warning flags                            | Bugs slip through silently                              | `-Wall -Wextra` always                                                   |
| Confusing compiler vs linker errors         | Hunting a "syntax bug" that is really a missing library | Read the message: line number = compiler; `undefined reference` = linker |
| Editing in `build/` or committing it        | Dirty tree, lost work                                   | Build out-of-source; gitignore `build/`                                  |
| Multiple `main()` functions linked together | `multiple definition of 'main'` (linker)                | One entry point per executable target                                    |

## Performance Considerations

- Ahead-of-time compilation is *why* C++ dominates real-time CV: there is no interpreter loop between your code and the CPU.
- Optimization is a **compiler flag**, not a code change: `-O0` (none, best for debugging) … `-O2` (release default) … `-O3` (aggressive). A pixel loop can run several times faster at `-O2` than `-O0` with identical source.
- Debug vs. Release are different builds: `-O0 -g` (debuggable) vs. `-O2 -DNDEBUG` (fast). CMake models this as `CMAKE_BUILD_TYPE`.

## How This Applies to Computer Vision & AI

- **OpenCV, ONNX Runtime, TensorRT, CUDA** are all distributed as *compiled native libraries*. Using them means your object files get **linked** against theirs in stage 4 — so understanding the linker is not optional; it's how you'll consume every CV library.
- Inference engines are written in C++ precisely *because* AOT-compiled native code gives the latency real-time vision needs.
- The moment we add OpenCV (Phase 6), the difference between "header not found" (compiler) and "undefined reference to `cv::imread`" (linker) will be your daily reality. We're building that instinct now, on a trivial program, so it's free later.

## Complete Example

`hello.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << "VisionKit v0.1 — C++ build pipeline online\n";
    return 0;
}
```

Build and run (your machine):

```bash
g++ -std=c++17 -Wall -Wextra -o hello hello.cpp
./hello
# VisionKit v0.1 — C++ build pipeline online
```

The same program, built the professional way with **CMake**:

`CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.16)
project(VisionKit LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)   # fail if C++17 unavailable, don't silently downgrade
set(CMAKE_CXX_EXTENSIONS OFF)         # use -std=c++17, not -std=gnu++17 (portable)

add_executable(visionkit src/main.cpp)
target_compile_options(visionkit PRIVATE -Wall -Wextra)
```

Configure, build, run:

```bash
cmake -S . -B build          # configure: generate the build system into build/
cmake --build build          # compile + link
./build/visionkit            # run
```

`cmake -S . -B build` reads `CMakeLists.txt` and generates a concrete build system (Makefiles) in `build/`. `cmake --build build` drives it. You edit `CMakeLists.txt`, never the generated files.

## Summary

- C++ is **compiled ahead of time** into native machine code; there is no interpreter at runtime. This is the root of nearly every difference from Python/PHP.
- The build pipeline has four stages: **preprocess → compile → assemble → link**.
- **Compiler errors** (one bad file, has a line number) are different from **linker errors** (`undefined reference`, about wiring pieces together). Telling them apart is a core skill.
- Compile with `-std=c++17 -Wall -Wextra`. Optimization (`-O2`) is a flag, not a rewrite.
- **CMake** is the professional build system and the gateway to every CV library you'll use.

## Related Lessons

- **Next → Lesson 02:** Variables, Types, and the Memory Model (what static typing actually buys you).
- **Lesson 05** revisits `#include` in depth: headers, translation units, and why the preprocessor's copy-paste model exists.

## Exercises

See [`exercises/01-getting-started.md`](../exercises/01-getting-started.md).

## Long-Term Project Assignment

Initialize the **VisionKit** project skeleton — your first deliverable toward the production CV library. Details and acceptance criteria are in the exercise file under *Long-Term Project Assignment*.
