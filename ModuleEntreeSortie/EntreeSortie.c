#include <stdio.h> // Bibliothèque standard pour les opérations d'entrée/sortie
#include <stdlib.h> // Bibliothèque standard pour l'allocation mémoire et la gestion des erreurs
#include <string.h> // Bibliothèque pour manipuler les chaînes de caractères
#include <ctype.h> // Bibliothèque pour les fonctions liées aux caractères (ex : isspace, ispunct)
#include "EntreeSortie.h" // Fichier d'en-tête personnalisé pour les fonctions d'entrée/sortie spécifiques
#include "../ModuleTabDynamique/TabDynamique.h" // Module pour la gestion des tableaux dynamiques
#include "../ModuleSequence/sequence.h" // Module pour gérer les séquences de mots
#include "../ModuleArbre/Arbre.h" // Module pour gérer la structure de l'arbre

#define MAX_WORD_LENGTH 100 // Définition de la longueur maximale d'un mot

// Fonction permettant la saisie d'un texte avec gestion de prédictions
void saisirTexte(Noeud* racine, struct strhash_table * ht) {
    char c; // Variable pour stocker chaque caractère saisi
    char buffer[MAX_WORD_LENGTH] = {0}; // Buffer pour stocker le mot en cours de saisie
    int index = 0; // Index pour suivre la position dans le buffer

    printf("Entrez votre texte (Ctrl+D pour terminer) :\n");

    while ((c = getchar()) != EOF) { // Boucle pour lire chaque caractère jusqu'à la fin du fichier
        if (isspace(c) || ispunct(c)) { // Si le caractère est un séparateur ou une ponctuation
            if (index > 0) { // Si un mot est en cours de saisie
                buffer[index] = '\0'; // Terminer la chaîne
                sequence_addWord(buffer, ht); // Ajouter le mot à la séquence
                AddOrUpdateWord(racine, buffer); // Ajouter ou mettre à jour le mot dans l'arbre
                index = 0; // Réinitialiser le buffer
            }

            if (c == '\t') { // Gestion de la tabulation pour les prédictions
                sequence_itStart(); // Réinitialise l'itérateur de séquence
                Noeud* predictionNode = SearchNgramme(racine, 3); // Recherche un n-gramme dans l'arbre
                const char* prediction = predictionNode ? FindMaxOccurrenceWord(predictionNode) : NULL; // Trouver le mot avec le maximum d'occurrences

                if (prediction) {
                    printf("Prédiction : %s\n", prediction); // Afficher la prédiction si disponible
                } else {
                    printf("Aucune prédiction disponible.\n");
                }

                printf("Acceptez-vous la prédiction ? (Entrée pour valider, tapez un autre mot sinon) : ");

                char userInput[MAX_WORD_LENGTH] = {0}; // Buffer pour lire l'entrée utilisateur
                if (fgets(userInput, MAX_WORD_LENGTH, stdin) == NULL) { // Lecture de l'entrée utilisateur
                    fprintf(stderr, "Erreur lors de la lecture de l'entrée utilisateur.\n");
                    continue; // Passer au prochain caractère
                }

                if (userInput[0] == '\n' && prediction) { // Si l'utilisateur appuie sur Entrée
                    strcpy(buffer, prediction); // Utiliser la prédiction
                } else {
                    sscanf(userInput, "%s", buffer); // Sinon, utiliser l'entrée utilisateur
                }

                sequence_addWord(buffer, ht); // Ajouter le mot après prédiction
                AddOrUpdateWord(racine, buffer); // Mettre à jour dans l'arbre
            }
        } else { // Si le caractère fait partie d'un mot
            if (index < MAX_WORD_LENGTH - 1) {
                buffer[index++] = c; // Ajouter le caractère au buffer
            } else {
                fprintf(stderr, "Erreur : Mot trop long. Ignoré.\n"); // Message d'erreur si le mot est trop long
                index = 0; // Réinitialiser le buffer
            }
        }
    }

    if (index > 0) { // Ajouter le dernier mot si la saisie se termine sans espace
        buffer[index] = '\0';
        sequence_addWord(buffer, ht); // Ajouter le dernier mot à la séquence
        AddOrUpdateWord(racine, buffer); // Mettre à jour dans l'arbre
    }

    printf("Saisie terminée.\n");
}

// Fonction récursive pour sauvegarder l'arbre dans un fichier
void sauvegarderArbre(FILE* file, Noeud* noeud, int profondeur) {
    if (noeud == NULL) return; // Vérifie si le nœud est nul

    for (int i = 0; i < profondeur; i++) {
        fprintf(file, "\t"); // Ajoute des tabulations selon la profondeur
    }

    fprintf(file, "[ p=%d --> %s ]\n", noeud->occurences, noeud->mot ? noeud->mot : "#empty#"); // Écrit le nœud dans le fichier

    for (int i = 0; i < noeud->fils.size; i++) { // Parcourt les fils du nœud
        sauvegarderArbre(file, (Noeud*)noeud->fils.tab[i], profondeur + 1); // Appel récursif pour chaque fils
    }
}

// Fonction pour sauvegarder la base de données dans un fichier
void sauvegarderBaseDeDonnees(const char* chemin, Noeud* racine) {
    FILE* file = fopen(chemin, "w"); // Ouvre le fichier en écriture
    if (!file) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", chemin); // Message d'erreur si l'ouverture échoue
        return;
    }

    sauvegarderArbre(file, racine, 0); // Sauvegarde l'arbre dans le fichier
    fclose(file); // Ferme le fichier
    printf("Base de données sauvegardée dans %s\n", chemin); // Message de confirmation
}

// Fonction pour charger l'arbre à partir d'un fichier
Noeud* chargerArbre(FILE* file) {
    Noeud* racine = CreateNode(""); // Crée une racine vide
    char line[MAX_WORD_LENGTH];

    while (fgets(line, sizeof(line), file)) { // Lit le fichier ligne par ligne
        int profondeur = 0;
        while (line[profondeur] == '\t') profondeur++; // Compte les tabulations pour déterminer la profondeur

        char mot[MAX_WORD_LENGTH] = {0};
        int occurences = 0;
        sscanf(line + profondeur, "[ p=%d --> %s ]", &occurences, mot); // Extrait les occurrences et le mot

        if (strcmp(mot, "#empty#") == 0) mot[0] = '\0'; // Si le mot est vide, le remplacer par une chaîne vide

        Noeud* nouveauNoeud = CreateNode(mot[0] != '\0' ? mot : NULL); // Crée un nouveau nœud
        nouveauNoeud->occurences = occurences; // Définit les occurrences
        // Ajouter logique pour attacher le nœud en fonction de la profondeur
    }
    return racine; // Retourne la racine de l'arbre
}

// Fonction pour charger la base de données à partir d'un fichier
Noeud* chargerBaseDeDonnees(const char* chemin) {
    FILE* file = fopen(chemin, "r"); // Ouvre le fichier en lecture
    if (!file) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", chemin); // Message d'erreur si l'ouverture échoue
        return NULL;
    }

    Noeud* racine = chargerArbre(file); // Charge l'arbre depuis le fichier
    fclose(file); // Ferme le fichier
    return racine; // Retourne la racine de l'arbre chargé
}
