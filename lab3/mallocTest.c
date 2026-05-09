#include <stdio.h>
#include "duMalloc.h"

void shortTest() {
    printf("duInitMalloc\n");
    duInitMalloc();
    duMemoryDump();

    printf("\nduMalloc a1\n");
    char* a1 = (char*)duMalloc(128);
    duMemoryDump();

    printf("\nMemory access is: Denver\n");
    a1[0] = 'D';
    a1[1] = 'e';
    a1[2] = 'n';
    a1[3] = 'v';
    a1[4] = 'e';
    a1[5] = 'r';

    printf("\nduFree a1\n");
    duFree(a1);
    duMemoryDump();
}

void longTest() {
    printf("duInitMalloc\n");
    duInitMalloc();
    duMemoryDump();

    printf("\nduMalloc a1\n");
    char* a1 = (char*)duMalloc(128);
    duMemoryDump();

    printf("\nduMalloc a2\n");
    char* a2 = (char*)duMalloc(32);
    duMemoryDump();

    printf("\nduMalloc a3\n");
    char* a3 = (char*)duMalloc(56);
    duMemoryDump();

    printf("\nduMalloc a4\n");
    char* a4 = (char*)duMalloc(96);
    duMemoryDump();

    printf("\nduFree a2\n");
    duFree(a2);
    duMemoryDump();

    printf("\nduFree a3\n");
    duFree(a3);
    duMemoryDump();

    printf("\nduMalloc a5\n");
    char* a5 = (char*)duMalloc(40);
    duMemoryDump();

    printf("\nduFree a1\n");
    duFree(a1);
    duMemoryDump();

    printf("\nduMalloc a6\n");
    char* a6 = (char*)duMalloc(1024);  // should fail
    if (a6 == NULL) {
        printf("Call to DuMalloc failed\n");
    }
}

int main() {
    // shortTest();
    longTest();  // <-- Use this for final testing
    return 0;
}
