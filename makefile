CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Werror -g -O0
SRC     := $(wildcard src/*.c)
forge: $(SRC)
	$(CC) $(CFLAGS) $^ -o $@
clean:
	rm -f forge
.PHONY: clean
