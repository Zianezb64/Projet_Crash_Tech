#include <stdio.h>
#include <stdlib.h>
#include "structure.h"
#include "csv.h"
#include "crash_data.h"

int main(void) {
    // Test 1 : lecture CSV + creation d'un accident 
    LecteurCSV lecteur;
    Ligne ligne;
    int nb_lignes = 0;

    csv_ouvrir(&lecteur, "cy_crash_tech_small_shuffled.csv");

    NoeudAccident *accident = creer_accident(200500000001);

    while (csv_lire_ligne(&lecteur, &ligne)) {
        nb_lignes++;
        if (ligne.annee == 2005 && ligne.id_accident == 1) {
            Vehicule *vehicule = obtenir_ou_creer_vehicule(accident, ligne.id_vehicule, ligne.trajet);
            ajouter_victime(vehicule, ligne);
        }
    }
    csv_fermer(&lecteur);

    printf("Nombre de lignes lues : %d\n", nb_lignes);
    printf("Accident %lld :\n", accident->cle_accident);

    Vehicule *vehicule = accident->tete_vehicule;
    while (vehicule != NULL) {
        printf("  Vehicule %d (trajet = %d)\n", vehicule->id_vehicule, vehicule->trajet);
        Victime *victime = vehicule->tete_victime;
        while (victime != NULL) {
            printf(" - usager=%d, genre=%d, age=%d, gravite=%d\n",
                   victime->type_usager, victime->genre, victime->age, victime->gravite);
            victime = victime->suivant;
        }
        vehicule = vehicule->suivant;
    }

    // Liberation de l'accident de test
    vehicule = accident->tete_vehicule;
    while (vehicule != NULL) {
        Victime *victime = vehicule->tete_victime;
        while (victime != NULL) {
            Victime *victime_suivante = victime->suivant;
            free(victime);
            victime = victime_suivante;
        }
        Vehicule *vehicule_suivant = vehicule->suivant;
        free(vehicule);
        vehicule = vehicule_suivant;
    }
    free(accident);

    // Test 2 : rotation gauche simple 
    NoeudAccident *a = creer_accident(10);
    NoeudAccident *b = creer_accident(20);
    NoeudAccident *c = creer_accident(30);

    a->fd = b;
    b->fd = c;
    a->equilibre = 2;
    b->equilibre = 1;

    NoeudAccident *racine = rotation_gauche(a);
    printf("\n Apres rotation gauche : racine=%lld eq=%d, fg=%lld eq=%d, fd=%lld eq=%d \n",
           racine->cle_accident, racine->equilibre,
           racine->fg->cle_accident, racine->fg->equilibre,
           racine->fd->cle_accident, racine->fd->equilibre);
 
    free(a);
    free(b);
    free(c);

    return 0;
}
