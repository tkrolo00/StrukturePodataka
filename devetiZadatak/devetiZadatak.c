#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MEM_ALLOC_ERROR -1
#define FILE_OPEN_ERROR -2
#define SUCCESS_FUNC     1
#define BUF_SIZE         10

typedef struct _cvor {
    int value;
    struct _cvor *livo;
    struct _cvor *desno;
} Cvor;

Cvor* stvori_cvor(int value);
Cvor* insert(Cvor *root, int value);
int   replace(Cvor *root);
int   inorder_ispis(Cvor *root);
int   inorder_datoteka(Cvor *root, FILE *fp);
int   free_tree(Cvor *root);

int main() {
    Cvor *root_zadani = NULL;
    int niz[BUF_SIZE] = { 2, 5, 7, 8, 11, 1, 4, 2, 3, 7 };

    for (int i = 0; i < BUF_SIZE; i++) {
        root_zadani = insert(root_zadani, niz[i]);
    }

    printf("Inorder: ");
    inorder_ispis(root_zadani);
    printf("\n");

    replace(root_zadani);

    printf("Inorder nakon replacea: ");
    inorder_ispis(root_zadani);
    printf("\n\n");

    free_tree(root_zadani);

    Cvor *root_rand = NULL;
    srand((unsigned int)time(NULL));

    printf("Random brojevi: ");
    for (int i = 0; i < BUF_SIZE; i++) {
        int slucajni = 11 + (rand() % 79);
        printf("%d ", slucajni);
        root_rand = insert(root_rand, slucajni);
    }
    printf("\n");

    FILE *fp = fopen("rezultat.txt", "w");
    if (fp == NULL) {
        free_tree(root_rand);
        return FILE_OPEN_ERROR;
    }

    fprintf(fp, "Inorder nakon inserta:\n");
    inorder_datoteka(root_rand, fp);
    fprintf(fp, "\n");

    replace(root_rand);

    fprintf(fp, "Inorder nakon replacea:\n");
    inorder_datoteka(root_rand, fp);
    fprintf(fp, "\n");

    fclose(fp);

    free_tree(root_rand);
    return 0;
}

Cvor* stvori_cvor(int value) {
    Cvor *novi = malloc(sizeof(Cvor));
    if (novi == NULL) {
        printf("Alokacija neuspjesna!\n");
        return NULL;
    }

    novi->value = value;
    novi->livo  = NULL;
    novi->desno = NULL;

    return novi;
}

Cvor* insert(Cvor *root, int value) {
    if (root == NULL) {
        return stvori_cvor(value);
    }

    if (value >= root->value) {
        root->livo = insert(root->livo, value);
    } else {
        root->desno = insert(root->desno, value);
    }

    return root;
}

int replace(Cvor *root) {
    if (root == NULL) {
        return 0;
    }

    int stari_value = root->value;
    int suma_livo   = replace(root->livo);
    int suma_desno  = replace(root->desno);
    root->value     = suma_livo + suma_desno;

    return stari_value + root->value;
}

int inorder_ispis(Cvor *root) {
    if (root == NULL) {
        return SUCCESS_FUNC;
    }
    inorder_ispis(root->livo);
    printf("%d ", root->value);
    inorder_ispis(root->desno);

    return SUCCESS_FUNC;
}

int inorder_datoteka(Cvor *root, FILE *fp) {
    if (root == NULL) {
        return SUCCESS_FUNC;
    }
    inorder_datoteka(root->livo, fp);
    fprintf(fp, "%d ", root->value);
    inorder_datoteka(root->desno, fp);

    return SUCCESS_FUNC;
}

int free_tree(Cvor *root) {
    if (root == NULL) {
        return SUCCESS_FUNC;
    }
    free_tree(root->livo);
    free_tree(root->desno);
    free(root);

    return SUCCESS_FUNC;
}