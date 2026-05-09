all: mallocTest

mallocTest: duMalloc.o mallocTest.o
	gcc -o mallocTest duMalloc.o mallocTest.o

duMalloc.o: duMalloc.c duMalloc.h
	gcc -c duMalloc.c

mallocTest.o: mallocTest.c duMalloc.h
	gcc -c mallocTest.c

clean:
	rm -f *.o mallocTest
