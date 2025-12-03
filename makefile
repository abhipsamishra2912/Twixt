CC = gcc
CFLAGS = -Wall -g

all: twixt

twixt: main.o game.o board.o input.o move.o
	$(CC) $(CFLAGS) -o twixt main.o game.o board.o input.o move.o

main.o: main.c game.h board.h input.h move.h
	$(CC) $(CFLAGS) -c main.c

game.o: game.c game.h board.h
	$(CC) $(CFLAGS) -c game.c

board.o: board.c board.h game.h
	$(CC) $(CFLAGS) -c board.c

input.o: input.c input.h game.h
	$(CC) $(CFLAGS) -c input.c

move.o: move.c move.h game.h board.h
	$(CC) $(CFLAGS) -c move.c

clean:
	rm -f *.o twixt