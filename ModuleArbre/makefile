CC=gcc
CFLAGS=-W -Wall -Werror

testArbre: Arbre.o test_Arbre.o TabDynamique.o sequence.o
	$(CC) test_Arbre.o Arbre.o TabDynamique.o sequence.o ../ModuleSequence/list_x86_64.o ../ModuleSequence/hash_x86_64.o -o testArbre -lm

Arbre.o: Arbre.c Arbre.h ../ModuleTabDynamique/TabDynamique.h ../ModuleSequence/sequence.h
	$(CC) -c $(CFLAGS) Arbre.c

test_Arbre.o: test_Arbre.c Arbre.h
	$(CC) -c $(CFLAGS) test_Arbre.c

TabDynamique.o: ../ModuleTabDynamique/TabDynamique.c ../ModuleTabDynamique/TabDynamique.h
	$(CC) $(CFLAGS) -c ../ModuleTabDynamique/TabDynamique.c

sequence.o: ../ModuleSequence/sequence.c ../ModuleSequence/sequence.h
	$(CC) $(CFLAGS) -c ../ModuleSequence/sequence.c

clear:
	rm -f test_Arbre.o Arbre.o TabDynamique.o sequence.o testArbre
