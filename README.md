# C++ for Computer Vision & AI — Mentored Learning Repo

A structured, project-based journey to production-quality **C++ for Computer Vision and AI**,
coached lesson by lesson. The repository — not the chat — is the source of truth.

The long-term project is **VisionKit**, a reusable CV library built up incrementally as each
new C++ concept is learned.

## Repository layout

| Path | What's in it |
|------|--------------|
| [`roadmap.md`](roadmap.md) | **Start here.** Every lesson, its status, prerequisites, and the suggested next step. |
| [`CLAUDE.md`](CLAUDE.md) | The coaching contract + operational state (read automatically by Claude Code). |
| `lessons/NN-topic.md` | Self-contained reference notes per lesson. |
| `exercises/NN-topic.md` | Matching exercises (no full solutions by design). |
| `projects/visionkit/` | The evolving long-term CV library. |
| `projects/lesson-NN-playground/` | Throwaway experiments for each lesson (compiled output is gitignored). |

## Requirements

- A C++17 compiler (developed with **g++ 13**)
- **CMake ≥ 3.16** and Make
- **gdb** for the debugging exercises

## Build & run VisionKit

Out-of-source build (the `build/` dir is gitignored):

```bash
cmake -S projects/visionkit -B projects/visionkit/build
cmake --build projects/visionkit/build
./projects/visionkit/build/visionkit
```

## Compiling a playground experiment

```bash
g++ -std=c++17 -Wall -Wextra -o demo demo.cpp && ./demo
```

Compiled binaries and intermediates in playground folders are ignored by git — only `.cpp`
and `.md` files are tracked, so experiments never clutter the repo.

## Resuming with Claude Code (after a fresh clone)

1. Open this folder in Claude Code. It reads [`CLAUDE.md`](CLAUDE.md) automatically for the
   coaching style and repository conventions.
2. Open [`roadmap.md`](roadmap.md) and look at **Suggested Next Lesson** — that's the current
   position. Completed lessons are marked ✅, the active one 🔄.
3. Tell Claude: *"Continue the C++ coaching from the roadmap"* (or name the next lesson).
4. Do the assignment in the active lesson's `exercises/` file, then ask for a review.

> **Note on cross-machine continuity:** progress lives in `roadmap.md` and the `lessons/` +
> `exercises/` files, which travel with the repo. Claude Code's local auto-memory does **not**
> live in the repo, so on a new machine the roadmap is the authoritative record of where you
> are — keep it up to date and continuation stays seamless.
