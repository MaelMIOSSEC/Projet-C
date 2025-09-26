#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Arbre.h"
#include "../ModuleTabDynamique/TabDynamique.h"
#include "../ModuleSequence/sequence.h"

// Fonction pour créer un nouveau noeud
Noeud* CreateNode(const char* mot) {
    // Allocation dynamique pour le nœud
    Noeud* noeud = (Noeud*)malloc(sizeof(Noeud));
    if (noeud == NULL) {
        printf("Erreur d'allocation mémoire pour le noeud.\n");
        exit(EXIT_FAILURE);
    }

    // Duplication de la chaîne de caractères pour le champ `mot`
    noeud->mot = strdup(mot);
    if (noeud->mot == NULL) {
        printf("Erreur d'allocation mémoire pour le mot.\n");
        free(noeud);
        exit(EXIT_FAILURE);
    }

    // Initialisation des autres champs
    noeud->fils = *createTab(5, 10); // Initialisation du tableau dynamique
    noeud->occurences = 0;

    return noeud;
}


// Fonction pour rechercher ou compléter un N-gramme dans l'arbre
Noeud* SearchNgramme(Noeud* racine, int taille) {
    if (racine == NULL) {
        // Vérification de la validité de la racine
        printf("Erreur : racine invalide.\n");
        return NULL;
    }

    // Initialise l'itérateur pour parcourir les mots du N-gramme
    sequence_itStart();
    Noeud* courant = racine; // Départ à partir de la racine

    for (int i = 0; i < taille; i++) {
        // Obtenir le mot suivant dans la séquence
        const char* mot = sequence_itNext();

        // Vérifier si le mot est valide
        if (mot == NULL) {
            printf("Erreur : fin de séquence ou mot invalide.\n");
            return NULL;
        }

        // Recherche du mot dans les fils du noeud courant
        Noeud* fils_trouve = (Noeud*)searchElement(&courant->fils, (void*)mot, (int (*)(void*, void*))strcmp);
        
        if (fils_trouve == NULL) {
            // Si le mot n'existe pas, créer un nouveau noeud
            Noeud* nouveau = CreateNode(mot);
            // Ajouter le nouveau noeud au tableau des fils
            addElement(&courant->fils, courant->fils.size, nouveau);
            courant = nouveau; // Mettre à jour le noeud courant
        } else {
            // Passer au noeud correspondant
            courant = fils_trouve;
        }
    }

    // Retourne le dernier noeud correspondant au N-gramme
    return courant;
}


// Fonction pour rechercher ou ajouter un mot dans les fils d'un nœud
void AddOrUpdateWord(Noeud* noeud, const char* mot) {
    if (noeud == NULL || mot == NULL) {
        // Vérification de la validité du noeud
        printf("Erreur : nœud invalide.\n");
        return;
    }

    // Recherche du mot parmi les fils
    for (int i = 0; i < noeud->fils.size; i++) {
        Noeud* fils = (Noeud*)noeud->fils.tab[i];
        if (strcmp(fils->mot, mot) == 0) {
            // Si le mot est trouvé, incrémenter les occurrences
            fils->occurences++;
            return;
        }
    }

    // Si le mot n'existe pas, créer un nouveau noeud
    Noeud* nouveau = CreateNode(mot);
    // Initialiser les occurrences à 1 pour ce mot
    nouveau->occurences = 1;
    // Ajouter le nouveau noeud au tableau des fils
    addElement(&noeud->fils, noeud->fils.size, nouveau);
}

// Fonction pour trouver le mot avec le nombre maximum d'occurrences
const char* FindMaxOccurrenceWord(Noeud* noeud) {
    if (noeud == NULL) {
        // Vérification de la validité du noeud
        printf("Erreur : nœud invalide.\n");
        return NULL;
    }

    const char* maxMot = NULL; // Mot avec le max d'occurrences
    int maxOccurences = -1;   // Initialisation du maximum

    // Parcourir les fils du noeud
    for (int i = 0; i < noeud->fils.size; i++) {
        Noeud* fils = (Noeud*)noeud->fils.tab[i];
        // Vérifier si le mot a plus d'occurrences que le maximum actuel
        if (fils->occurences > maxOccurences) {
            maxOccurences = fils->occurences;
            maxMot = fils->mot;
        }
    }

    // Retourne le mot avec le nombre maximum d'occurrences
    return maxMot;
}