#ifndef STRUCTURES_H
#define STRUCTURES_H

typedef struct StatAnnee{
    int nb_incident;
    int nb_indemne;
    int nb_tue;
    int nb_blesseL; // blessé leger
    int nb_blesseG; // blessé grave
} StatAnnee;

typedef struct MaillonAge{
    int age; 
    int nb[3][3];   // [genre][type] genre : 0 autre, 1 homme, 2 femme; et type  : 0 conducteur, 1 passager, 2 pieton.
    struct MaillonAge* suivant;
} MaillonAge;

typedef struct Victime{
    int type_usager; 
    int  genre;                                
    int age;
    int gravite;                               
    struct Victime* suivant;
} Victime;  

typedef struct Vehicule{
    char id[8];    // ex : "A01"
    int trajet;
    Victime* tete_victime;                       // // les victimes qui etaient dans ce vehicule
    struct Vehicule* suivant;
} Vehicule;

typedef struct NoeudAccident{
    long long cle_accident    // l'annee collee a l'id, ex : 200500000001 
    int hauteur;
    Vehicule* tete_vehicule;
    struct NoeudAccident* fg;
    struct NoeudAccident* fd;
} NoeudAccident;

#endif
