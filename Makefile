CC = gcc
CFLAGS = -Wall -g

OBJ = main.o parse.o shell.o
tsh: $(OBJ)
	$(CC) $(OBJ) -o tsh

main.o: main.c shell.h parse.h
	$(CC) $(CFLAGS) -c main.c

parse.o: parse.c parse.h
	$(CC) $(CFLAGS) -c parse.c

shell.o: shell.c shell.h
	$(CC) $(CFLAGS) -c shell.c

clean:
	rm -f *.o tsh
