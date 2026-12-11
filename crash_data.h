#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include "structure.h"
#include "csv.h"

void ajouter_victime(Vehicule *v, Ligne ligne);
Vehicule *obtenir_ou_creer_vehicule(NoeudAccident *a, int id_vehicule, int trajet);

int min2(int a, int b);
int max2(int a, int b);

NoeudAccident *creer_accident(long long cle);
NoeudAccident *rotation_gauche(NoeudAccident *a);
NoeudAccident *rotation_droite(NoeudAccident *a);
NoeudAccident *double_rotation_gauche(NoeudAccident *a);
NoeudAccident *double_rotation_droite(NoeudAccident *a);
NoeudAccident *equilibrer_avl(NoeudAccident *a);
long long creer_cle_accident(int annee, int id_accident);
NoeudAccident *inserer_accident(NoeudAccident *noeud, Ligne ligne, int *variation_hauteur);
NoeudAccident *charger_crash_data(const char *chemin_fichier);
NoeudAccident *rechercher_accident(NoeudAccident *racine, long long cle);
void afficher_accident(NoeudAccident *accident);
void liberer_avl(NoeudAccident *racine);
void executer_crash_data(const char *chemin_fichier);

#endif
