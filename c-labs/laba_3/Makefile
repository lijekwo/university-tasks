lab3: main.o deque.o sort.o file.o benchmark.o
	gcc -o lab3 main.o deque.o sort.o file.o benchmark.o

main.o: main.c benchmark.h file.h sort.h deque.h
	gcc -c -o main.o main.c

deque.o: deque.c deque.h
	gcc -c -o deque.o deque.c

sort.o: sort.c sort.h deque.h
	gcc -c -o sort.o sort.c

file.o: file.c file.h deque.h
	gcc -c -o file.o file.c

benchmark.o: benchmark.c benchmark.h sort.h deque.h
	gcc -c -o benchmark.o benchmark.c

run: lab3
	.\lab3.exe

benchmark: lab3
	.\lab3.exe --benchmark

clean:
	del /Q lab3.exe *.o