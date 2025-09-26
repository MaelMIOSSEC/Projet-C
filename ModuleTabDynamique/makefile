CC=gcc
CFLAGS=-W -Wall -Werror

testTabDynamique: TabDynamique.o test_TabDynamique.o
	$(CC) test_TabDynamique.o TabDynamique.o -o testTabDynamique

test_TabDynamique.o: test_TabDynamique.c TabDynamique.h
	$(CC) -c $(CFLAGS) test_TabDynamique.c

TabDynamique.o: TabDynamique.c TabDynamique.h
	$(CC) -c $(CFLAGS) TabDynamique.c

clear:
	rm -f test_TabDynamique.o TabDynamique.o testTabDynamique