#include <stdio.h>
#include <stdlib.h>
#include "TabDynamique.h"

int main(void) {
    // Crée le tableau dynamique

    tabDynamique* tab = createTab(5, 10);

    // Variables locales
    int a = 10, b = 20, c = 100, d = 110, e = 120, f = 130;
    //char a = 'A', b = 'B', c = 'C', d = 'D', e = 'E', f = 'F';
    //double a = 10.5, b = 20.5, c = 100.5, d = 110.5, e = 120.5, f = 130.5;
    
    // Ajoute des éléments dans le tableau
    addElementEnd(tab, &a);
    addElementEnd(tab, &b);

    // Affiche les éléments du tableau
    printf("\nAffichage des éléments du tableau :\n");
    for (int i = 0; i < tab->size; i++) {
        printf("Élément %d (valeur = %d): %p\n", i, *(int *)tab->tab[i], tab->tab[i]);
    }
    if (*(int *)tab->tab[0] == 10 && *(int *)tab->tab[1] == 20 && tab->size == 2 && tab->sizeMax == 10) {
        printf("C'est bon ! => [10 ; 20]. Size = 2, SizeMax = 5.\n");
    } else {
        printf("C'est pas bon !\n");
    }

    // Ajout de plusieurs éléments
    addElement(tab, 1, &c);
    addElement(tab, 2, &d);
    addElement(tab, 3, &e);
    addElement(tab, 4, &f);

    printf("\nAffichage des éléments du tableau en ayant rajouté plusieurs éléments :\n");
    int expectedValues[] = {10, 100, 110, 120, 130, 20};
    int correct = 1;
    for (int i = 0; i < tab->size; i++) {
        printf("Élément %d (valeur = %d): %p\n", i, *(int *)tab->tab[i], tab->tab[i]);
        if (*(int *)tab->tab[i] != expectedValues[i]) {
            correct = 0;
        }
    }
    if (correct && tab->size == 6 && tab->sizeMax == 10) {
        printf("C'est bon ! => [10 ; 100 ; 110 ; 120 ; 130 ; 20]. Size = 6, SizeMax = 25.\n");
    } else {
        printf("C'est pas bon !\n");
    }

    // Fonction de comparaison pour comparer des entiers
    int compareInt(void *a, void *b) {
        return *(int *)a - *(int *)b;  // Retourne 0 si égal, >0 si a > b, <0 si a < b
    }

    // Recherche d'un élément
    printf("\nRecherche d'un élément :\n");
    int valueToFind = 10;
    void * index = searchElement(tab, &valueToFind, compareInt);
    if (index != NULL) {
        printf("Élément trouvé à l'indice %d : %p\n", *(int *)index, index);
    } else {
        printf("Élément non trouvé\n");
    }

    // Recherche d'un élément qui n'existe pas
    printf("\nRecherche d'un élément qui n'existe pas :\n");
    int valueToFind2 = 11;
    void * index2 = searchElement(tab, &valueToFind2, compareInt);
    if (index2 != NULL) {
        printf("Élément trouvé à l'indice %d : %p\n", *(int *)index, index);
    } else {
        printf("Élément non trouvé\n");
    }

    // Test d'un indice hors limite
    printf("\nCas d'un indice hors limite :\n");
    accessElement(tab, -1);
    accessElement(tab, 100);

    // Libération de la mémoire
    destroyTab(tab);
    if (tab->tab == NULL && tab->size == 0 && tab->sizeMax == 0) {
        printf("\nLe tableau a correctement été libéré\n");
    } else {
        printf("\nErreur : Le tableau n'a pas été libéré correctement...\n");
    }

    return 0;
}
