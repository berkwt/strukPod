#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "b3.h"


typedef struct qNode {
    node *treeNode;
    struct qNode *next;
} qNode;

//dodavanje na kraj reda
static void enqueue(qNode **front, qNode **rear, node *tNode) {
    qNode *newQ = (qNode *)malloc(sizeof(qNode));
    if (!newQ) {
        fprintf(stderr, "Greska pri alokaciji memorije za red.\n");
        exit(EXIT_FAILURE);
    }
    newQ->treeNode = tNode;
    newQ->next = NULL;

    if (*rear == NULL) {
        *front = *rear = newQ;
        return;
    }
    (*rear)->next = newQ;
    *rear = newQ;
}

//uzimanje sa pocetka reda
static node *dequeue(qNode **front, qNode **rear) {
    if (*front == NULL)
        return NULL;

    qNode *temp = *front;
    node *tNode = temp->treeNode;
    *front = (*front)->next;

    if (*front == NULL)
        *rear = NULL;

    free(temp);
    return tNode;
}

// Stvaranje novog čvora
node *createNode(int value) {
    node *newNode = (node *)malloc(sizeof(node));
    if (newNode == NULL) {
        fprintf(stderr, "Greska pri alokaciji memorije.\n");
        exit(EXIT_FAILURE);
    }
    newNode->value = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Unos novog elementa u b3
node *insert(node *root, int value) {
    if (root == NULL) {
        return createNode(value);
    }

    if (value < root->value) {
        root->left = insert(root->left, value);
    } else if (value > root->value) {
        root->right = insert(root->right, value);
    } else {
        printf("Element %d vec postoji u stablu.\n", value);
    }

    return root;
}

// Pretraživanje elementa
node *search(node *root, int value) {
    if (root == NULL || root->value == value) {
        return root;
    }

    if (value < root->value) {
        return search(root->left, value);
    }
    return search(root->right, value);
}

// Pronalaženje najmanjeg elementa (pomoćna funkcija za brisanje)
node *findMin(node *root) {
    while (root != NULL && root->left != NULL) {
        root = root->left;
    }
    return root;
}

// Brisanje elementa iz b3
node *deleteNode(node *root, int value) {
    if (root == NULL) {
        printf("Element %d nije pronaden u stablu.\n", value);
        return NULL;
    }

    if (value < root->value) {
        root->left = deleteNode(root->left, value);
    } else if (value > root->value) {
        root->right = deleteNode(root->right, value);
    } else {
        // Slučaj 1 i 2: čvor bez djece ili s jednim djetetom
        if (root->left == NULL) {
            node *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            node *temp = root->left;
            free(root);
            return temp;
        }

        // Slučaj 3: čvor s dvoje djece (zamjena najmanjim iz desnog podstabla)
        node *temp = findMin(root->right);
        root->value = temp->value;
        root->right = deleteNode(root->right, temp->value);
    }

    return root;
}

// Ispisi
void inOrder(node *root) {
    if (root == NULL) return;
    inOrder(root->left);
    printf("%d ", root->value);
    inOrder(root->right);
}

void preOrder(node *root) {
    if (root == NULL) return;
    printf("%d ", root->value);
    preOrder(root->left);
    preOrder(root->right);
}

void postOrder(node *root) {
    if (root == NULL) return;
    postOrder(root->left);
    postOrder(root->right);
    printf("%d ", root->value);
}

void levelOrder(node *root) {
    if (root == NULL) return;

    qNode *front = NULL, *rear = NULL;
    enqueue(&front, &rear, root);

    while (front != NULL) {
        node *current = dequeue(&front, &rear);
        printf("%d ", current->value);

        if (current->left != NULL)
            enqueue(&front, &rear, current->left);
        if (current->right != NULL)
            enqueue(&front, &rear, current->right);
    }
}

// Oslobađanje cijelog stabla
void free3(node *root) {
    if (root == NULL) return;
    free3(root->left);
    free3(root->right);
    free(root);
}

void printMenu(void) {
    printf("\n--- BINARNO STABLO PRETRAZIVANJA (b3) ---\n");
    printf("1 - Unos novog elementa\n");
    printf("2 - Pronalazenje elementa\n");
    printf("3 - Brisanje elementa\n");
    printf("4 - Ispis: Inorder\n");
    printf("5 - Ispis: Preorder\n");
    printf("6 - Ispis: Postorder\n");
    printf("7 - Ispis: Level order\n");
    printf("8 - Izlaz\n");
    printf("Odabir: ");
}
