
#ifndef ASSEMBLEUR_H
#define ASSEMBLEUR_H


#define LONGUEUR_MAX_LIGNE 1024 // On définit la taille max d'une ligne

typedef struct {
    char *etiquette; // Etiquette si presente
    char *instruction;  // Intruction (push, pop...)
    char *parametre;  // Parametre associé
    int numero; // Numero de la ligne
} ligneAssembleur;

extern ligneAssembleur **TabLignes; // Tableau dont la ieme valeur contient les infos de la ieme ligne
extern int tailleTab;


// Prototypes :

int lecture(const char* nomFichier);
int initTabLignes(void);
void freeTabLignes(ligneAssembleur **T);
int ajoutLigne(char Ligne[], int numLigne, int *numLigneHexa);
int ligneVide(char Ligne[]);
int decompositionLigne(char Ligne[], ligneAssembleur *l,  int numLigne, int numLigneHexa); 
int estUnNombre(char T[]);
int associationParametre(char instr[], char para[], int numLigne);

#endif // ASSEMBLEUR_H