#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "simulateur.h"

int tailleTabHexa = 0;  // Taille du tableau TabHexa

void initialisation(char *nomFichier){
    FILE* f = fopen(nomFichier, "r");
    if(f==NULL){      // Verifie que le fichier s'est bien ouvert
        printf("Erreur lors de l'ouverture du fichier hexa.txt\n");
        return;
    }


    ligneHexa **TabHexa = malloc(tailleTab * sizeof(ligneHexa *)); // Tableau contenant chaque ligne du fichier hexa.txt (taille forcement plus petite que TabLignes)
    char Instruction[3];
    char Parametre[5];
    while(fscanf(f, "%s", Instruction) == 1){   // On remplie la tableau TabHexa avec les infos de chaques lignes du fichier hexa.txt
        fscanf(f, "%s", Parametre);
        ligneHexa *l = malloc(sizeof(ligneHexa));
        if(!l){
            printf("Erreur : allocation de memoire d'une ligneHexa impossible\n");
            freeTabHexa(TabHexa);
            return;
        }
        l->instr = (char)strtol(Instruction, NULL, 16);  // On convertie la chaine de l'instruction en char pour faire un switch dans la prochaine fonction
        l->para = (short)strtol(Parametre, NULL, 16);   // On convertie la chaine du parametre en short afin de faciliter les additions
        TabHexa[tailleTabHexa++] = l;
        
    }
    fclose(f);
    execution(TabHexa);
}

void execution(ligneHexa **TabHexa){
    srand(time(NULL));    // On plante la graine pour op 14
    short Memoire[TAILLE_MEMOIRE];  // Mémoire de la machine
    int PC = 0;
    int SP = 0;
    char instr;
    short para;
    while(1){
        if(PC >= tailleTabHexa){
            printf("Erreur d'execution : le registre PC a dépassé la dernière ligne du fichier sans avoir trouvé un halt\n");
            freeTabHexa(TabHexa);
            return;
        }
        if(PC < 0){
            printf("Erreur d'execution : le registre PC est hors limites\n");
            freeTabHexa(TabHexa);
            return;
        }
        instr = TabHexa[PC]->instr;
        para = TabHexa[PC++]->para;
        switch(instr){  // Switch afin de trouver l'instruction à executer
            case 0x00: //pop
                if(!pop(&PC, &SP, Memoire, para)){
                    freeTabHexa(TabHexa);
                    return;
                }
                break;
            
            case 0x01: //ipop
                if(!ipop(&PC, &SP, Memoire)){
                    freeTabHexa(TabHexa);
                    return;
                }
                break;

            case 0x02: //push
                if(!push(&PC, &SP, Memoire, para)){
                    freeTabHexa(TabHexa);
                    return;
                }
                break;

            case 0x03: //ipush
                if(!ipush(&PC, &SP, Memoire)){
                    freeTabHexa(TabHexa);
                    return;
                }
                break;
            
            case 0x04: //push#
                if(!pushdiese(&PC, &SP, Memoire, para)){
                    freeTabHexa(TabHexa);
                    return;
                }
                break;

            case 0x05: //jmp
                if(!jmp(&PC, &SP, Memoire, para)){
                    freeTabHexa(TabHexa);
                    return;
                }
                break;
            
            case 0x06: //jnz
                if(!jnz(&PC, &SP, Memoire, para)){
                    freeTabHexa(TabHexa);
                    return;
                }
                break;
            
            case 0x07: //call
                if(!call(&PC, &SP, Memoire, para)){
                    freeTabHexa(TabHexa);
                    return;
                }
                break;

            case 0x08: //ret
                if(!ret(&PC, &SP, Memoire)){
                    freeTabHexa(TabHexa);
                    return;
                }
                break;
            
            case 0x09: //read
                if(!read(&PC, &SP, Memoire, para)){
                    freeTabHexa(TabHexa);
                    return;
                }
                break;
            
            case 0x0a: //write
                if(!write(&PC, &SP, Memoire, para)){
                    freeTabHexa(TabHexa);
                    return;
                }
                break;

            case 0x0b: //op
                if(!op(&PC, &SP, Memoire, para)){
                    freeTabHexa(TabHexa);
                    return;
                }
                break;

            case 0x0c: //rnd
                if(!rnd(&PC, &SP, Memoire, para)){
                    freeTabHexa(TabHexa);
                    return;
                }
                break;

            case 0x0d: //dup
                if(!dup(&PC, &SP, Memoire)){
                    freeTabHexa(TabHexa);
                    return;
                }
                break;
            
            case 0x63: //halt
                printf("Programme execute avec succes !\n");
                freeTabHexa(TabHexa);
                return;
            
            
            default:
                printf("Erreur d'execution ligne %d : instruction inconnue\n", PC);  // N'arrive jamais normalement...
                freeTabHexa(TabHexa);
                return;
        }
    }

}


void freeTabHexa(ligneHexa **T){
    for(int i = 0 ; i < tailleTabHexa ; i++)
        free(T[i]);
    free(T);
}

int lire(char *buffer, int taille){ // Fonction de lecture securisée de l'entrée standard
    if(fgets(buffer, taille, stdin) == NULL){
        printf("Erreur lors de la lecture de l'entree standard\n");
        return 0;
    }
    char *retour = strchr(buffer, '\n');
    if(!retour){
        printf("\033[1;33mWarning : l'entree etant trop longue, elle a ete tronquee aux 1024 premiers caracteres.\033[0m\n");
    }
    buffer[strlen(buffer)-1] = '\0';
    return 1;
}


// Definition de toutes les instructions :

//  00
int pop(int *PC, int *SP, short Memoire[], short para){
    if(*SP <= 0){
        printf("Erreur d'execution ligne %d : appel de pop avec une pile vide\n", *PC);
        return 0;
    }
    if(para < 0 || para >= TAILLE_MEMOIRE){
        printf("Erreur d'execution ligne %d : le parametre doit etre compris entre 0 et %d\n", *PC, TAILLE_MEMOIRE-1);
        return 0;
    }
    (*SP)--;
    Memoire[para] = Memoire[*SP];
    return 1;
}

// 01
int ipop(int *PC, int *SP, short Memoire[]){
    if(*SP < 2){
        printf("Erreur d'execution ligne %d : la pile a une taille strictement inferieur à 2\n", *PC);
        return 0;
    }
    short n = Memoire[(*SP)-1];
    if(n < 0 || n >= TAILLE_MEMOIRE){
        printf("Erreur d'execution ligne %d : la valeur du sommet de la pile n'est pas compris entre 0 et %d\n", *PC, TAILLE_MEMOIRE-1);
        return 0;
    }
    Memoire[n] = Memoire[*(SP)-2];
    *SP = (*SP)-2;
    return 1;
}


// 02
int push(int *PC, int *SP, short Memoire[], short para){
    if(*SP >= TAILLE_MEMOIRE){
        printf("Erreur d'execution ligne %d : la pile est pleine et ne peut pas recevoir une nouvelle valeur\n", *PC);
        return 0;
    }
    if(para < 0 || para >= TAILLE_MEMOIRE){
        printf("Erreur d'execution ligne %d : le parametre doit etre compris entre 0 et %d\n", *PC, TAILLE_MEMOIRE-1);
        return 0;
    }
    Memoire[*(SP)] = Memoire[para];
    (*SP)++;
    return 1;
}

// 03
int ipush(int *PC, int *SP, short Memoire[]){
    if(*SP <= 0){
        printf("Erreur d'execution ligne %d : appel de pop avec une pile vide\n", *PC);
        return 0;
    }
    short X = Memoire[*(SP) - 1];
    if(X < 0 || X >= TAILLE_MEMOIRE){
        printf("Erreur d'execution ligne %d : la valeur du sommet de la pile n'est pas compris entre 0 et %d\n", *PC, TAILLE_MEMOIRE-1);
        return 0;
    }
    Memoire[*(SP) - 1] = Memoire[X];
    return 1;
}

// 04 push#
int pushdiese(int *PC, int *SP, short Memoire[], short para){
    if(*SP >= TAILLE_MEMOIRE){
        printf("Erreur d'execution ligne %d : la pile est pleine et ne peut pas recevoir une nouvelle valeur\n", *PC);
        return 0;
    }
    Memoire[*(SP)] = para;
    (*SP)++;
    return 1;
}

// 05 
int jmp(int *PC, int *SP, short Memoire[], short para){
    short n = *(PC) + para;
    if(n < 0 || n >= tailleTabHexa){
        printf("Erreur d'execution ligne %d : le registre PC est hors limite\n", *PC);
        return 0;
    }
    *PC = n;
    return 1;
}

// 06
int jnz(int *PC, int *SP, short Memoire[], short para){
    if(*SP <= 0){
        printf("Erreur d'execution ligne %d : appel de jnz avec une pile vide\n", *PC);
        return 0;
    }
    (*SP)--;
    short n = *(PC) + para;
    short X = Memoire[*SP];
    if(X != 0){
        if(n < 0 || n >= tailleTabHexa){
            printf("Erreur d'execution ligne %d : le registre PC est hors limite\n", *PC);
            return 0;
        }
        *PC = n;
    }
    return 1;
}

// 07
int call(int *PC, int *SP, short Memoire[], short para){
    if(*SP >= TAILLE_MEMOIRE){
        printf("Erreur d'execution ligne %d : la pile est pleine et ne peut pas recevoir une nouvelle valeur\n", *PC);
        return 0;
    }
    Memoire[*SP] = *PC;  // Empile PC
    (*SP)++;
    short n = *PC + para;
    if(n < 0 || n >= tailleTabHexa){
        printf("Erreur d'execution ligne %d : le registre PC est hors limite\n", *PC);
        return 0;
    }
    *PC = n;  // Incrémente PC de adr
    return 1;
}

// 08
int ret(int *PC, int *SP, short Memoire[]){
    if(*SP <= 0){
        printf("Erreur d'execution ligne %d : appel de ret avec une pile vide\n", *PC);
        return 0;
    }
    (*SP)--;
    if(Memoire[*SP] < 0 || Memoire[*SP] >= tailleTabHexa){
        printf("Erreur d'execution ligne %d : la valeur du sommet de la pile n'est pas compris entre 0 et %d. Le registre PC est hors limite\n ", *PC, tailleTab-1);
        return 0;
    }
    *PC = Memoire[*SP];
    return 1;
}

// 09
int read(int *PC, int *SP, short Memoire[], short para){
    if(para < 0 || para >= TAILLE_MEMOIRE){
        printf("Erreur d'execution ligne %d : le parametre doit etre compris entre 0 et %d\n", *PC, TAILLE_MEMOIRE-1);
        return 0;
    }
    
    char buffer[1024];
    printf("Entrez une valeur : ");
    if(!lire(buffer, sizeof(buffer))){
        printf("Erreur d'execution ligne %d : entrée invalide\n", *PC);
        return 0;
    }
    char *endptr;
    long val1 = strtol(buffer, &endptr, 10);
    if(*endptr != '\n' && *endptr != '\0'){ // On verifie que l'entree est bien un nombre (Sans espace, lettre, etc)
        printf("Erreur d'execution ligne %d : entrée invalide\n", *PC);
        return 0;
    }
    short val2 = (short)val1;
    if(val1 != val2) printf("\033[1;33mWarning : l'entree a ete tronquee (valeur originale : %ld, tronquée : %d)\033[0m\n", val1, val2);

    Memoire[para] = val2;
    return 1;
}

// 10
int write(int *PC, int *SP, short Memoire[], short para){
    if(para < 0 || para >= TAILLE_MEMOIRE){
         printf("Erreur d'execution ligne %d : le parametre doit etre compris entre 0 et %d\n", *PC, TAILLE_MEMOIRE-1);
        return 0;
    }
    printf("%d\n", Memoire[para]);
    return 1;
}

// 11
int op(int *PC, int *SP, short Memoire[], short para){
    if(para != 9 && para != 15){    // Cas des operation comparant les deux éléments au sommet de la pile
        if(*SP < 2){
            printf("Erreur d'execution ligne %d : la pile a une taille strictement inferieur à 2\n", *PC);
            return 0;
        }
        (*SP)--;
    }
    else{
        if(*SP <= 0){   // Cas des opérations ne demandant qu'un seul élément
            printf("Erreur d'execution ligne %d : la pile est vide\n", *PC);
            return 0;
        }
    }
    long val1;
    switch(para){
        case 0: // Egalité
            if(Memoire[(*SP)-1] == Memoire[*SP])    Memoire[(*SP)-1] = 1;
            else                                    Memoire[(*SP)-1] = 0;
            break;

        case 1: // Inégalité
            if(Memoire[(*SP)-1] != Memoire[*SP])    Memoire[(*SP)-1] = 1;
            else                                    Memoire[(*SP)-1] = 0;
            break;
        
        case 2: // test ≥
            if(Memoire[(*SP)-1] >= Memoire[*SP])    Memoire[(*SP)-1] = 1;
            else                                    Memoire[(*SP)-1] = 0;
            break;
        
        case 3: // test ≤
            if(Memoire[(*SP)-1] <= Memoire[*SP])    Memoire[(*SP)-1] = 1;
            else                                    Memoire[(*SP)-1] = 0;
            break;
        
        case 4: // test >
            if(Memoire[(*SP)-1] > Memoire[*SP])    Memoire[(*SP)-1] = 1;
            else                                   Memoire[(*SP)-1] = 0;
            break;

        case 5: // test <
            if(Memoire[(*SP)-1] < Memoire[*SP])    Memoire[(*SP)-1] = 1;
            else                                   Memoire[(*SP)-1] = 0;
            break;
        
        case 6: // ou logique bit à bit
            Memoire[(*SP)-1] = Memoire[(*SP)-1] | Memoire[*SP];
            break;

        case 7: // Ou exclusif bit a bit
            Memoire[(*SP)-1] = Memoire[(*SP)-1] ^ Memoire[*SP];
            break;

        case 8: //et logique bit à bit
            Memoire[(*SP)-1] = Memoire[(*SP)-1] & Memoire[*SP];
            break;

        case 9: // NON bit à bit
            Memoire[(*SP)-1] = ~Memoire[(*SP)-1];
            break;

        case 10: // Addition
            val1 = Memoire[(*SP)-1] + Memoire[*SP];
            Memoire[(*SP)-1] = Memoire[(*SP)-1] + Memoire[*SP];
            if(val1 != Memoire[(*SP)-1]) printf("\033[1;33mWarning ligne %d : l'addition a ete tronquee (valeur originale : %ld, tronquée : %d)\033[0m\n", *PC, val1, Memoire[(*SP)-1]);
            break;

        case 11: // Soustraction
            val1 = Memoire[(*SP)-1] - Memoire[*SP];
            Memoire[(*SP)-1] = Memoire[(*SP)-1] - Memoire[*SP];
            if(val1 != Memoire[(*SP)-1]) printf("\033[1;33mWarning ligne %d : la soustraction a ete tronquee (valeur originale : %ld, tronquée : %d)\033[0m\n", *PC, val1, Memoire[(*SP)-1]);
            break;

        case 12: // Multiplication
            val1 = Memoire[(*SP)-1] * Memoire[*SP];
            Memoire[(*SP)-1] = Memoire[(*SP)-1] * Memoire[*SP];
            if(val1 != Memoire[(*SP)-1]) printf("\033[1;33mWarning ligne %d : la multiplication a ete tronquee (valeur originale : %ld, tronquée : %d)\033[0m\n", *PC, val1, Memoire[(*SP)-1]);
            break;

        case 13: // Division entiere
            if (Memoire[*SP] == 0){
                printf("Erreur d'execution ligne %d : division par 0\n", *PC);
                return 0;
            }
            Memoire[(*SP)-1] = Memoire[(*SP)-1] / Memoire[*SP];
            break;
        
        case 14: // Modulo
            if(Memoire[*SP] == 0){
                printf("Erreur d'execution ligne %d : modulo 0\n", *PC);
                return 0;
            }
            Memoire[(*SP)-1] = Memoire[(*SP)-1] % Memoire[*SP];
            break;

        case 15: // inverse la valeur du sommet de la pile
            if(Memoire[(*SP)-1] == -32768) printf("\033[1;33mWarning ligne %d : l'oppose de -32768 n'est pas representable sur 2 octets\033[0m\n", *PC);
            Memoire[(*SP)-1] = -1 * Memoire[(*SP)-1];
            break;
        
        default:    // Sécurité, n'arrive jamais normalement car vérifié dans assembleur.c
            printf("Erreur d'execution ligne %d : le parametre de op doit être compris entre 0 et 15", *PC);
            return 0;
    }

    return 1;
}

// 12
int rnd(int *PC, int *SP, short Memoire[], short para){
    if(*SP >= TAILLE_MEMOIRE){
        printf("Erreur d'execution ligne %d : la pile est pleine et ne peut pas recevoir une nouvelle valeur\n", *PC);
        return 0;
    }
    if(para > 0){
        Memoire[*SP] = rand()%para;
    }
    else{
        Memoire[*SP] = -1 * (rand()%(para-2));
    }
    (*SP)++;
    return 1;
}

// 13
int dup(int *PC, int *SP, short Memoire[]){
    if(*SP >= TAILLE_MEMOIRE){
        printf("Erreur d'execution ligne %d : la pile est pleine et ne peut pas recevoir une nouvelle valeur\n", *PC);
        return 0;
    }
    if(*SP <= 0){
        printf("Erreur d'execution ligne %d : appel de dup avec une pile vide\n", *PC);
    }
    Memoire[*SP] = Memoire[(*SP)-1];
    (*SP)++;
    return 1;
}