#ifndef CSV_H
#define CSV_H

#include <stdio.h>

#define TAILLE_ID_VEHICULE 8 // "A01" + le '\0', on garde un peu de marge
#define VALEUR_ABSENTE -1 // ce qu'on met quand une case est vide

// une ligne du fichier correspond a une victime
typedef struct Ligne{
    int annee;
    int id_accident;
    char id_vehicule[TAILLE_ID_VEHICULE];
    int place; // 1 conducteur, 2 passager avant, 10 pieton, autre
    int type_usager; // 1 conducteur, 2 passager, 3 pieton
    int gravite; // 1 indemne, 2 tue, 3 blesse grave, 4 blesse leger
    int genre; // 1 homme, 2 femme, autre = pas renseigne
    int annee_naissance;
    int trajet; // -1/0 pas renseigne, 1 a 5, 6 et plus autres
} Ligne;

// le fichier ouvert + le numero de la ligne ou on en est (pour les messages d'erreur)
typedef struct LecteurCSV{
    FILE* fichier;
    int numero_ligne;
} LecteurCSV;

// ouvre le fichier, si ca marche pas on arrete le programme
void csv_ouvrir(LecteurCSV* lecteur, const char* chemin);
// lit la victime suivante et la range dans ligne, renvoie 1 si ok et 0 a la fin du fichier
int csv_lire_ligne(LecteurCSV* lecteur, Ligne* ligne);
// ferme le fichier
void csv_fermer(LecteurCSV* lecteur);

#endif
