CC = clang-21
CFLAGS = -Wall -Wextra -Werror -ggdb -std=c23
CFLAGS += -fsanitize=address -fsanitize=undefined

always:
	mkdir -p build

test: tests/test.c always
	$(CC) $(CFLAGS) -Iinc -o vuikd/test tests/test.c
	./test

main: main.c always
	$(CC) $(CFLAGS) -o build/main main.c

run: main
	./main

