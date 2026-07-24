# Learning Roadmap — C++ for Computer Vision & AI

This is the single source of truth for progress. It is updated after every lesson.

**Legend:** ✅ Completed · 🔄 In Progress · ⬜ Not Started

**Toolchain (verified 2026-06-28):** g++ 13.3.0 · CMake 4.3.2 · GNU Make 4.3 · gdb 15.1 · baseline standard **C++17**.

**Long-term project:** `VisionKit` — a reusable C++ Computer Vision library that grows lesson by lesson into a production-quality system (image I/O, processing, detection, OCR, inference).

> **Note on CMake:** Lesson 01 gives a *minimal* CMake intro (one executable). The dedicated **Lesson 06 — CMake Deep Dive** comes right after Headers & Translation Units (05), because that's the first point where you have multiple files and a real library+executable to organize — which is when CMake's target/linking model actually earns its keep.

---

## Phase 1 — Foundations (from source to working programs)

| # | Lesson | Status | Prerequisites | Project milestone |
|---|--------|--------|---------------|-------------------|
| 01 | Getting Started: the compilation model, first program, intro to CMake | ✅ Completed | none | `VisionKit` skeleton builds & runs |
| 02 | Variables, Types, and the Memory Model | ✅ Completed | 01 | Typed config/values in VisionKit |
| 03 | References and Pointers | ✅ Completed | 02 | Pass data without copying |
| 04 | const Correctness | 🔄 In Progress | 03 | const-correct interfaces |
| 05 | Functions, Headers & Translation Units | ⬜ | 02 | Split VisionKit into headers + sources |
| 06 | **CMake Deep Dive** — targets, libraries, linking, build types, `find_package` | ⬜ | 05 | VisionKit as a library target + executable |
| 07 | Control Flow & `std::vector` basics | ⬜ | 05 | Store pixels in a vector |

## Phase 2 — Memory & Resource Management (the heart of C++)

| # | Lesson | Status | Prerequisites | Project milestone |
|---|--------|--------|---------------|-------------------|
| 08 | Stack vs Heap & Object Lifetime | ⬜ | 07 | Allocate an image buffer |
| 09 | RAII — the core C++ idiom | ⬜ | 08 | RAII image buffer wrapper |
| 10 | Smart Pointers (`unique_ptr`, `shared_ptr`) | ⬜ | 09 | Own image data safely |
| 11 | Copy vs Move Semantics | ⬜ | 10 | Cheap image moves |
| 12 | Rule of Five / Rule of Zero | ⬜ | 11 | Correct `Image` value type |

## Phase 3 — Abstraction & Building the Image Type

| # | Lesson | Status | Prerequisites | Project milestone |
|---|--------|--------|---------------|-------------------|
| 13 | Classes & Encapsulation | ⬜ | 12 | `Image` class skeleton |
| 14 | Constructors, Destructors, Initialization | ⬜ | 13 | Robust `Image` construction |
| 15 | Operator Overloading | ⬜ | 14 | `Matrix` / pixel access ops |
| 16 | Inheritance & Polymorphism (`virtual`) | ⬜ | 14 | Pluggable image filters |
| 17 | Templates & Generic Programming | ⬜ | 15 | Generic `Image<T>` (uint8/float) |

## Phase 4 — STL & Modern C++

| # | Lesson | Status | Prerequisites | Project milestone |
|---|--------|--------|---------------|-------------------|
| 18 | Containers in depth (`vector`, `array`, `span`) | ⬜ | 17 | Efficient buffers |
| 19 | Iterators & Algorithms | ⬜ | 18 | Process pixels with `<algorithm>` |
| 20 | Lambdas & `std::function` | ⬜ | 19 | Per-pixel transforms |
| 21 | Error Handling (exceptions, `std::optional`/`expected`) | ⬜ | 18 | Safe image loading |

## Phase 5 — Performance & Systems

| # | Lesson | Status | Prerequisites | Project milestone |
|---|--------|--------|---------------|-------------------|
| 22 | Memory Layout & Cache Locality | ⬜ | 18 | Row-major pixel layout |
| 23 | SIMD Concepts | ⬜ | 22 | Vectorized pixel ops |
| 24 | Multithreading & Synchronization | ⬜ | 22 | Parallel image processing |
| 25 | Profiling & Optimization | ⬜ | 24 | Benchmark the pipeline |

## Phase 6 — Computer Vision & AI Integration

| # | Lesson | Status | Prerequisites | Project milestone |
|---|--------|--------|---------------|-------------------|
| 26 | Integrating OpenCV | ⬜ | 21, 06 | Load/save real images |
| 27 | Image Processing Pipeline | ⬜ | 26 | Filters, resize, color convert |
| 28 | Bounding Boxes, IoU, NMS | ⬜ | 19 | Detection post-processing |
| 29 | ONNX Runtime Inference | ⬜ | 26 | Run a real model |
| 30 | OCR Pipeline (detection + recognition) | ⬜ | 29 | End-to-end OCR |
| 31 | Deployment & Real-time Systems | ⬜ | 29 | Optimized inference app |

> Lessons beyond Phase 6 (TensorRT, CUDA, edge deployment) will be planned once we reach integration.

---

## Completed Projects

- **VisionKit skeleton** (Lesson 01, 2026-06-28) — CMake project, C++17, `-Wall -Wextra`, prints startup banner. Builds clean and runs. _README build commands deferred to Lesson 06 (CMake)._
- **VisionKit typed config** (Lesson 02, 2026-06-29) — `constexpr` version constants; image-spec report with fixed-width types and overflow-safe `size_t` byte math.
- **VisionKit gets functions** (Lesson 03, 2026-07-25) — monolithic `main` refactored into free functions with correct parameter passing (`const&` readers, `&` mutators, small built-ins by value); `firstPixelPtr` returns `const uint8_t*` (const propagation). Review carried two fixes into Lesson 04.

## Milestones

- **2026-06-28** — Toolchain verified; roadmap created.
- **2026-06-28** — Lesson 01 completed; VisionKit skeleton builds & runs. Dedicated CMake lesson (06) added to syllabus.
- **2026-06-29** — Lesson 02 completed; types, memory model, overflow, normalization. VisionKit gains typed config.
- **2026-07-25** — Lesson 03 completed; references, pointers, `const&`, dangling/null, copy detection via `.data()`. VisionKit refactored into free functions. Lesson 04 (const correctness) started; carries two correctness fixes (`meanPixel` accumulator, `printImageSpec` pixels/bytes).

## Suggested Next Lesson

➡️ **Lesson 04 — const Correctness** (in progress — make VisionKit's interfaces tell the truth about read vs. mutate; finish the two carried-over bug fixes). Next after: **Lesson 05 — Functions, Headers & Translation Units**.
