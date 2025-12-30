# mini malloc
A collection of allocators I have come across, studied and implemented.
Code written by hand and code reviewed by AI for feedback.

## Allocators
1. `arena-alloc`: resettable arena allocator, no c stdlib req, ideal for embedded systems, used [here](https://github.com/vortexgpgpu/vortex/blob/master/tests/kernel/vecadd/vecadd.cpp) to permit device to alloc space for argument buffer
