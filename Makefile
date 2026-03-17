## Do not change this file
TARGETS=parser_tester test_env

HEADERS=tsh.h
OBJECTS= parse.o builtin.o jobs.o term.o

CFLAGS= -Wall -Werror -g

.PHONY: all update clean

all: $(TARGETS)

%.o: %.c $(HEADERS)
	gcc $(CFLAGS) -c -o $@ $<

parser_tester: parser_tester.c $(OBJECTS) $(HEADERS)
	gcc $(CFLAGS) parser_tester.c $(OBJECTS) -o parser_tester

test_env: test_env.c $(OBJECTS)  $(HEADERS)
	gcc $(CFLAGS) test_env.c $(OBJECTS) -o test_env

check-format: parse.c builtin.c jobs.c
	clang-format --dry-run -Werror parse.c
	clang-format --dry-run -Werror builtin.c
	clang-format --dry-run -Werror jobs.c

clean:
	rm -f $(TARGETS) $(OBJECTS)
