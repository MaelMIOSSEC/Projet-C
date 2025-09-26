#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TabDynamique.h"

// Création initiale d'un tableau dynamique
tabDynamique* createTab(int m, int sizeMax) {
    // Allocation de mémoire pour la structure tabDynamique
    tabDynamique* t = (tabDynamique *)malloc(sizeof(tabDynamique));
    if (t == NULL) {  
        printf("Échec de l'allocation\n");
        exit(EXIT_FAILURE);  // Quitte le programme si l'allocation échoue
    }
    t->m = m;
    t->size = 0;  // Initialise la taille utilisée à 0
    t->sizeMax = sizeMax;

    // Allocation de mémoire pour sizeMax pointeurs dans le tableau
    t->tab = (void **)malloc(m * sizeof(void *));  // Alloue mémoire pour m pointeurs
    if (t->tab == NULL) {  
        printf("Échec de l'allocation\n");
        free(t);  // Libère la mémoire allouée pour la structure
        exit(EXIT_FAILURE);  // Quitte le programme si l'allocation échoue
    }
    
    return t;
}


// Destruction du tableau dynamique (libération de la mémoire)
void destroyTab(tabDynamique* tab) {
    if (tab->tab != NULL) {  // Vérifie si le tableau est non nul
        free(tab->tab);
        tab->tab = NULL;  // Met à jour le pointeur pour éviter l'accès à une zone libérée
        tab->size = 0;
        tab->sizeMax = 0;
    }
}

// Accéder à un élément à un indice donné
void *accessElement(tabDynamique* tab, int index) {
    if (index < 0 || index >= tab->size) {
        printf("Indice hors limites : %d\n", index);
        return NULL;
    }
    printf("Élément à l'indice %d : %p (valeur = %d)\n", index, tab->tab[index], *(int *)tab->tab[index]);
    return tab->tab[index];
}

void addElementEnd(tabDynamique* tab, void *value) {
    // Vérifie si le tableau a atteint sa capacité maximale
    if (tab->size == tab->sizeMax) {
        // Augmente la capacité du tableau en la mutlipliant par m
        int newSizeMax = (tab->sizeMax == 0) ? tab->m : tab->sizeMax * tab->m;
        void **newTab = (void**) realloc(tab->tab, newSizeMax * sizeof(void *));
        if (newTab == NULL) {
            printf("Échec de la réallocation de mémoire\n");
            exit(EXIT_FAILURE);
        }
        tab->tab = newTab;
        tab->sizeMax = newSizeMax;
    }

    // Ajoute l'élément à la fin du tableau
    tab->tab[tab->size] = value;
    tab->size++;
}

void addElement(tabDynamique* tab, int index, void *value) {
  // Vérifie si l'indice est dans les limites du tableau
    if (index < 0 || index > tab->size) {
        printf("Indice hors limites\n");
        return;
    }

    if (tab->size == tab->sizeMax) {
        // Augmente la capacité du tableau, par exemple en la multipliant par m
        int newSizeMax = (tab->sizeMax == 0) ? tab->m : tab->sizeMax * tab->m;
        void **newTab = (void**) realloc(tab->tab, newSizeMax * sizeof(void *));
        if (newTab == NULL) {
            printf("Échec de la réallocation de mémoire\n");
            exit(EXIT_FAILURE);
        }
        
        tab->tab = newTab;
        tab->sizeMax = newSizeMax;
    }

    // Décale les éléments vers la droite pour libérer l'indice
    for (int i = tab->size; i > index; i--) {
        tab->tab[i] = tab->tab[i - 1];
    }

    tab->tab[index] = value;
    tab->size++;
}

void* searchElement(tabDynamique* tab, void* value, int (*compare)(void*, void*)) {
    for (int i = 0; i < tab->size; i++) {
        if (compare(tab->tab[i], value) == 0) {
            return tab->tab[i]; // Retourne l'élément trouvé
        }
    }
    return NULL; // Retourne NULL si l'élément n'a pas été trouvé
}
