#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define M 32

typedef struct node
{
    char name[M];
    struct node *p;
    struct node *fC;
    struct node *nS;
} node;

node *birth(const char *name, node *parent)
{
    node *newNode = (node *)malloc(sizeof(node));
    if (newNode == NULL)
    {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->name, name, M);
    newNode->name[M - 1] = '\0';
    newNode->p = parent;
    newNode->fC = NULL;
    newNode->nS = NULL;
    return newNode;
}

// md - make dihrectory
void md(node *current, const char *name)
{
    if (strlen(name) == 0)
    {
        printf("Naziv direktorija ne moze biti prazan.\n");
        return;
    }

    node *prev = NULL;
    node *currChild = current->fC;

    while (currChild != NULL)
    {
        if (strcmp(currChild->name, name) == 0)
        {
            printf("Direktorij '%s' vec postoji u trenutnom direktoriju.\n", name);
            return;
        }
        prev = currChild;
        currChild = currChild->nS;
    }

    node *newDir = birth(name, current);
    if (prev == NULL)
    {
        current->fC = newDir;
    }
    else
    {
        prev->nS = newDir;
    }
    printf("Kreiran direktorij '%s'.\n", name);
}
void out3(node *n, const char *prefiks)
{
    if (n == NULL)
        return;

    char novaPutanja[256];
    if (prefiks[0] == '\0')
    {
        snprintf(novaPutanja, sizeof(novaPutanja), "%s", n->name);
    }
    else
    {
        snprintf(novaPutanja, sizeof(novaPutanja), "%s/%s", prefiks, n->name);
    }
    printf("%s\n", novaPutanja);
    if (n->fC != NULL)
    {
        out3(n->fC, novaPutanja);
    }
    if (n->nS != NULL)
    {
        out3(n->nS, prefiks);
    }
}

// cd dir - change directory (u dite)
node *cdKid(node *current, const char *name)
{

    node *currChild = current->fC;
    while (currChild != NULL)
    {
        if (strcmp(currChild->name, name) == 0)
        {
            return currChild;
        }
        currChild = currChild->nS;
    }

    printf("Direktorij '%s' ne postoji u trenutnom direktoriju.\n", name);
    return current;
}

// cd - change directory (u roditelja)
node *cdParent(node *current)
{
    if (current->p != NULL)
    {
        return current->p;
    }
    else
    {
        printf("Vec ste u korijenskom direktoriju, nema roditelja.\n");
        return current;
    }
}
// dir - list
void dir(node *current)
{
    if (current->fC == NULL)
    {
        printf("Trenutni direktorij '%s' je prazan.\n", current->name);
        return;
    }

    printf("Sadrzaj direktorija '%s':\n", current->name);
    out3(current->fC, "");
}

void free3(node *current)
{
    if (current == NULL)
        return;

    free3(current->fC);
    free3(current->nS);
    free(current);
}
void rN(char *buffer, size_t size)
{
    if (fgets(buffer, (int)size, stdin) != NULL)
    {
        buffer[strcspn(buffer, "\r\n")] = '\0';
    }
}
void printMenu(const node *current)
{
    printf("Trenutni direktorij: %s\n", current->name);
    printf("1 - \"md\" (stvori direktorij)\n");
    printf("2 - \"cd dir\" (udi u direktorij)\n");
    printf("3 - \"cd\" (povratak u prethodni direktorij)\n");
    printf("4 - \"dir\" (ispis sadrzaja)\n");
    printf("5 - izlaz\n");
    printf("Odabir: ");
}
int main(void)
{
    node *root = birth("C:\\", NULL);
    node *current = root;

    int choice;
    char name[M];

    while (1)
    {
        printMenu(current);
        if (scanf("%d", &choice) != 1)
        {
            printf("Neispravan unos.\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
            {
            }
            continue;
        }

        int c;
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }

        switch (choice)
        {
        case 1:
            printf("Unesite naziv novog direktorija: ");
            rN(name, sizeof(name));
            md(current, name);
            break;
        case 2:
            printf("Unesite naziv direktorija u koji zelite uci: ");
            rN(name, sizeof(name));
            current = cdKid(current, name);
            break;
        case 3:
            current = cdParent(current);
            break;
        case 4:
            dir(current);
            break;
        case 5:
            free3(root);
            printf("Izlaz iz programa.\n");
            return 0;
        default:
            printf("Nepoznata opcija. Odaberite broj od 1 do 5.\n");
            break;
        }
    }
}