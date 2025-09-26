#ifndef _SEQUENCE_H_
#define _SEQUENCE_H_

#include "hash.h"  // Assuming you have a hash structure

// Déclaration des fonctions

// Initialisation de la séquence de N-grammes
void sequence_initialize(struct strhash_table *ht);

// Démarre l'itérateur sur la première position
void sequence_itStart(void);

// Retourne le mot courant de l'itérateur
const char * sequence_itNext(void);

// Vérifie si l'itérateur a un mot suivant
int sequence_itHasNext(void);

// Ajoute un nouveau mot dans la séquence
void sequence_addWord(const char *wordi, struct strhash_table *ht);

// Retourne le dernier mot ajouté
const char * sequence_nextWord(void);

// Fait avancer l'itérateur d'un mot dans la séquence
void sequence_progress(void);

// Affiche la séquence actuelle sous forme de chaîne
void sequence_print(void);

// Retourne la séquence sous forme de tableau de caractères
char * sequence_printInTab(void);

#endif // _SEQUENCE_H_
