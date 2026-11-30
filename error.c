#include <stdio.h>
#include <stdlib.h>
#include "error.h"

void erreur(const char *message){
    fprintf(stderr, "Erreur : %s\n", message);
    exit(1);
}
