#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "csv.h"

#define TAILLE_BUFFER 256   // largement assez, une ligne fait a peu pres 40 caracteres
#define NB_COLONNES 9

// affiche le numero de la ligne qui pose probleme et on arrete tout
void erreur_ligne(int numero, const char* message){
    fprintf(stderr, "Erreur ligne %d du fichier : %s\n", numero, message);
    exit(1);
}
// enleve le saut de ligne a la fin du texte \n, \r\n si le fichier a ete fait sous Windows
void retirer_fin_de_ligne(char* texte){
    int taille = strlen(texte);
    if (taille > 0 && texte[taille - 1] == '\n') {
        texte[taille - 1] = '\0';
        taille--;
    }
    if (taille > 0 && texte[taille - 1] == '\r') {
        texte[taille - 1] = '\0';
    }
}
// verifie que la case contient bien un entier, renvoie 1 si oui et 0 sinon
int est_un_nombre(char* texte){
    int i = 0;
    int nb_chiffres = 0;
    if (texte[0] == '-') {
        i = 1;
    }
    while (texte[i] != '\0') {
        if (texte[i] < '0' || texte[i] > '9') {
            return 0;
        }
        nb_chiffres++;
        i++;
    }
    // au dela de 9 chiffres ca ne rentre plus dans un int
    if (nb_chiffres == 0 || nb_chiffres > 9) {
        return 0;
    }
    return 1;
}
// pour les cases qui doivent toujours etre remplies
int lire_obligatoire(char* texte, int numero, const char* message){
    if (!est_un_nombre(texte)) {
        erreur_ligne(numero, message);
    }
    return atoi(texte);
}
// pour les cases qui peuvent etre vides, dans ce cas on met -1
int lire_facultatif(char* texte, int numero, const char* message){
    if (texte[0] == '\0') {
        return VALEUR_ABSENTE;
    }
    return lire_obligatoire(texte, numero, message);
}
// on coupe la ligne a chaque ';' et on garde le debut de chaque case dans cases[]
int decouper(char* texte, char* cases[], int max){
    int i;
    int nb = 1;
    cases[0] = texte;
    for (i = 0; texte[i] != '\0'; i++) {
        if (texte[i] == ';') {
            texte[i] = '\0';
            if (nb < max) {
                cases[nb] = &texte[i + 1];   // la case d'apres commence juste derriere le ';'
            }
            nb++;
        }
    }
    return nb;
}
// ouvre le fichier en lecture, arrete le programme si c'est impossible
void csv_ouvrir(LecteurCSV* lecteur, const char* chemin){
    lecteur->fichier = fopen(chemin, "r");
    if (lecteur->fichier == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier %s (%s)\n", chemin, strerror(errno));
        exit(1);
    }
    lecteur->numero_ligne = 0;
}
// lit la victime suivante et verifie chaque case, renvoie 1 si une victime a ete lue, 0 a la fin du fichier
int csv_lire_ligne(LecteurCSV* lecteur, Ligne* ligne){
    char buffer[TAILLE_BUFFER];
    char* cases[NB_COLONNES];
    int numero;
    int nb_cases;
    while (fgets(buffer, TAILLE_BUFFER, lecteur->fichier) != NULL) {
        lecteur->numero_ligne++;
        numero = lecteur->numero_ligne;
        retirer_fin_de_ligne(buffer);
        // la premiere ligne c'est les titres des colonnes ("year;..."), on la saute
        if (numero == 1) {
            continue;
        }
        nb_cases = decouper(buffer, cases, NB_COLONNES);
        if (nb_cases != NB_COLONNES) {
            erreur_ligne(numero, "il n'y a pas 9 colonnes");
        }
        ligne->annee = lire_obligatoire(cases[0], numero, "annee invalide");
        ligne->id_accident = lire_obligatoire(cases[1], numero, "numero d'accident invalide");
        if (cases[2][0] == '\0' || strlen(cases[2]) >= TAILLE_ID_VEHICULE) {
            erreur_ligne(numero, "identifiant du vehicule vide ou trop long");
        }
        strcpy(ligne->id_vehicule, cases[2]);   // on a verifie la taille juste avant donc pas de risque
        ligne->place = lire_facultatif(cases[3], numero, "place invalide");
        ligne->type_usager = lire_obligatoire(cases[4], numero, "type d'usager invalide");
        ligne->gravite = lire_obligatoire(cases[5], numero, "gravite invalide");
        ligne->genre = lire_facultatif(cases[6], numero, "genre invalide");
        ligne->annee_naissance = lire_facultatif(cases[7], numero, "annee de naissance invalide");
        ligne->trajet = lire_facultatif(cases[8], numero, "trajet invalide");
        // on s'en sert comme indices de tableau plus tard, donc il faut qu'elles soient dans les bornes
        if (ligne->type_usager < 1 || ligne->type_usager > 3) {
            erreur_ligne(numero, "le type d'usager doit valoir 1, 2 ou 3");
        }
        if (ligne->gravite < 1 || ligne->gravite > 4) {
            erreur_ligne(numero, "la gravite doit valoir 1, 2, 3 ou 4");
        }
        return 1;
    }
    // plus rien a lire, on est a la fin du fichier
    return 0;
}
// ferme le fichier s'il est ouvert et remet le pointeur a NULL
void csv_fermer(LecteurCSV* lecteur){
    if (lecteur->fichier != NULL) {
        fclose(lecteur->fichier);
        lecteur->fichier = NULL;
    }
}
