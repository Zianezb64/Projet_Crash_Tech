#include <stdio.h>
#include <stdlib.h>
#include "structure.h"
#include "csv.h"
#include "crash_data.h"

void ajouter_victime(Vehicule *v, Ligne ligne) {
    Victime *nouvelle = malloc(sizeof(Victime));
    if (nouvelle == NULL) {
        fprintf(stderr, "Erreur : allocation memoire victime echouee \n");
        exit(EXIT_FAILURE);
    }

    nouvelle->type_usager = ligne.type_usager;
    nouvelle->genre = ligne.genre;
    nouvelle->gravite = ligne.gravite;

    if (ligne.annee_naissance > 0) {
        nouvelle->age = ligne.annee - ligne.annee_naissance;
    } else {
        nouvelle->age = -1; // Annee de naissance non renseignee
    }

    
    nouvelle->suivant = v->tete_victime; // on relie ce maillon au reste de la liste
    v->tete_victime = nouvelle; // on fait de ce maillon la tete de la liste 
}

Vehicule *obtenir_ou_creer_vehicule(NoeudAccident *a, int id_vehicule, int trajet) {
    
    // 1. On cherche si le vehicule existe deja dans la liste de cet accident
    Vehicule *courant = a->tete_vehicule;
    while (courant != NULL) {
        if (courant->id_vehicule == id_vehicule) {
            if (courant->trajet <= 0 && trajet > 0) {
                courant->trajet = trajet;
            }
            return courant; // veicule deja dans la liste 
        }
        courant = courant->suivant;
    }

    // 2.pas de vehicule trouvé ducoup on en creer un autre et on le met en tete de liste 
    Vehicule *nouveau = malloc(sizeof(Vehicule));
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur : allocation memoire vehicule echouee\n");
        exit(EXIT_FAILURE);
    }

    nouveau->id_vehicule = id_vehicule;
    nouveau->trajet = trajet;
    nouveau->tete_victime = NULL;
    nouveau->suivant = a->tete_vehicule;
    a->tete_vehicule = nouveau;

    return nouveau;
}
