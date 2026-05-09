#include <stdio.h>
#include "duMallocv1.h"

int main() {
    duInitMalloc(FIRST_FIT);
    duMemoryDump();
    return 0;
}
