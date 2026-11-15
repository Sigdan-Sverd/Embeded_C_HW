CC = gcc
CFLAGS = -Wall -Wextra

all: temp_prog

temp_prog: main.o temp_api.o
	$(CC) $(CFLAGS) main.o temp_api.o -o temp_prog
main.o: main.c temp_api.h
	$(CC) $(CFLAGS) -c main.c
temp_api.o: temp_api.c temp_api.h
	$(CC) $(CFLAGS) -c temp_api.c

clean:
	rm -f *.o temp_prog
