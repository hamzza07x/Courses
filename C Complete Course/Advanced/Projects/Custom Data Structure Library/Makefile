# make        builds libds.a and the self-test      make test   runs it      make clean
CC ?= gcc
CFLAGS ?= -std=c17 -Wall -Wextra -Wpedantic -g -O1
.PHONY: all test clean
all: ds_test
ds.o: ds.c ds.h
	$(CC) $(CFLAGS) -c ds.c -o ds.o
libds.a: ds.o
	ar rcs $@ $^
ds_test: main.c libds.a
	$(CC) $(CFLAGS) main.c libds.a -o $@
test: ds_test
	./ds_test
clean:
	rm -f *.o *.a ds_test
