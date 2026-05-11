# Mini-Malloc
A collection of allocators I have come across, studied and implemented.
Code written by hand and code reviewed by AI for feedback.

## Allocators
- `arena-alloc`: resettable arena allocator, no c stdlib req, ideal for embedded systems, used [here](https://github.com/vortexgpgpu/vortex/blob/master/tests/kernel/vecadd/vecadd.cpp) to permit device to alloc space for argument buffer

- `tiny-malloc`: hand implementation of simple invasive linked-list based malloc that is general purpose and suitable for basic dynamic memory needs and is based on this [blog](https://mohitmishra786.github.io/chessman/2024/11/24/Everything-About-Memory-Allocators-Write-a-simple-memory-allocator.html)

## CPP Dynamic Memory Abstraction Layers
```
std::vector
    └── new[] / delete[]
            └── malloc / free
                    └── OS memory allocation (mmap, VirtualAlloc, etc.)
```

## Further Reading
- [Memory Alignment Performance](https://amandeepsingh.dev/posts/memory-alignment-performance/)

