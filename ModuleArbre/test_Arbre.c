#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Arbre.h"

int main() {
    // Initialisation de l'arbre avec une racine vide
    Noeud* racine = CreateNode(""); // Racine sans mot

    struct strhash_table *ht = strhash_create(100);
    sequence_initialize(ht);
    sequence_addWord("Bonjour", ht);
    sequence_progress();
    sequence_addWord("tout", ht);
    sequence_progress();
    sequence_addWord("le", ht);
    sequence_progress();
    sequence_addWord("monde", ht);
    sequence_progress();

    sequence_itStart(); // Initialisation de l'itérateur

    // Ajouter chaque mot du N-gramme dans l'arbre
    while (sequence_itHasNext()) {
        const char* mot = sequence_itNext();
        AddOrUpdateWord(racine, mot);       // Ajouter le mot dans l'arbre
    }

    printf("\nAffiche les mots :\n");
    // Vérifier les fils de la racine
    for (int i = 0; i < racine->fils.size; i++) {
        Noeud* fils = (Noeud*)racine->fils.tab[i];
        printf("Mot : %s, Occurrences : %d\n", fils->mot, fils->occurences);
    }
    printf("{");
    for (int i = 0; i < racine->fils.size; i++) {
        Noeud* fils = (Noeud*)racine->fils.tab[i];
        printf(" %s ", fils->mot);
    }
    printf("}\n");
    if (strcmp("tout / le / monde /", sequence_printInTab())) {
        printf("C'est bon !\n");
    } else {
        printf("C'est pas bon !\n");
    }

    // Ajouter un mot après le N-gramme
    printf("\nAjoute un mot :\n");
    const char* motAjoute = sequence_itNext(); // Obtenir chaque mot
    AddOrUpdateWord(racine, motAjoute);       // Ajouter le mot dans l'arbre

    // Vérifier les fils de la racine
    for (int i = 0; i < racine->fils.size; i++) {
        Noeud* fils = (Noeud*)racine->fils.tab[i];
        printf("Mot : %s, Occurrences : %d\n", fils->mot, fils->occurences);
    }
    printf("{");
    for (int i = 0; i < racine->fils.size; i++) {
        Noeud* fils = (Noeud*)racine->fils.tab[i];
        printf(" %s ", fils->mot);
    }
    printf("}\n");
    if (strcmp("tout / le / monde / Bonjour", sequence_printInTab())) {
        printf("C'est bon !\n");
    } else {
        printf("C'est pas bon !\n");
    }

    // Ajouter un même mot deux fois
    printf("\nAjoute un même mot deux fois :\n");
    const char* motAjoute2fois = "Bonjour"; // Obtenir chaque mot
    AddOrUpdateWord(racine, motAjoute2fois); // Ajouter le mot dans l'arbre

    // Vérifier les fils de la racine
    for (int i = 0; i < racine->fils.size; i++) {
        Noeud* fils = (Noeud*)racine->fils.tab[i];
        printf("Mot : %s, Occurrences : %d\n", fils->mot, fils->occurences);
    }
    printf("{");
    for (int i = 0; i < racine->fils.size; i++) {
        Noeud* fils = (Noeud*)racine->fils.tab[i];
        printf(" %s ", fils->mot);
    }
    printf("}\n");
    if (strcmp("tout / le / monde / Bonjour", sequence_printInTab())) {
        printf("C'est bon !\n");
    } else {
        printf("C'est pas bon !\n");
    }

    // Vérifier si tous les mots apparaissent autant
    int occurrencesIdentiques = 1; // Variable pour vérifier si toutes les occurrences sont identiques
    int occRef = -1; // Variable de référence pour la première occurrence
    for (int i = 0; i < racine->fils.size; i++) {
        Noeud* fils = (Noeud*)racine->fils.tab[i];

        // Vérifier les occurrences de chaque nœud fils
        if (occRef == -1) {
            // Initialiser avec la première occurrence
            occRef = fils->occurences;
        } else if (fils->occurences != occRef) {
            // Si une occurrence diffère, mettre la variable à 0 (faux)
            occurrencesIdentiques = 0;
            break;
        }
    }

    // Afficher si tous les mots apparaissent autant
    const char* motMax = FindMaxOccurrenceWord(racine);
    if (occurrencesIdentiques) {
        printf("\nTous les mots apparaissent autant les uns que les autres.\n");
    } else {
        // Vérifier les fils de la racine et rechercher le mot avec le maximum d'occurrences
        if (motMax != NULL) {
            printf("\nLe mot avec le maximum d'occurrences est : %s\n", motMax);
        } else {
            printf("\nAucun mot trouvé.\n");
        }
    }
    if (motMax != NULL && strcmp("Bonjour", motMax) == 0) {
        printf("C'est bon !\n");
    } else {
        printf("C'est pas bon !\n");
    }

    printf("\nRecherche d'un Mot existant : \n");
    Noeud* resultat = SearchNgramme(racine, 4); // Taille de 4 pour "Bonjour tout le monde"
    if (resultat != NULL && strcmp(resultat->mot, "Bonjour") == 0) {
        printf("Recherche réussie : mot = %s\n", resultat->mot);
    } else {
        printf("Erreur : Mot non trouvé ou incorrect.\n");
    }

    printf("\nRecherche d'un Mot Inexistant : \n");
    Noeud* resultat2 = SearchNgramme(racine, 4);
    if (resultat2 != NULL && strcmp(resultat2->mot, "Salut") == 0) {
        printf("Recherche réussie : dernier mot du N-gramme = %s\n", resultat2->mot);
    } else {
        printf("Erreur : Mot non trouvé ou incorrect.\n");
    }    

    return 0;
}
