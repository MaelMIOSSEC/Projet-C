#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"

// Définition de la taille des N-grammes (ici, N=3)
enum { Lg_N_gramme = 3 };

// Tableau de pointeurs qui contiendra les mots "vides" (chaînes vides)
// Ce tableau représente le N-gramme courant en stockant jusqu'à Lg_N_gramme + 1 mots
static char * tabmotVide[Lg_N_gramme + 1];

// Variables globales pour suivre la position de l'itérateur sur les mots du N-gramme
static int premierMot;    // Indice du premier mot dans l'itération
static int prochainMot;   // Indice du prochain mot dans l'itération

// Fonction d'initialisation de la séquence de N-grammes avec des mots vides
void sequence_initialize(struct strhash_table *ht) {
    // Déclare un mot vide (chaîne vide) à insérer dans la table de hachage
    char * motVide = "";
    
    // Ajoute le mot vide à la table de hachage et récupère un pointeur vers ce mot
    char *p = strhash_wordAdd(ht, motVide); // Le pointeur p pointe vers le mot vide dans la table de hachage.
    
    // Remplir le tableau de mots vides avec le même pointeur *p
    for (int i = 0; i <= Lg_N_gramme; i++) {
        tabmotVide[i] = p; // Chaque case du tableau tabmotVide pointe vers le mot vide.
    }

    // Initialisation de l'indice du prochain mot à 0 pour démarrer l'itération
    prochainMot = 0;
}

// Fonction pour initialiser l'itérateur au début du N-gramme courant
void sequence_itStart(void) {
    // Initialise premierMot pour démarrer la lecture au mot suivant de prochainMot
    premierMot = prochainMot + 1;
    premierMot = premierMot % (Lg_N_gramme + 1); // Premier mot en mode circulaire
}

// Fonction qui retourne le mot à la position actuelle de l'itérateur et avance l'itérateur
const char * sequence_itNext(void) {
    // Récupère le mot actuel pointé par premierMot dans le tableau
    const char * mot = tabmotVide[premierMot]; 

    // Avance premierMot pour le prochain appel de sequence_itNext() en mode circulaire
    premierMot = (premierMot + 1) % (Lg_N_gramme + 1);

    return mot;
}

// Fonction qui teste si l'itérateur a encore des mots à parcourir dans le N-gramme
int sequence_itHasNext(void) {
    // L'itérateur a terminé si premierMot est revenu à l'indice de prochainMot
    return (prochainMot != premierMot);
}

// Fonction pour ajouter un nouveau mot dans la séquence
void sequence_addWord(const char * wordi, struct strhash_table * ht) {
    // Ajoute le mot à la table de hachage et récupère le pointeur du mot
    tabmotVide[prochainMot] = strhash_wordAdd(ht, wordi);
}

// Fonction qui retourne le mot à l'indice actuel de prochainMot
const char * sequence_nextWord(void) {
    return tabmotVide[prochainMot]; // Retourne le mot à l'indice prochainMot
}

// Avance le N-gramme pour intégrer le nouveau mot ajouté
void sequence_progress(void) {
    // L'indice prochainMot est mis à jour pour intégrer le mot suivant dans le tableau circulaire
    prochainMot = (prochainMot + 1) % (Lg_N_gramme + 1);
}

// Fonction d'affichage du N-gramme courant
// Les mots sont séparés par des slashs ('/')
void sequence_print(void) {
    sequence_itStart(); // Initialise l'itérateur au début du N-gramme
    // Parcourt et affiche chaque mot jusqu'à atteindre prochainMot
    while (sequence_itHasNext()) {
        const char * s = sequence_itNext();
        printf("%s/", s); // Affiche le mot avec un slash
    }
    printf("\n"); // Nouvelle ligne après l'affichage
}

// Retourne la séquence des mots sous forme d'une chaîne de caractères
char * sequence_printInTab(void) {
    static char tab[1000];

    tab[0] = '\0'; // Initialise la chaîne vide

    sequence_itStart(); // Initialise l'itérateur
    // Parcourt chaque mot dans le N-gramme et les ajoute à la chaîne tab avec des slashes
    while (sequence_itHasNext()) {
        strcat(tab, sequence_itNext());
        strcat(tab, " / ");
    }
    return tab;
}
