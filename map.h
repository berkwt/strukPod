#ifndef MAP_H
#define MAP_H

#define M 32

// struktura mapa
typedef struct mapNode
{
    char name[M];
    struct mapNode *p;
    void *fC;
    void *nS;
} mapNode;

// funkcije stvaranja mapa
mapNode *birth(const char *name, mapNode *parent);
void md(mapNode *current, const char *name);

// navigacija mapama
mapNode *cdKid(mapNode *current, const char *name);
mapNode *cdParent(mapNode *current);

//ispisi

#endif