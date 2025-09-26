#ifndef _ENTREESORTIE_H_
#define _ENTREESORTIE_H_

#include "../ModuleTabDynamique/TabDynamique.h"
#include "../ModuleSequence/sequence.h"
#include "../ModuleArbre/Arbre.h"

// Fonction permettant la saisie de texte avec gestion des prédictions
void saisirTexte(Noeud* racine, struct strhash_table* ht);

// Fonction pour sauvegarder la base de données dans un fichier
void sauvegarderBaseDeDonnees(const char* chemin, Noeud* racine);

// Fonction pour charger la base de données à partir d'un fichier
Noeud* chargerBaseDeDonnees(const char* chemin);

#endif // _ENTREESORTIE_H_
