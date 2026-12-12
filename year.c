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

// BONUS : renvoie le chiffre d'une annee pour la statistique choisie
// 1 accidents, 2 tues, 3 blesses graves, 4 blesses legers
int valeur_stat(StatAnnee s, int stat) {
    if (stat == 1) {
        return s.nb_incident;
    } else if (stat == 2) {
        return s.nb_tue;
    } else if (stat == 3) {
        return s.nb_blesseG;
    } else {
        return s.nb_blesseL;
    }
}

// BONUS : cherche la pire annee (le plus grand chiffre) et la meilleure (le plus petit)
void afficher_pire_meilleure(StatAnnee tab[], int stat) {
    // on part de la premiere case (2005) et on compare avec les 19 autres
    int pire = 0;
    int meilleure = 0;
    for (int i = 1; i < 20; i++) {
        if (valeur_stat(tab[i], stat) > valeur_stat(tab[pire], stat)) {
            pire = i;
        }
        if (valeur_stat(tab[i], stat) < valeur_stat(tab[meilleure], stat)) {
            meilleure = i;
        }
    }

    printf("------ Pire et meilleure annee ------\n");
    if (stat == 1) {
        printf("Statistique : accidents\n");
    } else if (stat == 2) {
        printf("Statistique : tues\n");
    } else if (stat == 3) {
        printf("Statistique : blesses graves\n");
    } else {
        printf("Statistique : blesses legers\n");
    }
    // l'indice + 2005 redonne l'annee
    printf("Pire annee      : %d (%d)\n", pire + 2005, valeur_stat(tab[pire], stat));
    printf("Meilleure annee : %d (%d)\n", meilleure + 2005, valeur_stat(tab[meilleure], stat));
    printf("-------------------------------------\n");
}

// le menu : 1 pour voir une annee, 2 pour la pire et la meilleure annee, 0 pour quitter
void menu_annees(StatAnnee tab[]) {
    int choix = -1;

    while (choix != 0) {
        printf("\n1 : Voir les statistiques d'une annee\n");
        printf("2 : Pire et meilleure annee selon une statistique\n");
        printf("0 : quitter\n");
        printf("Choix : ");

        // si ce n'est pas un nombre, on vide la saisie et on redemande
        if (scanf("%d", &choix) != 1) {
            printf("Il faut un nombre !\n");
            while (getchar() != '\n');
            choix = -1;
        }
        else if (choix == 0) {
            printf("Au revoir\n");
        }
        else if (choix == 1) {
            // on redemande l'annee tant qu'elle n'est pas entre 2005 et 2024
            int annee = -1;
            while (annee < 2005 || annee > 2024) {
                printf("Veuillez saisir une annee entre 2005 et 2024 : \n");
                if (scanf("%d", &annee) != 1) {
                    printf("Il faut un nombre !\n");
                    while (getchar() != '\n');
                    annee = -1;
                }
                else if (annee < 2005 || annee > 2024) {
                    printf("Veuillez rentrer une annee entre 2005 et 2024 !\n");
                }
            }
            afficher_annee(tab, annee);
        }
        else if (choix == 2) {
            // on redemande la statistique tant qu'elle n'est pas entre 1 et 4
            int stat = -1;
            while (stat < 1 || stat > 4) {
                printf("\n1 : accidents\n");
                printf("2 : tues\n");
                printf("3 : blesses graves\n");
                printf("4 : blesses legers\n");
                printf("Choix : ");
                if (scanf("%d", &stat) != 1) {
                    printf("Il faut un nombre !\n");
                    while (getchar() != '\n');
                    stat = -1;
                }
                else if (stat < 1 || stat > 4) {
                    printf("Tapez 1, 2, 3 ou 4 !\n");
                }
            }
            afficher_pire_meilleure(tab, stat);
        }
        else {
            printf("Tapez 1, 2 ou 0 !\n");
        }
    }
}

// fonction de depart du mode YEAR_DATA, appelee par le main
void year_data(const char* chemin) {
    StatAnnee tab[20];

    remplir_annees(tab, chemin);   // 1. on compte
    menu_annees(tab);              // 2. menu, 3. on affiche
}
