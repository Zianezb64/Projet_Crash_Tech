#ifndef STRUCTURES_H
#define STRUCTURES_H

typedef struct StatAnnee{
    int nb_incident;
    int nb_indemne;
    int nb_tue;
    int nb_blesseL; // blesse leger
    int nb_blesseG; // blesse grave
} StatAnnee;

typedef struct ChainonAge{
    int age; 
    int nb[3][3];   // ici on gere ça comme un double tableau pour pouvoir méler les informations entre elle dans age data et year data 
    struct ChainonAge* suivant;
} ChainonAge;

typedef struct Victime{
    int type_usager; 
    int  genre;                                
    int age;
    int gravite;                               
    struct Victime* suivant;
} Victime;  

typedef struct Vehicule{
    int id_vehicule;    
    int trajet;
    Victime* tete_victime;                       // les victimes qui etaient dans ce vehicule
    struct Vehicule* suivant;
} Vehicule;

typedef struct NoeudAccident{
    long long cle_accident;    
    int equilibre;
    Vehicule* tete_vehicule;
    struct NoeudAccident* fg;
    struct NoeudAccident* fd;
} NoeudAccident;

#endif
