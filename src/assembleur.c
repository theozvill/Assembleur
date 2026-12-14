#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "assembleur.h"


// Définition de TabLignes
ligneAssembleur **TabLignes = NULL; 
int tailleTab = 0;
int maxTabLignes = 0;

int lecture(const char* nomFichier){


    if(!initTabLignes())    // Initialise la tableau 
        return 0;
    FILE* f = fopen(nomFichier, "r");
    if(f==NULL){      // Verifie que le fichier s'est bien ouvert
        printf("Erreur lors de l'ouverture du fichier\n");
        return 0;
    }

    char Ligne[LONGUEUR_MAX_LIGNE];    // Buffer qui recuperera les lignes une par une 
    int numLigne = 1;                   // Numero de la ligne contenu dans le buffer
    int numLigneHexa = 1;               // Numero de la ligne dans le fichier hexa.txt

    while(fgets(Ligne, LONGUEUR_MAX_LIGNE, f) != NULL){

        if(!ajoutLigne(Ligne, numLigne, &numLigneHexa)){
            fclose(f);
            freeTabLignes(TabLignes);
            return 0;
        }

        numLigne++;
    }
    fclose(f);
    printf("Compilation terminee avec succes. Creation du fichier.\n");
    return 1;
}

int ajoutLigne(char Ligne[], int numLigne, int *numLigneHexa){
    if(ligneVide(Ligne)) // Si la ligne est vide, on la saute.
        return 1;

    ligneAssembleur *l = malloc(sizeof(ligneAssembleur)); // On alloue une nouvelle ligne
    if(!l){
        printf("Erreur : allocation de memoire impossible ligne %d\n", numLigne);
        return 0;
    }

    if(tailleTab >= maxTabLignes){     // Si la taille du tableau depasse la taille initiale, on double la taille
        maxTabLignes *= 2;
        ligneAssembleur **temp = realloc(TabLignes, maxTabLignes * sizeof(ligneAssembleur *));  
        if(!temp){
            printf("Erreur : echec de la reallocation de memoire\n");
            return 0;
        }
        TabLignes = temp;
        for(int i=tailleTab ; i<maxTabLignes ; i++)
            TabLignes[i] = NULL;    // Inutile dans notre cas, mais question de sécurité...
    }    
    TabLignes[tailleTab++] = l;
    *numLigneHexa += 1;

    if(!decompositionLigne(Ligne, l, numLigne, *numLigneHexa) || !associationParametre(l->instruction, l->parametre, l->numero))
        return 0;
    
    
    return 1;
}

int initTabLignes(){    // Initialise le tableau de lignes
    maxTabLignes = 100;
    TabLignes = malloc(maxTabLignes * sizeof(ligneAssembleur *));
    if(!TabLignes){
        printf("Erreur : echec d'allocation de memoire pour le tableau\n");
        return 0;
    }
    for(int i = 0 ; i<maxTabLignes ; i++)   // Pour etre rigoureux, mais ne sert a rien dans notre cas car on a la variable tailleTab pour nous prevenir jusqu'où aller
        TabLignes[i] = NULL;
    return 1;
}

void freeTabLignes(ligneAssembleur **T){
    for(int i = 0 ; i < tailleTab ; i++){   // free(NULL) ne fait rien (je crois)
        free(T[i]->etiquette);
        free(T[i]->instruction);
        free(T[i]->parametre);
        free(T[i]);
    }
    free(T);
}

int ligneVide(char Ligne[]){    // Verifie si la ligne est vide.
    int i=0;
    while((Ligne[i]== ' ') || (Ligne[i]=='\t'))
        i++;
    if((Ligne[i] == '\n') || (Ligne[i] == '\0') || (Ligne[i] == '\r')) 
        return 1;
    return 0;
}

int estUnNombre(char T[]){  // Verifie si une chaine de caractere est un nombre
    if(T == NULL)
        return 0;
    if(T[0] == '-' || T[0] == '+')  // On regarde si le premier caractere est un '-' ou un '+'
        T++;
    for(int i = 0 ; i < strlen(T) ; i++){
        if(T[i] < '0' || T[i] > '9')    // Retourne 0 si un des caractere n'est pas un chiffre
            return 0;
    }
    return 1;
}



int associationParametre(char instr[], char para[], int numLigne){ // Verifie si un parametre va bien avec l'instruction de la meme ligne
    if(instr == NULL)   // Cas d'une ligne avec seulement une etiquette
        return 1;
    const char *T[6] = {"pop", "push", "push#", "read", "write", "rnd"};    //  Instructions qui demandent un nombre comme parametre
    for(int i = 0 ; i < 6 ; i++){
        if(!strcmp(instr, T[i])){
            if(!estUnNombre(para)){
                printf("Erreur : le parametre associe à l'instruction doit etre un nombre, ligne : %d\n", numLigne);
                return 0;
            }
            return 1;
        }
    }
    const char *T2[5] = {"ipop", "ipush", "ret", "dup", "halt"};    // Instruction qui ne demandent pas de parametre
    for(int i = 0 ; i < 5 ; i++){
        if(!strcmp(instr, T2[i])){
            if(para != NULL){
                printf("Erreur : l'instruction ne demande aucun parametre, ligne : %d\n", numLigne);
                return 0;
            }
            return 1;
        }
    }
    if(!strcmp(instr, "op")){    // Cas de l'instruction "op"
        if(!estUnNombre(para)){
            printf("Erreur : le parametre de 'op' doit etre un nombre, ligne : %d\n", numLigne);
            return 0;
        }
        short val = (short)strtol(para, NULL, 10);
        if(val < 0 || val > 15){
            printf("Erreur : l'instruction op demande un nombre compris entre 0 et 15 ligne : %d\n", numLigne);
            return 0;
        }
    }
    return 1;
}

int decompositionLigne(char Ligne[], ligneAssembleur *l,  int numLigne, int numLigneHexa){ // Ici, on note les informations des lignes (etiquettes, instructions, parametre)
    l->etiquette = NULL;
    l->instruction = NULL;
    l->parametre = NULL;
    l->numero = numLigneHexa;


    // Verification de l'etiquette

    char *positionDeuxPoints = strchr(Ligne,':');   // On regarde s'il y a ':' dans la ligne, si oui, on annalyse l'étiquette
    if (positionDeuxPoints != NULL){
        while(Ligne[0] == ' ' || Ligne[0] == '\t') // On tronque la ligne jusqu'au debut de l'étiquette
            Ligne ++;
        int longueurEtiquette = positionDeuxPoints - Ligne;
        if(longueurEtiquette == 0){
            printf("Erreur : etiquette trop petite à la ligne %d\n", numLigne);
            return 0;
        }

        l->etiquette = malloc((longueurEtiquette + 1) * sizeof(char));  // Allocation de memoire pour l'etiquette
        if(l->etiquette == NULL){
        printf("Erreur : allocation de mémoire échouee pour l'etiquette ligne %d\n ", numLigne);
        return 0;
        }
        strncpy(l->etiquette, Ligne, longueurEtiquette);
        l->etiquette[longueurEtiquette] = '\0';

        if(!isalpha(l->etiquette[0]) && l->etiquette[0] != '_'){  // On verifie que l'etiquette ne commence pas par autre chose que des lettres ou _
            printf("Erreur : L'etiquette ne commence pas par un caractere valide : %d\n", numLigne);  
            return 0;
        }
        for(int i = 0 ; i < longueurEtiquette ; i++)
            if(!isalnum(l->etiquette[i]) && l->etiquette[i]!='_'){   // On verifie si chaque caractere de l'etiquette est dans : A-Z, a-z, 0-9 ou _
                printf("Erreur : etiquette invalide ligne %d\n", numLigne);
                return 0;
            }


        Ligne = positionDeuxPoints+1;
    

        if(ligneVide(Ligne)){ // On voit si la ligne est seulement composée d'une etiquette
            printf("Erreur : etiquette sans instruction ligne %d\n", numLigne);
            return 0;
        }
    }


    // Verification de l'instruction :

    while((*Ligne == ' ') || (*Ligne == '\t'))
        Ligne++;    // Tronque la ligne jusqu'à l'instruction

    char *finInstruction = Ligne;
    while(*finInstruction != ' ' && *finInstruction != '\t' && *finInstruction != '\0' && *finInstruction != '\n' && *finInstruction != '\r') // On toruve la fin de l'instruction
        finInstruction++;
    
    int longueurInstruction = finInstruction - Ligne;  // Taille de l'instruction
    l->instruction = malloc((longueurInstruction + 1) * sizeof(char));
    if(l->instruction == NULL){
        printf("Erreur : allocation de mémoire échoué pour l'instruction ligne %d\n ", numLigne);
        return 0;
    }

    strncpy(l->instruction, Ligne, longueurInstruction);
    l->instruction[longueurInstruction] = '\0';

    const char* instructionsValides[] = {   // Liste des instruction valides
        "pop", "ipop", "push", "ipush", "push#", "jmp", "jnz",
        "call", "ret", "read", "write", "op", "rnd", "dup", "halt"
    };
    char instructionValide = 0;
    for(int i = 0 ; i<15 ; i++) // On verifie que l'instruction est une instruction valide
        if(strcmp(l->instruction, instructionsValides[i]) == 0){
            instructionValide = 1;
            break;
        }

    if(instructionValide == 0){
        printf("Erreur : Instruction invalide ligne %d\n", numLigne);
        return 0;
    }
            

    Ligne = finInstruction; // On tronque la ligne qui commence désormais apres l'instruction

    if(ligneVide(Ligne)) // On voit s'il y a un parametre a recuperer
        return 1;
        


    // Verification du parametre :

    Ligne++;
    if(Ligne[0] == ' '){    // On verifie qu'il y a un espace entre l'instruction et le parametre
        printf("Erreur : Parametre mal placé ligne %d\n", numLigne);
        return 0;
    }

    char *finParametre = Ligne; 
    while(*finParametre != ' ' && *finParametre != '\t' && *finParametre != '\n' && *finParametre != '\0' && *finParametre != '\r')
        finParametre++;
    
    int longueurParametre = finParametre - Ligne;  // Taille du parametre
    l->parametre = malloc((longueurParametre + 1) * sizeof(char));
    if(l->parametre == NULL){
        printf("Erreur : allocation de mémoire échouée pour le parametre ligne %d\n ", numLigne);
        return 0;
    }
    strncpy(l->parametre, Ligne, longueurParametre);
    l->parametre[longueurParametre] = '\0';

    
    if(estUnNombre(l->parametre)){  // Si le parametre est un nombre, on verifie si on va devoir le tronquer
        long val1 = strtol(l->parametre, NULL, 10);
        short val2 = (short)val1;
        if(val1 != val2){
            printf("\033[1;33mWarning : le parametre à ete tronque ligne : %d (valeur originale : %ld, tronquée : %d)\033[0m\n", numLigne, val1, val2);

            int nouvelleTaille = snprintf(NULL, 0, "%d", val2); // On trouve la taille du nombre converti afin de savoir si la chaine doit être realloc

            if(nouvelleTaille > strlen(l->parametre)){
                char *temp = realloc(l->parametre, (nouvelleTaille + 1) * sizeof(char));
                if (!temp){
                    printf("Erreur : allocation de mémoire échouée pour le parametre ligne %d\n", numLigne);
                    return 0;
                }
                l->parametre = temp;
            }

            snprintf(l->parametre, nouvelleTaille + 1, "%d", val2);
        }
    }
    

    Ligne = finParametre;

    if(ligneVide(Ligne))    // On verifie qu'il n'y a plus d'arguments apres le parametre
        return 1;
    printf("Erreur : Trop d'aguments ligne %d\n", numLigne);
    return 0;
}


