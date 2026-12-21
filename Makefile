CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -std=c99
LDLIBS = -lm

shadowstealth: shadowstealth.c game.c game.h levels.h
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ shadowstealth.c game.c $(LDLIBS)

solve: solve.c game.c game.h levels.h
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ solve.c game.c $(LDLIBS)

test: solve
	./solve

clean:
	rm -f shadowstealth solve

.PHONY: test clean
