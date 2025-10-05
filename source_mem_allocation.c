#include "mem_allocation.h"
#include <stdlib.h>
#include <stdio.h>
#include<unistd.h>
#include<string.h>
typedef struct Block{
    size_t size;
    struct Block* next;
}Block;
static Block* freelist=NULL;
void* Malloc(size_t n){
    Block* prev=NULL;
    Block* curr=freelist;
    while(curr){
        if(curr->size>=n){
            if(prev){
                prev->next=curr->next;}
            else
              freelist=curr->next;
        
        return(void*)(curr+1);}
        prev=curr;
        curr=curr->next;
    }
    Block* new_block=sbrk(sizeof(Block)+n);
    if(new_block==((void*)-1)){return NULL;}
    new_block->size=n;
    return (void*)(new_block+1);
}
void Free(void* ptr){
    if(!ptr) return;
    Block* block=(Block*)ptr-1;
    block->next=freelist;
    freelist=block;
}
void* Realloc(void* n,size_t x){
    if(n==NULL)return Malloc(x);
    Block* block=(Block*)n-1;
    if(block->size>=x)return n;
    void* new_block=Malloc(x);
    if(!new_block)return NULL;
    memcpy(new_block,n,block->size);
    Free(n);
    return new_block;
}
void* Calloc(size_t x,size_t n){
    char* calloc=sbrk(x*n);
    if(calloc==(void*)-1)return NULL;
    for(size_t i=0;i<(x*n);i++){calloc[i]=0;}
    return (void*)(calloc);
}
