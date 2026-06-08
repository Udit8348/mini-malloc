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
- [Memory Management with std::allocator](https://www.modernescpp.com/index.php/memory-management-with-std-allocator/)
- [The Jemalloc Allocator](https://www.kuniga.me/blog/2025/07/15/jemalloc.html)
- [PartitionAlloc Design](https://chromium.googlesource.com/chromium/src/+/main/base/allocator/partition_allocator/PartitionAlloc.md)
- [C++ Arena Allocation Guide](https://protobuf.dev/reference/cpp/arenas/)
- [Local ('Arena') Memory Allocators](https://www.youtube.com/watch?v=nZNd5FjSquk)
- [Simulation of High Performance Allocators](/downloads)
- [Composing High Performance Memory Allocators](/downlaods)
- [How Much Does Your Memory Allocator Overallocate?](https://lemire.me/blog/2025/12/30/by-how-much-does-your-memory-allocator-overallocates/)


## Open Source Projects
- https://github.com/cacay/MemoryPool
- https://github.com/emeryberger/Malloc-Implementations
- https://github.com/ennorehling/dlmalloc
- https://github.com/arjun024/memalloc
- https://github.com/mjansson/rpmalloc
- https://github.com/plasma-umass/Mesh (automatically reduces the memory footprint of c/c++ applications)
- https://github.com/google/minimalloc (light weight memory allocator for hardware-accelerated machine learning)
- https://github.com/zakarumych/gpu-alloc (implementation agnostic memory allocator for Vulkan-like APIs)
- https://github.com/SamSaffron/allocator_bench
- https://github.com/sebseager/mind-malloc-bench

## MiMalloc
- https://github.com/microsoft/mimalloc
- Portable code, small library size, distributed friendly, dynamic configuration
- Modern library compared to other titans


## Glossary & General Allocator Design
- Arena: Implies a larger allocation space (1Gb+)
- Segment!
- Page
- Huge Pages
- Large Pages
- `fork`: copy-on-write can cause a huge spike
- Block
- Heap: Can be associated with arenas using a tag.
- Theap: Thread Local Heap
- Owned (Introspection)
- Heap Tag
- Reserve
- Region
- Backed
- Group Deallocation (Heap)
- Secure Mode
- Blowup
- Worst Case Allocation Times (WCAT)
- Lock Free
- First Class Heaps
- Atomics
- TSAN?
- Weak Memory Model (GenMC):
- Interleaved (NUMA)
- Aligned(At): Follow system alignment or provide your own
- Typed Allocation (C++ Style)
- Classes
- Eager Commit
- Purge Delay
- Purge Decommits
- Free List
- Time Out: large allocations can take a long time if you ask for a large contiguous region and heavy fragmentation exists.
- Shared Static Library: Lets you include custom allocators implementations which can be elegantly bound to `new` and `delete`
- Runtime Options
- Heartbeat
- Deferred Freeing
- Reference Counting

## Analysis Tools
Memory allocations have a lot of moving parts. We need dedicated tools to detect what is happening. They incur an instrumentation overhead, but offer more insight than otherwise.

- Valgrind
- Address Sanitizer

## Glossary for Allocator Stats & Metrics
(https://microsoft.github.io/mimalloc/using.html)
(https://microsoft.github.io/mimalloc/group__stats.html#structmi__stats__s)
### Pages
- Touched
- Abandoned
- Reclaima
- Reclaimf
- Reabandon
- Waits
- Extended
- Retire
- Searches

### Arenas
- Reserved
- Committed
- Reset
- Purged
- Rollback
- mmaps
- Commits
- Resets
- Purges
- Gaurded
- Heaps


### Process
- Threads
- numa nodes
- Elapsed
- Process
- Working Set Size
- Page Faults

## Glossary for Security
- Secure
- Buffer Overflow: Writing past a allocations dedicated size. Caught with padding. Need to have a sufficiently sized buffer!
- Keys / Canaries
- Double Free: freeing can yield an allocation to another process, so if you use that handle to free again you can interfere with someone else's space
- Extension vs. Resuse: Freelists are initialized in a random order and allocation randomly chooses between extension and reuse within a page to mitigate against attacks that rely on predictable behavior
- Padding: implied at the end of a block to detect overflows
- Debug Mode: packing with more metadata (space tradeoff)
- Guard Page

## Operating Systems
- Static / Dynamic Linking
- Override(s): specific functions that get redirected (https://microsoft.github.io/mimalloc/overrides.html)

