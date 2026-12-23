#ifndef DOK_H
#define DOK_H
#include "map.h"

#define M 32

// struktura roota
typedef struct root
{
    char name[M];
    int tipDoc; //vrsta liste koju koristimo 
                //npr. 1 - dvostruko vezana lista, 2 - jednostruko vezana lista, 3 - cirkularna lista
    doc *start;
    char typeShi[10][M];

    struct mapNode *p;
    void *nS;
} root;

// struktura dokumenata
typedef struct doc
{
    data *data;
    struct doc *next;
    struct doc *prev;
} doc;

// struktura podataka
typedef struct data
{
    char s[4][M];
    int i[4];
    double d[2];
} data;


#endif