CC = gcc
CFLAGS = -Wall -Wextra

.PHONY: all clean

all: trabalho

trabalho: trabalho.c
	$(CC) $(CFLAGS) trabalho.c -o trabalho -lm

clean:
	rm -f trabalho