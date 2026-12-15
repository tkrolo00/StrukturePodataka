#include <stdio.h>
#include <stdlib.h>

#define MEM_ALLOC_ERROR -1
#define SUCCESS_FUNC     1
#define BUF_SIZE         100  

typedef struct _bin_stablo {
    int value;
    struct _bin_stablo *livo;
    struct _bin_stablo *desno;
} BinStablo;

BinStablo* stvori_cvor(int value);
BinStablo* insert(BinStablo *root, int value);
BinStablo* search(BinStablo *root, int value);
BinStablo* pronadi_min(BinStablo *root);
BinStablo* delete_cvor(BinStablo *root, int value);
int        inorder(BinStablo *root);
int        preorder(BinStablo *root);
int        postorder(BinStablo *root);
int        level_order(BinStablo *root);
int        free_tree(BinStablo *root);

int main() {
    BinStablo *root     = NULL;
    int        izbor    = 0;
    int        x        = 0;

    do {
        printf("1 - Unesi element\n");
        printf("2 - Pronadji element\n");
        printf("3 - Obrisi element\n");
        printf("4 - Ispis inorder\n");
        printf("5 - Ispis preorder\n");
        printf("6 - Ispis postorder\n");
        printf("7 - Ispis level order\n");
        printf("8 - Izlaz\n");
        printf("Odabir: ");

        if (scanf_s("%d", &izbor) != 1) {
            break;
        }

        switch (izbor) {
            case 1:
                printf("Unesi vrijednost: ");
                scanf_s("%d", &x);
                root = insert(root, x);
                break;

            case 2:
                printf("Unesi trazenu vrijednost: ");
                scanf_s("%d", &x);
                if (search(root, x) != NULL) {
                    printf("%d je pronadjen u stablu.\n", x);
                } else {
                    printf("%d nije pronadjen u stablu.\n", x);
                }
                break;

            case 3:
                printf("Unesi vrijednost za brisanje: ");
                scanf_s("%d", &x);
                root = delete_cvor(root, x);
                break;

            case 4:
                printf("Inorder: ");
                inorder(root);
                printf("\n");
                break;

            case 5:
                printf("Preorder: ");
                preorder(root);
                printf("\n");
                break;

            case 6:
                printf("Postorder: ");
                postorder(root);
                printf("\n");
                break;

            case 7:
                printf("Level order: ");
                level_order(root);
                printf("\n");
                break;

            case 8:
                printf("Izlaz iz programa.\n");
                break;

            default:
                printf("Nepostoji opcija!\n");
                break;
        }
    } while (izbor != 8);

    free_tree(root);
    return 0;
}

BinStablo* stvori_cvor(int value) {
    BinStablo *novi = malloc(sizeof(BinStablo));
    if (novi == NULL) {
        printf("Alokacija neuspjesna\n");
        return NULL;
    }

    novi->value = value;
    novi->livo  = NULL;
    novi->desno = NULL;

    return novi;
}

BinStablo* insert(BinStablo *root, int value) {
    if (root == NULL) {
        return stvori_cvor(value);
    }

    if (value < root->value) {
        root->livo = insert(root->livo, value);
    } else if (value > root->value) {
        root->desno = insert(root->desno, value);
    } else {
        printf("%d vec postoji u stablu.\n", value);
    }

    return root;
}

BinStablo* search(BinStablo *root, int value) {
    if (root == NULL || root->value == value) {
        return root;
    }

    if (value < root->value) {
        return search(root->livo, value);
    }
    return search(root->desno, value);
}

BinStablo* pronadi_min(BinStablo *root) {
    while (root != NULL && root->livo != NULL) {
        root = root->livo;
    }
    return root;
}

BinStablo* delete_cvor(BinStablo *root, int value) {
    if (root == NULL) {
        printf("%d nije pronadjen.\n", value);
        return NULL;
    }

    if (value < root->value) {
        root->livo = delete_cvor(root->livo, value);
    } else if (value > root->value) {
        root->desno = delete_cvor(root->desno, value);
    } else {
        if (root->livo == NULL) {
            BinStablo *temp = root->desno;
            free(root);
            return temp;
        }
        if (root->desno == NULL) {
            BinStablo *temp = root->livo;
            free(root);
            return temp;
        }
        BinStablo *sljedbenik = pronadi_min(root->desno);
        root->value = sljedbenik->value;
        root->desno = delete_cvor(root->desno, sljedbenik->value);
    }

    return root;
}

int inorder(BinStablo *root) {
    if (root == NULL) {
        return SUCCESS_FUNC;
    }
    
    inorder(root->livo);
    printf("%d ", root->value);
    inorder(root->desno);
    
    return SUCCESS_FUNC;
}

int preorder(BinStablo *root) {
    if (root == NULL) {
        return SUCCESS_FUNC;
    }
    
    printf("%d ", root->value);
    preorder(root->livo);
    preorder(root->desno);
    
    return SUCCESS_FUNC;
}

int postorder(BinStablo *root) {
    if (root == NULL) { 
        return SUCCESS_FUNC;
    }
    
    postorder(root->livo);
    postorder(root->desno);
    printf("%d ", root->value);
    
    return SUCCESS_FUNC;
}

int level_order(BinStablo *root) {
    if (root == NULL) {
        printf("prazno");
        return SUCCESS_FUNC;
    }

    int kapacitet = 64;
    BinStablo **red = malloc(sizeof(BinStablo*) * kapacitet);
    if (red == NULL) {
        printf("Alokacija neuspjesna\n");
        return MEM_ALLOC_ERROR;
    }

    int front = 0, rear = 0;
    red[rear++] = root;

    while (front < rear) {
        if (rear >= kapacitet) {
            kapacitet *= 2;
            BinStablo **novi_red = realloc(red, sizeof(BinStablo*) * kapacitet);
            if (novi_red == NULL) {
                free(red);
                printf("Alokacija neuspjesna\n");
                return MEM_ALLOC_ERROR;
            }
            red = novi_red;
        }

        BinStablo *trenutni = red[front++];
        printf("%d ", trenutni->value);

        if (trenutni->livo != NULL) {
            if (rear >= kapacitet) {
                kapacitet *= 2;
                BinStablo **novi_red = realloc(red, sizeof(BinStablo*) * kapacitet);
                if (novi_red == NULL) {
                    free(red);
                    printf("Alokacija neuspjesna\n");
                    return MEM_ALLOC_ERROR;
                }
                red = novi_red;
            }
            red[rear++] = trenutni->livo;
        }

        if (trenutni->desno != NULL) {
            if (rear >= kapacitet) {
                kapacitet *= 2;
                BinStablo **novi_red = realloc(red, sizeof(BinStablo*) * kapacitet);
                if (novi_red == NULL) {
                    free(red);
                    printf("Alokacija neuspjesna\n");
                    return MEM_ALLOC_ERROR;
                }
                red = novi_red;
            }
            red[rear++] = trenutni->desno;
        }
    }

    free(red);
    return SUCCESS_FUNC;
}

int free_tree(BinStablo *root) {
    if (root == NULL) {
        return SUCCESS_FUNC;
    }

    free_tree(root->livo);
    free_tree(root->desno);
    free(root);

    return SUCCESS_FUNC;
}