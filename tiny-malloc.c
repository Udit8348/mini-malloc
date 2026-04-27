/**
 * 
 * tiny malloc:
 * - pedagogical malloc implementation
 * - thread safe freelist implementation
 * - based on "Everything About Memory Allocators: Write A Simple Memory Allocator" by Mohit Mishra
 * 
 */

#include <pthread.h>    // pthread_t
#include <stdlib.h>     // NULL
#include <string.h>

// metadata for heap blocks
typedef struct header {
    unsigned int size;
    unsigned int is_free : 1;
    header_t* next;
} header_t;

header_t* head = NULL, * tail = NULL;
pthread_mutex_t freelist_lock;

// returns ptr to header of suitable block or NULL
extern header_t* get_free_block(size_t s);

// malloc: check free-list for suitable blocks, otherwise grow heap with sbrk
void* malloc (size_t size) {
    if (!size) return NULL;

    pthread_mutex_lock(&freelist_lock);

    // check free list for any available nodes
    header_t* allocation;
    allocation = get_free_block(size);
    if (allocation) {
        allocation->is_free = 0;
        pthread_mutex_unlock(&freelist_lock);

        return (void*)(allocation+1); // abstract metadata away from the caller using ptr arithmetic
    }

    // grow heap for a whole node (data + metadata) with syscall (sbrk)
    void *new = sbrk(sizeof(header_t) + size);
    
    // sbrk failure
    if (new == (void*) -1) {
        pthread_mutex_unlock(&freelist_lock);
        return NULL;
    }

    // set struct fields
    allocation = new;
    allocation->size = size; // tag size of data section
    allocation->is_free = 0;
    allocation->next= NULL;
    
    // add new to free list (basic add to linkedlist with a head and tail ptr operation)
    if (!head) {
        head = allocation;
    }

    if (tail) {
        tail->next = allocation;
    }

    tail = allocation;

    pthread_mutex_unlock(&freelist_lock);

    return (void *)(allocation+1); // abstract metadata away from the caller using ptr arithmetic
}

// free: marks blocks as free. optimized to reduce external fragmentation if the tail node of the free list is freed.
void free(void* ptr) {
    if (!ptr) return;

    pthread_mutex_lock(&freelist_lock);

    // recover the hidden metadata
    header_t* metadata = (header_t*)(ptr-1);
    void* current_program_break = sbrk(0);

    // external fragmentation optimization
    if (ptr + metadata->size == current_program_break) {
        // simple head, tail linked list tail removal operation
        if (head == tail) {
            head = tail = NULL;
        } else {
            // we are forced to do a ll walk to get the pred of the tail pointer
            header_t *tmp = head;
            while (tmp) {
                // stop walk at the tail's direct pred
                if (tmp->next == tail) {
                    tmp->next = NULL;
                    tail = tmp;
                    break;
                }
                tmp = tmp->next;
            }
        }
        
        // Return memory to OS
        sbrk(0 - sizeof(header_t) - metadata->size);
    } else {
        // just mark internal nodes as free
        metadata->is_free = 1;
    }

    pthread_mutex_unlock(&freelist_lock);
}

// calloc: zero out a memory allocation and return
void* calloc(size_t size, unsigned int quantity) {
    // sanitize inputs for nonzero and overflow
    if (!size || !quantity) return NULL;
    size_t total_size = size * quantity;
    if (size != total_size / quantity) return NULL;

    // use malloc to handle internal free-list details
    void* allocation = malloc(total_size);
    if (!allocation) return NULL;

    // clear
    memset(allocation, 0, total_size);
    return allocation;
}

// realloc: resize the provided memory allocation
// as always, we must note that you cannot re-use the ptr passed into realloc because there is no guarantee it will be reallocated at the same address
void* realloc(void* ptr, size_t size) {
    // nothing allocated or allocate zero, just default to this
    if (!ptr || !size) return malloc(size);

    // extract metadata
    header_t* metadata = (header_t*)(ptr-1);
    unsigned int curr_size = metadata->size;
    
    // the current block is suitable for the request, so hand it back
    if (curr_size > size) return ptr;
    
    void* allocation = malloc(size);
    if (allocation) {
        // dst, src, size
        memcpy(allocation, ptr, size);
        free(ptr);
    }

    return allocation;
}