#include <stdio.h>
#include <stdlib.h>

typedef struct StatAnnee{

    int nb_incident;
    int nb_indemne;
    int nb_tue;
    int nb_blesseL; // blessé grave 
    int nb_blesseG; // blessé leger

} StatAnnee;

typedef struct MaillonAge{

    int age; 
    int total;
    int conducteur;
    int passager;
    int pieton;
    int homme;
    int femme;

    struct MaillonAge* suivant;

} Age;

typedef struct Victime{

    int type_usager; 
    int  genre;                                
    int age;
    int gravite;                                

    struct Victime* suivant;

} Victime;  

typedef struct Vehicule{

    int id[12];
    int trajet;
    Victime* tete_victime;                       // liste chainé avec toutes les personnes lié a l'accident.
    
    struct Vehicule* suivant;

} Vehicule;

typedef struct NoeudAccident{

    long long clé_accident;
    Vehicule* tete_vehicule;
    struct NeoudAccident* fg;
    struct NoeudAccident* fd;

} NoeudAccident;










