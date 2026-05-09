#include <stdio.h>
#include <string.h>
#include "duMallocv1.h"

typedef struct memoryBlockHeader {
    int free;
    int size;
    struct memoryBlockHeader* next;
} memoryBlockHeader;

unsigned char heap[HEAP_SIZE];
memoryBlockHeader* freeList = NULL;

void duInitMalloc(int strategy) {
    (void)strategy;  // suppress unused variable warning
    memset(heap, 0, HEAP_SIZE);
    freeList = (memoryBlockHeader*)heap;
    freeList->free = 1;
    freeList->size = HEAP_SIZE - sizeof(memoryBlockHeader);
    freeList->next = NULL;
}

void duMemoryDump() {
    printf("MEMORY DUMP\n");
    memoryBlockHeader* current = freeList;
    while (current) {
        int offset = (int)((unsigned char*)current - heap);
        printf("Free block at %p (offset: %d), size %d\n", (void*)current, offset, current->size);
        current = current->next;
    }
}
