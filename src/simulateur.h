#ifndef SIMULATEUR_H
#define SIMULATEUR_H
#include "assembleur.h" // Utilisation de la variable tailleTab

#define TAILLE_MEMOIRE 5000 // Taille de la memoire

typedef struct{
    char instr;
    short para;
} ligneHexa;



// PROTOTYPES

void initialisation(char *nomFichier);
void execution(ligneHexa **TabHexa);
void freeTabHexa(ligneHexa **T);
int lire(char *buffer, int taille);

int pop(int *PC, int *SP, short Memoire[], short para);         // 00
int ipop(int *PC, int *SP, short Memoire[]);                    // 01
int push(int *PC, int *SP, short Memoire[], short para);        // 02
int ipush(int *PC, int *SP, short Memoire[]);                   // 03
int pushdiese(int *PC, int *SP, short Memoire[], short para);   // 04
int jmp(int *PC, int *SP, short Memoire[], short para);         // 05
int jnz(int *PC, int *SP, short Memoire[], short para);         // 06
int call(int *PC, int *SP, short Memoire[], short para);        // 07
int ret(int *PC, int *SP, short Memoire[]);                     // 08
int read(int *PC, int *SP, short Memoire[], short para);        // 09
int write(int *PC, int *SP, short Memoire[], short para);       // 10
int op(int *PC, int *SP, short Memoire[], short para);          // 11
int rnd(int *PC, int *SP, short Memoire[], short para);         // 12
int dup(int *PC, int *SP, short Memoire[]);                     // 13


#endif // SIMULATEUR_H