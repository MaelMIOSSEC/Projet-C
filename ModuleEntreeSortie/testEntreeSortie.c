#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "EntreeSortie.h"

int main(void) {
    const char* cheminSauvegarde = "base_donnees.txt";

    // Initialisation de l'arbre avec une racine vide
    Noeud* racine = CreateNode(""); // Racine sans mot

    // Initialisation de la table de hachage pour les séquences
    struct strhash_table *ht = strhash_create(100);

    sequence_initialize(ht);

    // Test de la fonction saisirTexte
    printf("=== Test de la fonction saisirTexte ===\n");
    saisirTexte(racine, ht);

    printf("--- Sauvegarde de l'arbre ---\n");
    sauvegarderBaseDeDonnees(cheminSauvegarde, racine);

    printf("--- Chargement de l'arbre ---\n");
    Noeud* arbreCharge = chargerBaseDeDonnees(cheminSauvegarde);
    if (arbreCharge) {
        printf("Arbre chargé avec succès.\n");
    } else {
        printf("Erreur lors du chargement de l'arbre.\n");
    }
    
    if (!ht) {
        printf("Erreur : Impossible de créer la table de hachage.\n");
        return EXIT_FAILURE;
    }

    // Afficher l'arbre après la saisie
    printf("\n=== Arbre après saisie ===\n");
    for (int i = 0; i < racine->fils.size; i++) {
        Noeud* fils = (Noeud*)racine->fils.tab[i];
        printf("Mot : %s, Occurrences : %d\n", fils->mot, fils->occurences);
    }

    // Vérification des prédictions (si implémentées)
    printf("\n=== Test des prédictions ===\n");
    const char* motPrevu = FindMaxOccurrenceWord(racine);
    if (motPrevu != NULL) {
        printf("Mot prédit : %s\n", motPrevu);
    } else {
        printf("Aucune prédiction disponible.\n");
    }

    // Nettoyage des ressources
    printf("\n=== Nettoyage des ressources ===\n");
    // libererArbre(racine); // Si nécessaire pour libérer l'arbre
    strhash_free(ht);
    if(ht == NULL) {
        printf("C'est bon !");
    } else {
        printf("C'est pas bon !");
    }

    return 0;
}
