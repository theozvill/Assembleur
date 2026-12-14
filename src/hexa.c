#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "hexa.h"

Dictionnaire dict[] = {
    {"pop", "00"},
    {"ipop", "01"},
    {"push", "02"},
    {"ipush", "03"},
    {"push#","04"},
    {"jmp", "05"},
    {"jnz", "06"},
    {"call", "07"},
    {"ret","08"},
    {"read", "09"},
    {"write", "0a"},
    {"op", "0b"},
    {"rnd","0c"},
    {"dup", "0d"},
    {"halt","63"}

};



void convert_assembleur(void){
    creer_fichiertxt();
    ligne_valeur* dict_etiq_ligne = NULL;
    int taille_actuelle = 0;  // Nombre actuel d'éléments
    int capacite = 10;        // Taille initiale
    dict_etiq_ligne = malloc(capacite * sizeof(ligne_valeur));

    if (dict_etiq_ligne == NULL){
        freeTabLignes(TabLignes);
        perror("Erreur d'allocation mémoire");
        exit(EXIT_FAILURE);
    }
    for (int i = 0 ; i < tailleTab ; i++) {
        char *etique = TabLignes[i]->etiquette;
        int n_ligne =TabLignes[i]->numero;
        if (etique != NULL) {
            ajouter_ligne_valeur(&dict_etiq_ligne,&taille_actuelle,&capacite,etique,n_ligne);

        }
    }

    for (int i = 0 ; i < tailleTab ; i++) {
        char *instruction = TabLignes[i]->instruction;
        char *parametre = TabLignes[i]->parametre;
        int numero_ligne =TabLignes[i]->numero;

        if (instruction==NULL){ // N'arrive jamais, mais c'est dans le cadre d'une amélioration où une etiquette seule serait autorisée
            continue;
        }
        if (parametre != NULL) {
            if (estUnNombre(parametre)) {
                parametre = convertirEnHexadecimal(parametre, dict_etiq_ligne);
            }else {     // instruction = call, jnz et jump
                char resultat[20];
                int temp =cherchervaleur_etiq(dict_etiq_ligne,taille_actuelle,parametre,numero_ligne);
                short difference =temp-numero_ligne-1;
                snprintf(resultat, sizeof(resultat), "%d", difference);
                parametre = convertirEnHexadecimal(resultat, dict_etiq_ligne);
            }
        }else {
            parametre = convertirEnHexadecimal("0", dict_etiq_ligne);    // Une absence de parametre se traduit par 0000
        }

        modifier_fichiertxt(cherchervaleur_dict(dict,15,instruction),parametre, dict_etiq_ligne);    // On écrit la ligne
        free(parametre);
    }

    freeTabLignes(TabLignes);
    free(dict_etiq_ligne);
}

char* cherchervaleur_dict(Dictionnaire dict[], int taille, const char* instruction){    // Trouve la valeur correspondant au paramettre
    for (int i = 0; i < taille; i++) {
        if (strcmp(dict[i].instruction, instruction) == 0) {
            return dict[i].valeur;
        }
    }
    return NULL;    // N'arrive jamais
}

int cherchervaleur_etiq(ligne_valeur dict[], int taille, const char* etiquette, int numero_ligne){  // Trouve l'emplacement de l'étiquette visée
    for (int i = 0; i < taille; i++) {
        if (strcmp(dict[i].etiquette, etiquette) == 0) {
            return dict[i].valeur;
        }
    }
    remove(NOM_FICHIER);
    freeTabLignes(TabLignes);
    free(dict);
    printf("Erreur : etiquette passee en parametre invalide ligne : %d\n",numero_ligne);
    exit(EXIT_FAILURE);
}



void modifier_fichiertxt(char* var1,char* var2, ligne_valeur *dict){    // Modifie hexa.txt
    FILE* fichier = fopen(NOM_FICHIER, "a");
    if (fichier == NULL) {
        freeTabLignes(TabLignes);
        free(var2);
        free(dict);
        perror("Erreur lors de la modification du fichier");
        exit(EXIT_FAILURE);
    }

    fprintf(fichier, "%s %s\n",var1,var2);

    fclose(fichier);


}
void creer_fichiertxt(){   // Creer le fichier hexa.txt qui sera modifier par la suite
    FILE* fichier = fopen(NOM_FICHIER, "w");
    if (fichier == NULL){
        freeTabLignes(TabLignes);
        perror("Erreur lors de la création du fichier");
        exit(EXIT_FAILURE);
    }

    fclose(fichier);
}


char* convertirEnHexadecimal(const char* nombre, ligne_valeur *dict){   // Renvoit le parametre donné en argument en hexadécimal
    int entier = atoi(nombre);
    char* resultatHexa = malloc(5 * sizeof(char));

    if (resultatHexa == NULL) {
        perror("Erreur d'allocation mémoire");
        freeTabLignes(TabLignes);
        free(dict);
        exit(EXIT_FAILURE);
    }
    entier &= 0xFFFF;
    snprintf(resultatHexa, 5, "%04x", entier);

    return resultatHexa;
}


void ajouter_ligne_valeur(ligne_valeur** tableau, int* taille_actuelle, int* capacite, const char* etiquette, int valeur){ // Ajout d'une étiquette dans le tableau dict_etiq_ligne
    if (*taille_actuelle == *capacite) {
        *capacite *= 2;  // Double la capacité
        ligne_valeur *temp = realloc(*tableau, *capacite * sizeof(ligne_valeur));
        if (temp == NULL){
            perror("Erreur de réallocation mémoire");
            freeTabLignes(TabLignes);
            free(*tableau);
            exit(EXIT_FAILURE);
        }
        *tableau = temp;
    }
    for (int i = 0; i < *taille_actuelle ; i++) {   // On verifie si l'étiquette est déja definie
        if (strcmp((*tableau)[i].etiquette, etiquette) == 0) {
            printf("Erreur : plusieurs etiquettes du même nom sont definies\n");
            freeTabLignes(TabLignes);
            free(*tableau);
            remove(NOM_FICHIER);
            exit(EXIT_FAILURE);
        }
    }
    
    strncpy((*tableau)[*taille_actuelle].etiquette, etiquette, sizeof((*tableau)[*taille_actuelle].etiquette));  // Utiliser strcpy (plus simple)
    (*tableau)[*taille_actuelle].valeur = valeur;  // Assigner la valeur
    (*taille_actuelle)++;
}

