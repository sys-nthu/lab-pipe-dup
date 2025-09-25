CC = gcc
CFLAGS = -g -Wall

SOURCES = $(wildcard *.c)

EXECUTABLES = $(patsubst %.c,%,$(SOURCES))

.PHONY: all clean

all: $(EXECUTABLES)

%: %.c
	$(CC) $(CFLAGS) -o $@ $<



%: %.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(EXECUTABLES)

