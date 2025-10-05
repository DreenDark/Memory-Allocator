#ifndef MEM_ALLOCATION_H
#define MEM_ALLOCATION_H
#include<stddef.h>
void* Malloc(size_t);
void Free(void*);
void* Realloc(void* , size_t);
void* Calloc(size_t , size_t);
#endif
