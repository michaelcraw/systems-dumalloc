all: mallocTestv1

mallocTestv1: duMallocv1.o mallocTestv1.o
	gcc -o mallocTestv1 duMallocv1.o mallocTestv1.o

duMallocv1.o: duMallocv1.c duMallocv1.h
	gcc -c duMallocv1.c

mallocTestv1.o: mallocTestv1.c duMallocv1.h
	gcc -c mallocTestv1.c

clean:
	rm -f *.o mallocTestv1
