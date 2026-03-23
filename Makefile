CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

TARGETS = gray pepper compare
COMMON_OBJ = bmp.o

all: $(TARGETS)

gray: gray.o $(COMMON_OBJ)
	$(CC) $(CFLAGS) -o $@ $^

pepper: pepper.o $(COMMON_OBJ)
	$(CC) $(CFLAGS) -o $@ $^

compare: compare.o $(COMMON_OBJ)
	$(CC) $(CFLAGS) -o $@ $^

bmp.o: bmp.c bmp.h
	$(CC) $(CFLAGS) -c bmp.c

gray.o: gray.c bmp.h
	$(CC) $(CFLAGS) -c gray.c

pepper.o: pepper.c bmp.h
	$(CC) $(CFLAGS) -c pepper.c

compare.o: compare.c bmp.h
	$(CC) $(CFLAGS) -c compare.c

clean:
	rm -f *.o $(TARGETS)

re: clean all

.PHONY: all clean re
