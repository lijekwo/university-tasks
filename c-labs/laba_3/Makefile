CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
TARGET = laba_3.exe
OBJECTS = main.o deque.o sort.o input.o file.o benchmark.o
TEST_TARGET = test_sort.exe

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(OBJECTS)

main.o: main.c benchmark.h file.h input.h deque.h
	$(CC) $(CFLAGS) -c -o $@ main.c

deque.o: deque.c deque.h
	$(CC) $(CFLAGS) -c -o $@ deque.c

sort.o: sort.c sort.h deque.h
	$(CC) $(CFLAGS) -c -o $@ sort.c

input.o: input.c input.h deque.h
	$(CC) $(CFLAGS) -c -o $@ input.c

file.o: file.c file.h input.h sort.h deque.h
	$(CC) $(CFLAGS) -c -o $@ file.c

benchmark.o: benchmark.c benchmark.h input.h sort.h deque.h
	$(CC) $(CFLAGS) -c -o $@ benchmark.c

$(TEST_TARGET): tests/test_sort.c deque.c sort.c deque.h sort.h
	$(CC) $(CFLAGS) -o $@ tests/test_sort.c deque.c sort.c

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET) $(OBJECTS)
