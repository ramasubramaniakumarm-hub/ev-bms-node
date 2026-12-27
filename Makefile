CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic -Isrc
CORE = src/bms.c src/can.c
.PHONY: demo test
demo:
	$(CC) $(CFLAGS) $(CORE) src/main.c -o demo
	./demo
test:
	$(CC) $(CFLAGS) $(CORE) tests/test.c -o tests/run
	./tests/run
