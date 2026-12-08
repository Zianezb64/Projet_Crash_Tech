#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csv.h"
#define TAILLE 256

void csv_ouvrir(LecteurCSV *lecteur, const char *chemin) {
    lecteur->fichier = fopen(chemin, "r");
    if (lecteur->fichier == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier %s\n", chemin);
        exit(EXIT_FAILURE);
    }
    lecteur->numero_ligne = 0;
}

int csv_lire_ligne(LecteurCSV *lecteur, Ligne *ligne) {
    char tampon[TAILLE];

    while (fgets(tampon, TAILLE, lecteur->fichier) != NULL) {
        lecteur->numero_ligne++;
        retirer_fin_de_ligne(tampon);

        // on saute la ligne 1 avec les infos inutiles 
        if (lecteur->numero_ligne == 1) {
            continue;
        }

        // lecture des 9 collones du fichier 
        int lus = sscanf(tampon, "%d;%d;%d;%d;%d;%d;%d;%d;%d",
                         &ligne->annee,
                         &ligne->id_accident,
                         &ligne->id_vehicule,
                         &ligne->place,
                         &ligne->type_usager,
                         &ligne->gravite,
                         &ligne->genre,
                         &ligne->annee_naissance,
                         &ligne->trajet);

        if (lus != 9) {
            erreur_ligne(lecteur->numero_ligne, "format invalide ou nombre de colonnes incorrect");
        }
        
        // cas inconnus : une valeur 0 veut dire que l'info n'a pas ete relevee
        // (pas prevu par le sujet). Comme la prof l'a autorise, on ignore ces victimes.
        if (ligne->type_usager == 0 || ligne->gravite == 0) {
            continue;
        }
        if (ligne->type_usager == 0 || ligne->gravite == 0) {
            continue;
        }

        // securite sur les valeurs possibles donnees par le sujet
        if (ligne->type_usager < 1 || ligne->type_usager > 3) {
            erreur_ligne(lecteur->numero_ligne, "le type d'usager doit valoir 1, 2 ou 3");
        }
        if (ligne->gravite < 1 || ligne->gravite > 4) {
            erreur_ligne(lecteur->numero_ligne, "la gravite doit valoir 1, 2, 3 ou 4");
        }

        return 1;
    }

    return 0; 
}

void csv_fermer(LecteurCSV *lecteur) {
    if (lecteur->fichier != NULL) {
        fclose(lecteur->fichier);
        lecteur->fichier = NULL;
    }
}

// La fonction affiche la ligne problématique et arrête le programme
void erreur_ligne(int numero, const char *message) {
    fprintf(stderr, "Erreur ligne %d du fichier : %s\n", numero, message);
    exit(EXIT_FAILURE);
}

// La fonction retire le saut de ligne
void retirer_fin_de_ligne(char *texte) {
    int taille = strlen(texte);
    if (taille > 0 && texte[taille - 1] == '\n') {
        texte[taille - 1] = '\0';
    }
}
