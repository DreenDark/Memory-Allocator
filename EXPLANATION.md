# Memory Allocator – Explanation

This document explains my custom memory allocator line by line.  
It helps both future me and anyone else understand the purpose and logic behind each part.

---

## Header Files (Lines 1–5)
```c
#include "mem_allocation.h"
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
mem_allocation.h → my own header file with the function declarations (Malloc, Free, etc.).

<stdlib.h> → general C utilities (like NULL).

<stdio.h> → for debugging with printf if needed.

<unistd.h> → gives access to sbrk(), which I use to request memory from the OS
-------------
typedef struct Block {
    size_t size;
    struct Block* next;
} Block;

Defines a metadata structure for each memory block.

size → stores how many bytes the user requested.

next → pointer to the next free block in the freelist (linked list).

typedef → lets us use Block instead of struct Block everywhere.
--------------
static Block* freelist = NULL;

freelist keeps track of all freed blocks that can be reused.

Declared static, so it’s only visible inside this .c file (not accessible from outside).

Starts as NULL because initially no memory has been allocated or freed.
-------------
void* Malloc(size_t n)

Custom replacement for the standard malloc.

Goal: return a usable pointer to at least n bytes of memory.

Process

Search freelist

Looks for a free block big enough (curr->size >= n).

If found, remove it from freelist and return it.

If not found → request new memory

Uses sbrk(sizeof(Block) + n) to ask the OS for memory.

Stores metadata (size = n) in the Block header.

Returns (void*)(new_block + 1) → skips metadata and gives user memory.
--------------
void Free(void* ptr)

Custom replacement for free.

Takes a pointer previously returned by Malloc or Realloc.

Process

If ptr == NULL, do nothing.

Otherwise, move back one block: (Block*)ptr - 1 → finds the metadata.

Insert this block into the freelist:

block->next = freelist;

freelist = block;

This way, the freed block can be reused in future Malloc calls.
--------------
void* Realloc(void* n, size_t x)

Custom replacement for realloc.

Resizes a block of memory to x bytes.

Cases

If n == NULL → just behaves like Malloc(x).

If current block is big enough (block->size >= x) → return the same pointer.

Otherwise:

Allocate a new block with Malloc(x).

Copy old data with memcpy.

Free the old block.

Return new pointer.
--------------
void* Calloc(size_t x, size_t n)

Custom replacement for calloc.

Allocates x * n bytes and initializes them to zero.

Process

Request memory with sbrk(x*n).

Check if sbrk failed ((void*)-1).

Fill memory with zeros using a loop:
Custom replacement for calloc.

Allocates x * n bytes and initializes them to zero.

Process

Request memory with sbrk(x*n).

Check if sbrk failed ((void*)-1).

Fill memory with zeros using a loop:
for (int i = 0; i < (x*n); i++) {
    calloc[i] = 0;
}
------------
Summary

Malloc → allocates memory, tries freelist first.

Free → puts memory back into freelist.

Realloc → resizes memory, possibly moves it.

Calloc → allocates and zeroes memory.

Freelist → simple linked list of reusable blocks.

This is a minimal custom allocator and a learning exercise.
It doesn’t handle advanced features like block splitting, coalescing, or alignment — but it demonstrates the core idea behind how malloc/free might work internally.