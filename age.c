#include <stdio.h>
#include <stdlib.h>
#include "csv.h"
#include "structure.h"
#include "age.h"

// fabrique un nouveau chainon pour un age
// calloc met tout a 0 donc les compteurs partent bien de 0
ChainonAge* creer_chainon(int age) {
    ChainonAge* nouveau = calloc(1, sizeof(ChainonAge));
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur : pas assez de memoire\n");
        exit(EXIT_FAILURE);
    }
    nouveau->age = age;
    nouveau->suivant = NULL;
    return nouveau;
}

// on range une victime dans la liste : on cherche le chainon de son age
// (ou on le cree s'il existe pas encore) puis on fait +1 dans la bonne case
// la liste reste triee du plus jeune au plus vieux
// on renvoie la tete parce qu'elle peut changer si on ajoute au debut
ChainonAge* ajouter_victime_age(ChainonAge* tete, int age, int g, int t) {
    // si la liste est vide ou que l'age est le plus petit, on le met en premier
    if (tete == NULL || age < tete->age) {
        ChainonAge* nouveau = creer_chainon(age);
        nouveau->suivant = tete;
        nouveau->nb[g][t]++;
        return nouveau;
    }

    // sinon on avance jusqu'a trouver la bonne place
    ChainonAge* courant = tete;
    while (courant->suivant != NULL && courant->suivant->age <= age) {
        courant = courant->suivant;
    }

    if (courant->age == age) {
        // l'age existe deja, on compte juste la victime
        courant->nb[g][t]++;
    } else {
        // l'age existe pas, on cree le chainon et on le glisse apres courant
        ChainonAge* nouveau = creer_chainon(age);
        nouveau->suivant = courant->suivant;
        courant->suivant = nouveau;
        nouveau->nb[g][t]++;
    }
    return tete;
}

// on lit le fichier en entier et on remplit la liste avec toutes les victimes
ChainonAge* remplir_ages(const char* chemin) {
    LecteurCSV lecteur;
    Ligne ligne;
    ChainonAge* tete = NULL;   // la liste est vide au depart

    csv_ouvrir(&lecteur, chemin);
    while (csv_lire_ligne(&lecteur, &ligne)) {
        // si l'annee de naissance vaut 0 on la connait pas, donc on saute la victime
        if (ligne.annee_naissance == 0) {
            continue;
        }
        int age = ligne.annee - ligne.annee_naissance;
        // on a choisi d'ignorer les ages qui n'ont pas de sens (negatif ou plus de 110 ans)
        if (age < 0 || age > 110) {
            continue;
        }

        // on transforme le genre en numero de ligne du tableau
        // d'apres le sujet : 1 homme, 2 femme, le reste c'est non releve
        int g;
        if (ligne.genre == 1) {
            g = 1;
        } else if (ligne.genre == 2) {
            g = 2;
        } else {
            g = 0;   // genre inconnu
        }

        // le type va de 1 a 3 mais les cases commencent a 0, donc on enleve 1
        // ca donne 0 conducteur, 1 passager, 2 pieton
        int t = ligne.type_usager - 1;

        tete = ajouter_victime_age(tete, age, g, t);
    }
    csv_fermer(&lecteur);
    return tete;
}

// pour un age, on additionne les cases qui correspondent au choix de l'utilisateur
// -1 veut dire "tous" (pour le genre ou pour le type)
int compter(ChainonAge* chainon, int genre, int type) {
    int total = 0;
    for (int g = 0; g < 3; g++) {
        for (int t = 0; t < 3; t++) {
            if ((genre == -1 || genre == g) && (type == -1 || type == t)) {
                total = total + chainon->nb[g][t];
            }
        }
    }
    return total;
}

// affiche la pyramide : pour chaque age, le pourcentage du groupe choisi
void afficher_pyramide(ChainonAge* tete, int genre, int type) {
    // premier tour de la liste pour avoir le total du groupe
    int total = 0;
    ChainonAge* courant = tete;
    while (courant != NULL) {
        total = total + compter(courant, genre, type);
        courant = courant->suivant;
    }

    // si personne correspond on s'arrete la, sinon on diviserait par 0
    if (total == 0) {
        printf("Aucune victime pour ce choix.\n");
        return;
    }

    // deuxieme tour pour afficher le pourcentage de chaque age
    printf("------- Pyramide des ages -------\n");
    courant = tete;
    while (courant != NULL) {
        int n = compter(courant, genre, type);
        if (n > 0) {
            // 100.0 pour avoir un resultat a virgule
            double pourcentage = n * 100.0 / total;
            printf("Age %3d : %6.2f %%  (%d victimes)\n", courant->age, pourcentage, n);
        }
        courant = courant->suivant;
    }
    printf("Total : %d victimes\n", total);
    printf("---------------------------------\n");
}

// le menu : on demande le genre puis le type et on affiche
// ca tourne tant que l'utilisateur tape pas 0
void menu_ages(ChainonAge* tete) {
    int choix_genre = -1;
    while (choix_genre != 0) {
        printf("Genre : 1 hommes, 2 femmes, 3 tous (0 pour quitter) : \n");
        if (scanf("%d", &choix_genre) != 1) {
            printf("Il faut rentrer un nombre !\n");
            while (getchar() != '\n');   // on vide ce qu'il a tape
            choix_genre = -1;
        } else if (choix_genre == 0) {
            printf("Au revoir\n");
        } else if (choix_genre < 1 || choix_genre > 3) {
            printf("Veuillez rentrer 1, 2 ou 3 !\n");
        } else {
            // genre ok, maintenant on demande le type
            int choix_type = -1;
            while (choix_type < 1 || choix_type > 4) {
                printf("Type : 1 conducteurs, 2 passagers, 3 pietons, 4 tous : \n");
                if (scanf("%d", &choix_type) != 1) {
                    printf("Il faut rentrer un nombre !\n");
                    while (getchar() != '\n');
                    choix_type = -1;
                } else if (choix_type < 1 || choix_type > 4) {
                    printf("Veuillez rentrer 1, 2, 3 ou 4 !\n");
                }
            }

            // on traduit les choix du menu pour la fonction compter
            int genre;
            if (choix_genre == 3) {
                genre = -1;
            } else {
                genre = choix_genre;
            }
            int type;
            if (choix_type == 4) {
                type = -1;
            } else {
                type = choix_type - 1;
            }

            afficher_pyramide(tete, genre, type);
        }
    }
}

// on libere tous les chainons un par un
// on garde le suivant de cote avant le free, sinon on le perd
void liberer_ages(ChainonAge* tete) {
    ChainonAge* courant = tete;
    while (courant != NULL) {
        ChainonAge* suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
}

// c'est cette fonction que le main appelle pour le mode AGE_DATA
void age_data(const char* chemin) {
    printf("Lecture du fichier en cours, patientez...\n");
    ChainonAge* tete = remplir_ages(chemin);
    menu_ages(tete);
    liberer_ages(tete);
}
