/**
 * @file myHeap.h
 * @brief Interface definitions for the custom dynamic memory allocator.
 * @author Bill Lee
 * @date Fall 2022
 */

#ifndef __MY_HEAP_H__
#define __MY_HEAP_H__

#include <stddef.h>

/**
 * @brief Initializes the heap by requesting memory from the OS.
 * @param sizeOfRegion The requested size in bytes.
 * @return 0 on success, -1 on failure.
 */
int   myInit(int sizeOfRegion);

/**
 * @brief Allocates a block of memory on the custom heap.
 * @param size The number of payload bytes requested.
 * @return Pointer to the allocated memory, or NULL if out of memory.
 */
void* myAlloc(int size);

/**
 * @brief Frees a previously allocated block of memory.
 * @param ptr Pointer to the memory block.
 * @return 0 on success, -1 on invalid pointer.
 */
int   myFree(void *ptr);

/**
 * @brief Traverses the heap to merge adjacent free blocks.
 * @return 0 on success, -1 on failure.
 */
int   coalesce(void);

/**
 * @brief Debugging utility to print the current state of the heap.
 */
void  dispMem(void);

#endif /* __MY_HEAP_H__ */