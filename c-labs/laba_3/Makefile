TARGET = laba_3.exe
OBJECTS = main.o deque.o sort.o input.o file.o benchmark.o

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	gcc -o $(TARGET) $(OBJECTS)

main.o: main.c benchmark.h file.h input.h deque.h
	gcc -c -o main.o main.c

deque.o: deque.c deque.h
	gcc -c -o deque.o deque.c

sort.o: sort.c sort.h deque.h
	gcc -c -o sort.o sort.c

input.o: input.c input.h deque.h
	gcc -c -o input.o input.c

file.o: file.c file.h input.h sort.h deque.h
	gcc -c -o file.o file.c

benchmark.o: benchmark.c benchmark.h input.h sort.h deque.h
	gcc -c -o benchmark.o benchmark.c 

clean:
	rm -f $(TARGET) $(OBJECTS)