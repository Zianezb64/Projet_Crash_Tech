#ifndef CSV_H
#define CSV_H
#include <stdio.h>

//on met tous les elements d'une ligne dans une structure 
typedef struct Ligne{
    int annee;
    int id_accident;
    int id_vehicule;
    int place; 
    int type_usager;
    int gravite; // 
    int genre; 
    int annee_naissance;
    int trajet; 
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
