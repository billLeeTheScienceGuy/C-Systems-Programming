/**
 * @file myHeap.c
 * @brief Implementation of a custom dynamic memory allocator utilizing an 
 * implicit free list, best-fit placement, and bit-masked headers.
 * @author Bill Lee
 * @date Fall 2022
 */

#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <stdio.h>
#include <string.h>
#include "myHeap.h"

/* Override standard malloc to enforce usage of custom allocator during testing */
void* malloc(size_t size) {
    return NULL;
}

/**
 * @struct blockHeader
 * @brief Header for each allocated and free block.
 * Size is always a multiple of 8. The two least significant bits 
 * are used to store status flags:
 * Bit0 (LSB): 0 = free block, 1 = allocated block
 * Bit1: 0 = previous block is free, 1 = previous block is allocated
 */
typedef struct blockHeader {           
    int size_status;
} blockHeader;         

/* Global State Pointers */
blockHeader *heapStart = NULL; 
int allocated_once = 0;   

/**
 * @brief Initializes the heap using mmap with 8-byte payload alignment.
 */
int myInit(int sizeOfRegion) {    
    int pagesize;
    int padsize;
    int fd;
    int allocsize;
    void* mmap_ptr; 

    if (allocated_once != 0) {
        fprintf(stderr, "Error: InitHeap has allocated space during a previous call\n");
        return -1;
    }

    if (sizeOfRegion <= 0) {
        fprintf(stderr, "Error: Requested block size is not positive\n");
        return -1;
    }

    pagesize = getpagesize();
    padsize = sizeOfRegion % pagesize;
    padsize = (pagesize - padsize) % pagesize;
    allocsize = sizeOfRegion + padsize;

    fd = open("/dev/zero", O_RDWR);
    if (-1 == fd) {
        fprintf(stderr, "Error: Cannot open /dev/zero\n");
        return -1;
    }

    mmap_ptr = mmap(NULL, allocsize, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0);
    if (MAP_FAILED == mmap_ptr) {
        fprintf(stderr, "Error: mmap cannot allocate space\n");
        allocated_once = 0;
        return -1;
    }
  
    allocated_once = 1;

    /* 4-byte padding at the start guarantees 8-byte payload alignment */
    heapStart = (blockHeader*)((char*)mmap_ptr + 4);

    /* Initialize the first free block */
    blockHeader *current = heapStart;
    int freeSize = allocsize - 8; 
    current->size_status = freeSize + 2; /* Set p-bit to 1 */
    
    /* Set up the Footer for the free block */
    blockHeader *footer = (blockHeader*)((char*)current + freeSize - 4);
    footer->size_status = freeSize;

    /* Set up the End Mark */
    blockHeader *endMark = (blockHeader*)((char*)current + freeSize);
    endMark->size_status = 1;

    return 0;
}

/**
 * @brief Allocates a block of memory using a Best-Fit placement algorithm.
 */
void* myAlloc(int size) {
    if (size <= 0) return NULL;

    /* Calculate block size including header, ensuring multiple of 8 */
    int reqSize = size + sizeof(blockHeader); 
    if (reqSize % 8 != 0) {
        reqSize = ((reqSize / 8) + 1) * 8;
    }

    blockHeader *current = heapStart;
    blockHeader *best = NULL;

    /* Traverse implicit list for best fit */
    while (current->size_status != 1) {
        int is_used = current->size_status & 1;
        int currSize = current->size_status & ~3; 

        if (is_used == 0 && currSize >= reqSize) {
            if (best == NULL || currSize < (best->size_status & ~3)) {
                best = current;
            }
        }
        current = (blockHeader*)((char*)current + currSize);
    }

    if (best == NULL) return NULL; /* Out of memory */

    int bestSize = best->size_status & ~3;
    int p_status = best->size_status & 2;

    /* Split block if remainder is large enough (min block size is 8 bytes) */
    if ((bestSize - reqSize) >= 8) {
        best->size_status = reqSize | p_status | 1; 

        blockHeader *next = (blockHeader*)((char*)best + reqSize);
        int nextSize = bestSize - reqSize;
        next->size_status = nextSize | 2; /* p-bit is 1, a-bit is 0 */

        /* Set footer for the new free block */
        blockHeader *nextFooter = (blockHeader*)((char*)next + nextSize - 4);
        nextFooter->size_status = nextSize;
    } else {
        /* Do not split */
        best->size_status = bestSize | p_status | 1; 
        
        blockHeader *next = (blockHeader*)((char*)best + bestSize);
        if (next->size_status != 1) {
            next->size_status |= 2; /* Update next block's p-bit */
        }
    }

    return (void*)((char*)best + sizeof(blockHeader));
}

/**
 * @brief Frees an allocated block and updates boundary tags.
 */
int myFree(void *ptr) {
    if (ptr == NULL) return -1;

    blockHeader *curr = (blockHeader*)((char*)ptr - sizeof(blockHeader));

    int is_used = curr->size_status & 1;
    if (is_used == 0) return -1; /* Double free or invalid pointer */

    int currSize = curr->size_status & ~3;

    /* Clear the allocation bit */
    curr->size_status &= ~1;

    /* Set the footer for the newly freed block */
    blockHeader *footer = (blockHeader*)((char*)curr + currSize - 4);
    footer->size_status = currSize;

    /* Update the next block's p-bit */
    blockHeader *next = (blockHeader*)((char*)curr + currSize);
    if (next->size_status != 1) {
        next->size_status &= ~2; 
    }

    return 0;
}

/**
 * @brief Merges adjacent free blocks to resolve external fragmentation.
 */
int coalesce(void) {
    int coalesce_count = 0;
    blockHeader *current = heapStart;

    while (current->size_status != 1) {
        int is_used = current->size_status & 1;
        int currSize = current->size_status & ~3;

        if (is_used == 0) {
            blockHeader *next = (blockHeader*)((char*)current + currSize);
            int next_used = next->size_status & 1;

            /* Check if the adjacent block is also free */
            if (next->size_status != 1 && next_used == 0) {
                int nextSize = next->size_status & ~3;
                
                /* Combine sizes */
                currSize += nextSize;
                current->size_status = currSize | (current->size_status & 2); 
                
                /* Update the footer at the end of the newly merged block */
                blockHeader *footer = (blockHeader*)((char*)current + currSize - 4);
                footer->size_status = currSize;

                coalesce_count++;
                continue; /* Re-evaluate current block in case the next-next block is also free */
            }
        }
        current = (blockHeader*)((char*)current + currSize);
    }

    return coalesce_count > 0 ? 0 : -1;
}

/**
 * @brief Diagnostic utility to print the current state of the heap.
 */
void dispMem(void) {
    int counter = 1;
    int used_size = 0;
    int free_size = 0;
    int is_used = -1;

    int t_size = 0;
    char status[6];
    char p_status[6];
    char *t_begin = NULL;
    char *t_end = NULL;
    
    blockHeader *current = heapStart;

    if (current == NULL) {
        fprintf(stdout, "Error: myInit hasn't been called\n");
        return;
    }

    fprintf(stdout, "*********************************** Block List **********************************\n");
    fprintf(stdout, "No.\tStatus\tPrev\tt_Begin\t\tt_End\t\tt_Size\n");
    fprintf(stdout, "---------------------------------------------------------------------------------\n");

    while (current->size_status != 1) {
        t_begin = (char*)current;
        t_size = current->size_status;
    
        if (t_size & 1) {
            strcpy(status, "alloc");
            is_used = 1;
            t_size = t_size - 1;
        } else {
            strcpy(status, "FREE ");
            is_used = 0;
        }

        if (t_size & 2) {
            strcpy(p_status, "alloc");
            t_size = t_size - 2;
        } else {
            strcpy(p_status, "FREE ");
        }

        if (is_used) 
            used_size += t_size;
        else 
            free_size += t_size;

        t_end = t_begin + t_size - 1;
    
        fprintf(stdout, "%d\t%s\t%s\t0x%08lx\t0x%08lx\t%4i\n", counter, status, 
        p_status, (unsigned long int)t_begin, (unsigned long int)t_end, t_size);
    
        current = (blockHeader*)((char*)current + t_size);
        counter = counter + 1;
    }

    fprintf(stdout, "---------------------------------------------------------------------------------\n");
    fprintf(stdout, "*********************************************************************************\n");
    fprintf(stdout, "Total used size = %4d\n", used_size);
    fprintf(stdout, "Total free size = %4d\n", free_size);
    fprintf(stdout, "Total size      = %4d\n", used_size + free_size);
}