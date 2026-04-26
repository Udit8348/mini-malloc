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

// calloc

// realloc