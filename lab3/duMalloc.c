#include <stdio.h>
#include <string.h>
#include "duMalloc.h"

#define HEAP_SIZE (128 * 8)

typedef struct memoryBlockHeader {
    int size;
    struct memoryBlockHeader* next;
} memoryBlockHeader;

unsigned char heap[HEAP_SIZE];
memoryBlockHeader* freeListHead = NULL;

void duInitMalloc() {
    memset(heap, 0, HEAP_SIZE);
    freeListHead = (memoryBlockHeader*)heap;
    freeListHead->size = HEAP_SIZE - sizeof(memoryBlockHeader);
    freeListHead->next = NULL;
}

void duMemoryDump() {
    printf("MEMORY DUMP\n");
    printf("Free List\n");
    memoryBlockHeader* current = freeListHead;
    while (current) {
        int offset = (unsigned char*)current - heap;
        printf("Block at %p (offset: %d), size %d\n", (void*)current, offset, current->size);
        current = current->next;
    }
}

void* duMalloc(int size) {
    if (size % 8 != 0) {
        size += 8 - (size % 8);
    }

    memoryBlockHeader* prev = NULL;
    memoryBlockHeader* curr = freeListHead;

    while (curr != NULL) {
        if (curr->size >= size + sizeof(memoryBlockHeader)) {
            memoryBlockHeader* newFree = (memoryBlockHeader*)((unsigned char*)curr + sizeof(memoryBlockHeader) + size);
            newFree->size = curr->size - size - sizeof(memoryBlockHeader);
            newFree->next = curr->next;

            if (prev == NULL) {
                freeListHead = newFree;
            } else {
                prev->next = newFree;
            }

            curr->size = size;
            curr->next = NULL;

            return (void*)((unsigned char*)curr + sizeof(memoryBlockHeader));
        }

        prev = curr;
        curr = curr->next;
    }

    return NULL;
}

void duFree(void* ptr) {
    if (!ptr) return;

    memoryBlockHeader* block = (memoryBlockHeader*)((unsigned char*)ptr - sizeof(memoryBlockHeader));

    memoryBlockHeader* prev = NULL;
    memoryBlockHeader* curr = freeListHead;

    while (curr != NULL && curr < block) {
        prev = curr;
        curr = curr->next;
    }

    if (prev == NULL) {
        block->next = freeListHead;
        freeListHead = block;
    } else {
        block->next = curr;
        prev->next = block;
    }
}
