#ifndef DUMALLOCV1_H
#define DUMALLOCV1_H

#define HEAP_SIZE 1024
#define FIRST_FIT 0
#define BEST_FIT 1

void duInitMalloc(int strategy);
void duMemoryDump();

#endif
