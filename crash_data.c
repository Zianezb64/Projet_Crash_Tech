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

int min2(int a, int b) {
    if (a < b) {
        return a;
    } else {
        return b;
    }
}

int max2(int a, int b) {
    if (a > b) {
        return a;
    } else {
        return b;
    }
}


// creation maillon accident
NoeudAccident *creer_accident(long long cle) {
    NoeudAccident *nouveau = malloc(sizeof(NoeudAccident));
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur : allocation memoire accident echouee\n");
        exit(EXIT_FAILURE);
    }

    nouveau->cle_accident = cle;
    nouveau->tete_vehicule = NULL;
    nouveau->fg = NULL;
    nouveau->fd = NULL;
    nouveau->equilibre = 0;

    return nouveau;
}

NoeudAccident *rotation_gauche(NoeudAccident *a) {
    NoeudAccident *pivot = a->fd;
    int eq_a = a->equilibre;
    int eq_p = pivot->equilibre;

    a->fd = pivot->fg;
    pivot->fg = a;

    // Mise a jour equilibre
    a->equilibre = eq_a - max2(eq_p, 0) - 1;
    pivot->equilibre = min2(eq_a - 2, min2(eq_a + eq_p - 2, eq_p - 1));

    return pivot;
}

NoeudAccident *rotation_droite(NoeudAccident *a) {
    NoeudAccident *pivot = a->fg;
    int eq_a = a->equilibre;
    int eq_p = pivot->equilibre;

    a->fg = pivot->fd;
    pivot->fd = a;

    // Mise a jour equilibre
    a->equilibre = eq_a - min2(eq_p, 0) + 1;
    pivot->equilibre = max2(eq_a + 2, max2(eq_a + eq_p + 2, eq_p + 1));

    return pivot;
}

//  Double rotations 
NoeudAccident *double_rotation_gauche(NoeudAccident *a) {
    a->fd = rotation_droite(a->fd);
    return rotation_gauche(a);
}

NoeudAccident *double_rotation_droite(NoeudAccident *a) {
    a->fg = rotation_gauche(a->fg);
    return rotation_droite(a);
}
// equilibrage 
NoeudAccident *equilibrer_avl(NoeudAccident *a) {
    if (a->equilibre >= 2) {
        if (a->fd->equilibre >= 0) {
            return rotation_gauche(a);
        } else {
            return double_rotation_gauche(a);
        }
    } else if (a->equilibre <= -2) {
        if (a->fg->equilibre <= 0) {
            return rotation_droite(a);
        } else {
            return double_rotation_droite(a);
        }
    }
    return a;
}

// ici on va faire en sorte de creer la clé de l'accident a partir des donné année et id_accident
long long creer_cle_accident(int annee, int id_accident) {
    long long annee_grand = annee;
    long long decalage = 100000000;
    long long cle = annee_grand * decalage + id_accident;
    return cle;
}


// Insere une ligne du CSV dans l'AVL des accidents
NoeudAccident *inserer_accident(NoeudAccident *noeud, Ligne ligne, int *variation_hauteur) {
    long long cle = creer_cle_accident(ligne.annee, ligne.id_accident);

    if (noeud == NULL) {
        NoeudAccident *nouvel_accident = creer_accident(cle);
        Vehicule *vehicule = obtenir_ou_creer_vehicule(nouvel_accident, ligne.id_vehicule, ligne.trajet);
        ajouter_victime(vehicule, ligne);
        *variation_hauteur = 1;
        return nouvel_accident;
    }

    if (cle < noeud->cle_accident) {
        noeud->fg = inserer_accident(noeud->fg, ligne, variation_hauteur);
        *variation_hauteur = -(*variation_hauteur);
    } else if (cle > noeud->cle_accident) {
        noeud->fd = inserer_accident(noeud->fd, ligne, variation_hauteur);
    } else {
        // L'accident existe deja on ajoute juste le vehicule et la victime
        Vehicule *vehicule = obtenir_ou_creer_vehicule(noeud, ligne.id_vehicule, ligne.trajet);
        ajouter_victime(vehicule, ligne);
        *variation_hauteur = 0;
        return noeud;
    }

    if (*variation_hauteur != 0) {
        noeud->equilibre = noeud->equilibre + *variation_hauteur;
        noeud = equilibrer_avl(noeud);
        if (noeud->equilibre == 0) {
            *variation_hauteur = 0;
        } else {
            *variation_hauteur = 1;
        }
    }

    return noeud;
}

// Lit tout le fichier CSV et construit l'AVL des accident
NoeudAccident *charger_crash_data(const char *chemin_fichier) {
    LecteurCSV lecteur;
    Ligne ligne;
    NoeudAccident *racine = NULL;

    csv_ouvrir(&lecteur, chemin_fichier);

    while (csv_lire_ligne(&lecteur, &ligne) == 1) {
        int variation_hauteur = 0;
        racine = inserer_accident(racine, ligne, &variation_hauteur);
    }

    csv_fermer(&lecteur);
    return racine;
}

