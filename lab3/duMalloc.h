#ifndef DUMALLOC_H
#define DUMALLOC_H

void duInitMalloc();
void* duMalloc(int size);
void duFree(void* ptr);
void duMemoryDump();

#endif
