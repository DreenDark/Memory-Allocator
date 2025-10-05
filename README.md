# Custom Memory Allocator

This project is a simple implementation of `malloc`, `free`, `realloc`, and `calloc` using `sbrk`.  
It manages a freelist of memory blocks to reuse freed memory and reduce calls to the OS.

---

## Features
- `Malloc(size_t n)` → allocate memory
- `Free(void* ptr)` → free memory back to freelist
- `Realloc(void* ptr, size_t n)` → resize a block
- `Calloc(size_t n, size_t size)` → allocate zero-initialized memory

---
## How it works

The allocator maintains a freelist of blocks (Block structs).

When memory is requested, it first checks the freelist.

If no suitable block is found, it calls sbrk to get more memory.

Freed blocks are linked back into the freelist for reuse.

For a detailed line-by-line breakdown, see EXPLANATION.md

## Usage
#include "mem_allocation.h"
#include <stdio.h>

int main() {
    int* arr = (int*)Malloc(5 * sizeof(int));
    if (!arr) {
        printf("Allocation failed!\n");
        return 1;
    }

    for (int i = 0; i < 5; i++) arr[i] = i * 10;

    for (int i = 0; i < 5; i++) printf("%d ", arr[i]);
    printf("\n");

    Free(arr);
    return 0;
}

## Installation
Clone the repository and compile:

```bash
git clone https://github.com/DreenDark/Memory-Allocator.git
cd Memory-Allocator
gcc main.c mem_allocation.c -o program
