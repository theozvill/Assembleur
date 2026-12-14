#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "src/assembleur.h"
#include "src/hexa.h"
#include "src/simulateur.h"


int main(int argc, char *argv[]){
    if(argc != 2){
        printf("Erreur, trop ou pas assez d'arguments ont été donnés\n");
        return 1;
    }
    if(!lecture(argv[1]))
        return 1;
    convert_assembleur();
    initialisation(NOM_FICHIER);
    remove(NOM_FICHIER);
    return 0;
}


