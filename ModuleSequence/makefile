CC=gcc
CFLAGS=-W -Wall -Werror

testsequence: sequence.o test_sequence.o
	$(CC) test_sequence.o sequence.o list_x86_64.o hash_x86_64.o -o testsequence -lm
main.o: test_sequence.c sequence.h
	$(CC) -c $(CFLAGS) test_sequence.c
fonc.o: sequence.c sequence.h
	$(CC) -c $(CFLAGS) sequence.c
clear:
	rm -f test_sequence.o sequence.o testsequence