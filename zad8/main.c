#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "b3.h"

int main(void) {
    node *root = NULL;
    int izbor = 0, broj = 0;

    do {
        printMenu();
        if (scanf("%d", &izbor) != 1) {
            while (getchar() != '\n');
            printf("Neispravan unos.\n");
            continue;
        }

        switch (izbor) {
            case 1:
                printf("Unesite broj za dodavanje: ");
                if (scanf("%d", &broj) == 1) {
                    root = insert(root, broj);
                }
                break;

            case 2:
                printf("Unesite broj koji trazite: ");
                if (scanf("%d", &broj) == 1) {
                    if (search(root, broj) != NULL)
                        printf("Element %d je pronaden u stablu.\n", broj);
                    else
                        printf("Element %d NE postoji u stablu.\n", broj);
                }
                break;

            case 3:
                printf("Unesite broj za brisanje: ");
                if (scanf("%d", &broj) == 1) {
                    root = deleteNode(root, broj);
                }
                break;

            case 4:
                printf("Inorder: ");
                inOrder(root);
                printf("\n");
                break;

            case 5:
                printf("Preorder: ");
                preOrder(root);
                printf("\n");
                break;

            case 6:
                printf("Postorder: ");
                postOrder(root);
                printf("\n");
                break;

            case 7:
                printf("Level order: ");
                levelOrder(root);
                printf("\n");
                break;

            case 8:
                printf("Izlaz iz programa...\n");
                break;

            default:
                printf("Nepoznata opcija.\n");
                break;
        }
    } while (izbor != 8);

    free3(root);
    return 0;
}
