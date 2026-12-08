#include <stdio.h>
#include <stdlib.h>
#include "csv.h"
#include "structure.h"
#include "year.h"

// lit le fichier et compte les victimes par annee et par gravite
void remplir_annees(StatAnnee tab[], const char* chemin) {
    LecteurCSV lecteur;
    Ligne ligne;

    // etape 1 : on met tous les compteurs a 0
    for (int i = 0; i < 20; i++) {
        tab[i].nb_incident = 0;
        tab[i].nb_indemne = 0;
        tab[i].nb_tue = 0;
        tab[i].nb_blesseL = 0;
        tab[i].nb_blesseG = 0;
    }

    // 1ere lecture : on cherche le plus grand numero d'accident
    int max_id = 0;
    csv_ouvrir(&lecteur, chemin);
    while (csv_lire_ligne(&lecteur, &ligne)) {
        if (ligne.id_accident > max_id) {
            max_id = ligne.id_accident;
        }
    }
    csv_fermer(&lecteur);

    // deja_vu[annee][id] vaut 1 si l'accident a deja ete compte, 0 sinon
    char* deja_vu[20];
    for (int i = 0; i < 20; i++) {
        deja_vu[i] = calloc(max_id + 1, sizeof(char));   // calloc met tout a 0
        if (deja_vu[i] == NULL) {
            fprintf(stderr, "Erreur : pas assez de memoire\n");
            exit(EXIT_FAILURE);
        }
    }

    // 2eme lecture : on compte
    csv_ouvrir(&lecteur, chemin);

    while (csv_lire_ligne(&lecteur, &ligne)) {
        // etape 2 : on trouve la case de l'annee
        int i = ligne.annee - 2005;

        // annee hors de 2005-2024 ou id negatif : on ignore la ligne
        if (i < 0 || i > 19 || ligne.id_accident < 0) {
            continue;
        }

        // nouvel accident : on le compte une seule fois
        if (deja_vu[i][ligne.id_accident] == 0) {
            tab[i].nb_incident++;
            deja_vu[i][ligne.id_accident] = 1;
        }

        // etape 3 : +1 dans le bon compteur selon la gravite
        if (ligne.gravite == 1) {
            tab[i].nb_indemne++;
        }
        else if (ligne.gravite == 2) {
            tab[i].nb_tue++;
        }
        else if (ligne.gravite == 3) {
            tab[i].nb_blesseG++;
        }
        else if (ligne.gravite == 4) {
            tab[i].nb_blesseL++;
        }
    }

    csv_fermer(&lecteur);

    // on libere la memoire de deja_vu
    for (int i = 0; i < 20; i++) {
        free(deja_vu[i]);
    }
}

// affiche les statistiques d'une annee
void afficher_annee(StatAnnee tab[], int annee) {
    int i = annee - 2005;

    printf("--------- Annee %d ---------\n", annee);
    printf("Accidents : %d\n", tab[i].nb_incident);
    printf("Indemnes : %d\n", tab[i].nb_indemne);
    printf("Tues : %d\n", tab[i].nb_tue);
    printf("Blesses graves : %d\n", tab[i].nb_blesseG);
    printf("Blesses legers : %d\n", tab[i].nb_blesseL);
    printf("-----------------------------\n");
}

// demande une annee a l'utilisateur jusqu'a ce qu'il tape 0
void menu_annees(StatAnnee tab[]) {
    int annee = -1;

    while (annee != 0) {
        printf("Veuillez saisir une annee (0 pour quitter) : \n");

        // si ce n'est pas un nombre, on vide la saisie et on redemande
        if (scanf("%d", &annee) != 1) {
            printf("Il faut rentrer un nombre !\n");
            while (getchar() != '\n');
            annee = -1;
        }
        else if (annee == 0) {
            printf("Au revoir\n");
        }
        else if (annee < 2005 || annee > 2024) {
            printf("Veuillez rentrer une annee entre 2005 et 2024 !\n");
        }
        else {
            afficher_annee(tab, annee);
        }
    }
}

// fonction de depart du mode YEAR_DATA, appelee par le main
void year_data(const char* chemin) {
    StatAnnee tab[20];

    remplir_annees(tab, chemin);   // 1. on compte
    menu_annees(tab);              // 2. on demande l'annee, 3. on affiche
}
