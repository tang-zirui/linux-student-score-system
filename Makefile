CC = gcc
CFLAGS = -g -Wall

.PHONY: all clean

all: score_system

score_system: main.o student_func.o
	$(CC) $(CFLAGS) -o score_system main.o student_func.o

main.o: main.c student.h
	$(CC) $(CFLAGS) -c main.c

student_func.o: student_func.c student.h
	$(CC) $(CFLAGS) -c student_func.c

clean:
	rm -f main.o student_func.o score_system
