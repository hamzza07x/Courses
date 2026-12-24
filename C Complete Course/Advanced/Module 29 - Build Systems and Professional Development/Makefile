# GNU Make build for Module 29.  Usage:  make | make static | make shared | make test | make clean
CC      ?= gcc
CSTD    := -std=c17
WARN    := -Wall -Wextra -Wpedantic
CFLAGS  ?= -O2 -g
ALLFLAGS := $(CSTD) $(WARN) $(CFLAGS)
APP     := app
SRC_MAIN := build_systems_and_professional_development.c

.PHONY: all static shared test clean
all: static shared

# object files are rebuilt only when their source or header changes
%.o: %.c libgreet.h
	$(CC) $(ALLFLAGS) -c $< -o $@

libgreet.a: libgreet.o
	ar rcs $@ $^

# position-independent code is required for shared libraries
libgreet_pic.o: libgreet.c libgreet.h
	$(CC) $(ALLFLAGS) -fPIC -c $< -o $@

libgreet.so: libgreet_pic.o
	$(CC) -shared -o $@ $^

static: $(SRC_MAIN) libgreet.a
	$(CC) $(ALLFLAGS) $(SRC_MAIN) libgreet.a -o $(APP)_static   # name the archive: -lgreet would prefer libgreet.so if it exists

shared: $(SRC_MAIN) libgreet.so
	$(CC) $(ALLFLAGS) $(SRC_MAIN) -L. -lgreet -Wl,-rpath,'$$ORIGIN' -o $(APP)_shared

test: all
	./$(APP)_static > /dev/null && ./$(APP)_shared > /dev/null && echo "smoke test passed"

clean:
	rm -f *.o *.a *.so $(APP)_static $(APP)_shared
