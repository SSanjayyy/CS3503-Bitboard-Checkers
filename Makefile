CC=gcc
CFLAGS=-std=c11 -Wall -Wextra -O2
OBJS=main.o bitops.o board.o moves.o io.o

all: checkers

checkers: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJS) checkers