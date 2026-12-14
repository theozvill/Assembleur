#ifndef HEXA_H
#define HEXA_H
#define NOM_FICHIER "hexa.txt"
#include "assembleur.h"

typedef struct {
    char instruction[20];
    char valeur[20];
} Dictionnaire;
typedef struct {
    char etiquette[256];    // On suppose une taille raisonnable pour les étiquettes.
    int valeur;
} ligne_valeur;
char* cherchervaleur_dict(Dictionnaire dict[], int taille, const char* instruction);
char* convertirEnHexadecimal(const char* nombre, ligne_valeur *dict);
int cherchervaleur_etiq(ligne_valeur dict[], int taille, const char* etiquette, int numero_ligne);

void convert_assembleur(void);
void modifier_fichiertxt(char* var1,char* var2, ligne_valeur *dict);
void creer_fichiertxt();
void ajouter_ligne_valeur(ligne_valeur** tableau, int* taille_actuelle, int* capacite, const char* instruction, int valeur);



#endif //HEXA_H
