/**
 * 
 * resettable arena allocator:
 *  - use a fixed heap size for mem pool
 *  - track alloced space using a pointer
 *  - ideal in embedded systems where no c stdlib is available (bare metal programming): bootloader, early kernel init, small micro controller to init memory
 * 
 */
 
 // 256 byte address pool
 #define u8 unsigned char
 #define HEAP_SIZE (1u << 8)

 // hack for alignment 
 typedef union {
    u8 pool[HEAP_SIZE];
    long align;
 } heap_t;
 
 static heap_t _heap;
 u8 _data_pool_offset = 0;

 void* arena_alloc(u8 sz) {
    // risks overflow due with limited bits
    /*
        if (_data_pool_offset + sz > (u8) HEAP_SIZE) {
            return 0;
        }
    */

    if (sz > HEAP_SIZE - _data_pool_offset) {
        return 0;
    }

    // get address marking start of allocation
    void* alloc = &_heap.pool[_data_pool_offset];

    // move offset
    _data_pool_offset += sz;

    return alloc;
 }


 void arena_free(void) {
    // primitive free, since we track no meta data
    _data_pool_offset = 0;
 }