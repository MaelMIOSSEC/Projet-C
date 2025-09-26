#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sequence.h"
#include "hash.h"

int main(void) {
    // Initialisation de la table de hachage
    struct strhash_table * ht = strhash_create(100);

    // Initialisation de la séquence avec des mots vides
    printf("=> Initialisation de la table de hashage :\n");
    sequence_initialize(ht);
    if (strcmp(" /  /  /", sequence_printInTab())) {
        printf("C'est bon !");
    } else {
        printf("C'est pas bon !");
    }
    printf("\n");
    printf("\n");

    printf("=> Ajout d'un ou plusieurs mots dans la table :\n");
    sequence_addWord("Bonjour", ht);
    sequence_progress();

    sequence_addWord("tout", ht);
    sequence_progress();

    sequence_addWord("le", ht);
    sequence_progress();

    sequence_addWord("monde", ht);
    sequence_progress();

    if (strcmp("tout / le / monde /", sequence_printInTab())) {
        printf("C'est bon !");
    } else {
        printf("C'est pas bon !");
    }
    printf("\n");
    printf("\n");

    printf("=> Parcours de la table de hachage :\n");
    sequence_progress();

    sequence_progress();

    sequence_progress();

    sequence_progress();
    if (strcmp("tout / le / monde /", sequence_printInTab())) {
        printf("C'est bon !");
    } else {
        printf("C'est pas bon !");
    }
    printf("\n");
    printf("\n");

    printf("=> Réinitialisation de la table de hashage :\n");
    sequence_initialize(ht);
    if (strcmp(" /  /  /", sequence_printInTab())) {
        printf("C'est bon !");
    } else {
        printf("C'est pas bon !");
    }
    printf("\n");
    printf("\n");

    printf("=> Ajout d'un même mot plusieurs fois :\n");
    sequence_addWord("Bonjour", ht);
    sequence_progress();
    sequence_addWord("Bonjour", ht);
    sequence_progress();
    sequence_addWord("Bonjour", ht);
    sequence_progress();
    if (strcmp("Bonjour / Bonjour / Bonjour /", sequence_printInTab())) {
        printf("C'est bon !");
    } else {
        printf("C'est pas bon !");
    }
    printf("\n");
    printf("\n");

    return 0;
}
