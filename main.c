#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "year.h"
#include "age.h"
#include "crash_data.h"

int main(int nb_mots, char* mots[]) {
    if (nb_mots != 3) {
        fprintf(stderr, "Utilisation : %s MODE fichier.csv\n", mots[0]);
        fprintf(stderr, "Modes possibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        return EXIT_FAILURE;
    }

    if (strcmp(mots[1], "YEAR_DATA") == 0) {
        year_data(mots[2]);
    } else if (strcmp(mots[1], "AGE_DATA") == 0) {
        age_data(mots[2]);
    } else if (strcmp(mots[1], "CRASH_DATA") == 0) {
        executer_crash_data(mots[2]);
    } else {
        fprintf(stderr, "Erreur : mode '%s' inconnu (YEAR_DATA, AGE_DATA ou CRASH_DATA)\n", mots[1]);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
