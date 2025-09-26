#ifndef _ARBRE_H_
#define _ARBRE_H_

#include "../ModuleTabDynamique/TabDynamique.h"
#include "../ModuleSequence/sequence.h"

// Structure pour un noeud de l'arbre de prédiction
typedef struct Noeud {
    const char* mot;                 // Mot associé au nœud
    tabDynamique fils;         // Tableau dynamique contenant les fils
    int occurences;            // Nombre d'occurrences du mot
} Noeud;

extern Noeud* CreateNode(const char* mot);

extern Noeud* SearchNgramme(Noeud* racine, int taille);

extern void AddOrUpdateWord(Noeud* noeud, const char* mot);

extern const char* FindMaxOccurrenceWord(Noeud* noeud);

#endif // _ARBRE_H_