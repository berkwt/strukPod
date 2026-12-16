#ifndef B3_H
#define B3_H

typedef struct node {
    int value;
    struct node *left;
    struct node *right;
} node;

node *createNode(int value);
node *insert(node *root, int value);
node *search(node *root, int value);
node *findMin(node *root);
node *deleteNode(node *root, int value);

void inOrder(node *root);
void preOrder(node *root);
void postOrder(node *root);
void levelOrder(node *root);

void free3(node *root);
void printMenu(void);

#endif // B3_H
