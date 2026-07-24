# Detecting a hidden copy with the `.data()` address trick (Lesson 03, Exercise C1)

## The question C1 is really asking

When you pass a `std::vector` to a function, you *cannot see* whether a copy
happened — the code looks the same either way:

```cpp
frontByValue(frame);     // did this copy 6 MB?
frontByConstRef(frame);  // did this copy 6 MB?
```

The compiler does the copy (or doesn't) silently. So how do you **prove** it?
You need something observable that differs between "a copy" and "the original".

## The key fact: where a vector's bytes live

A `std::vector<std::uint8_t>` is a tiny 3-pointer object (begin, end, capacity)
that lives on the stack. The actual pixel bytes live on the **heap**, somewhere
else entirely. `vec.data()` returns the address of that heap block.

```
   stack                         heap
 ┌──────────┐               ┌────────────────────┐
 │ frame    │  .data() ───▶ │ 0,0,0,...,0 (6 MB)  │
 │  ptr ────┼───────────────▶                     │
 │  size    │               └────────────────────┘
 │  cap     │
 └──────────┘
```

Two rules:

- **Pass by `const&`** → no copy. The function sees the *same* vector, so
  `frame.data()` inside the function is the **same address** as the caller's.
- **Pass by value** → a full copy. A brand-new heap block is allocated and all
  6 MB are duplicated into it, so `frame.data()` inside the function is a
  **different address**.

The heap address is the observable difference. That's the whole trick.

## Reading your own output

```
By value:  0x71f14ee22010   ← copy: fresh heap block, different address
By const&: 0x71f14f411010   ← original: the real block
```

The two addresses differ → the by-value call allocated and filled a second
6 MB block. Proof of the copy.

> Why do later iterations show a *stable* by-value address (0x…452ed0)?
> Because each loop iteration destroys its vectors at the `}`, freeing the
> heap block, and the allocator hands the *same* freed block back next time.
> That's fine — the point stands: within one iteration, by-value ≠ by-const&.

### Make the proof airtight (recommended tweak)

Right now you compare by-value vs by-const& to *each other*. Cleaner is to
print the **original** address once as a baseline, then show const& matches it
and by-value doesn't:

```cpp
void c1() {
    std::vector<std::uint8_t> frame(6'220'800);
    std::cout << "original: " << static_cast<const void*>(frame.data()) << '\n';
    frontByValue(frame);      // expect a DIFFERENT address
    frontByConstRef(frame);   // expect the SAME address as original
}
```

`static_cast<const void*>` is only there so `std::cout` prints the pointer as a
hex address instead of trying to interpret the bytes as a C-string (which is
what it does for `char*`/`uint8_t*`).

## The numeric argument (the second half of C1)

One FHD RGB frame = 1920 × 1080 × 3 = **6,220,800 bytes ≈ 6.22 MB**.

- By-value at 30 fps = 6.22 MB × 30 = **~187 MB/second** of pure copying —
  memory bandwidth burned for *nothing*, since the function only *reads*.
- By-`const&` copies **8 bytes** (one pointer) per call, regardless of frame
  size: 8 × 30 = 240 bytes/second. ~800,000× less traffic.

This is exactly why every OpenCV signature you'll ever read takes
`const cv::Mat&`, never `cv::Mat`. A `cv::Mat` passed by value is the same
trap at a larger scale.

## One-line takeaway

> `.data()` is the heap address of the pixels. Same address = same buffer (no
> copy); different address = a copy was made. Pass read-only buffers by
> `const&` so the address never changes.
