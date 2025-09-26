CC=gcc
CFLAGS=-W -Wall -Werror

testEntreeSortie: EntreeSortie.o testEntreeSortie.o Arbre.o TabDynamique.o sequence.o
	$(CC) testEntreeSortie.o EntreeSortie.o Arbre.o TabDynamique.o sequence.o ../ModuleSequence/list_x86_64.o ../ModuleSequence/hash_x86_64.o -o testEntreeSortie -lm

EntreeSortie.o: EntreeSortie.c EntreeSortie.h ../ModuleArbre/Arbre.h ../ModuleTabDynamique/TabDynamique.h ../ModuleSequence/sequence.h
	$(CC) -c $(CFLAGS) EntreeSortie.c

testEntreeSortie.o: testEntreeSortie.c EntreeSortie.h
	$(CC) -c $(CFLAGS) testEntreeSortie.c

Arbre.o: ../ModuleArbre/Arbre.c ../ModuleArbre/Arbre.h
	$(CC) -c $(CFLAGS) ../ModuleArbre/Arbre.c

TabDynamique.o: ../ModuleTabDynamique/TabDynamique.c ../ModuleTabDynamique/TabDynamique.h
	$(CC) $(CFLAGS) -c ../ModuleTabDynamique/TabDynamique.c

sequence.o: ../ModuleSequence/sequence.c ../ModuleSequence/sequence.h
	$(CC) $(CFLAGS) -c ../ModuleSequence/sequence.c

clear:
	rm -f testEntreeSortie.o EntreeSortie.o Arbre.o TabDynamique.o sequence.o testEntreeSortie
