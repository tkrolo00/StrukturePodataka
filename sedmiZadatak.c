#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE        100
#define MEM_ALLOC_ERROR  -1
#define SUCCESS_FUNC      1

typedef struct _direktorij {
    char naziv[BUF_SIZE];
    struct _direktorij *parent;
    struct _direktorij *subdir;
    struct _direktorij *next;
} Direktorij;

Direktorij *stvori_direktorij(const char *naziv, Direktorij *parent);
Direktorij *cd_dir(Direktorij *trenutni, const char *naziv);
Direktorij *cd_nazad(Direktorij *trenutni);
int md(Direktorij *trenutni, const char *naziv);
int dir(Direktorij *trenutni);
int free_mem(Direktorij *dir_node);

int main() {
    Direktorij *head_root = stvori_direktorij("root", NULL);

    if (head_root == NULL) {
        return MEM_ALLOC_ERROR;
    }

    Direktorij *current = head_root;
    int  izbor = 0;
    char ime[BUF_SIZE];

    do {
        printf("\nTrenutni direktorij: %s\n", current->naziv);
        printf("1 - md\n2 - cd dir\n3 - cd..\n4 - dir\n5 - izlaz\n");
        printf("Odabir: ");
        if (scanf_s("%d", &izbor) != 1) {
            break;
        }

        switch (izbor) {
        case 1:
            printf("Unesite naziv novog direktorija: ");
            scanf_s("%s", ime, (unsigned)sizeof(ime));
            md(current, ime);
            break;

        case 2:
            printf("Unesite naziv direktorija: ");
            scanf_s("%s", ime, (unsigned)sizeof(ime));
            current = cd_dir(current, ime);
            break;

        case 3:
            current = cd_nazad(current);
            break;

        case 4:
            dir(current);
            break;

        case 5:
            printf("Izlaz iz programa.\n");
            break;

        default:
            printf("Nepostojeca opcija!\n");
            break;
        }
    } while (izbor != 5);

    free_mem(head_root);
    return 0;
}

Direktorij *stvori_direktorij(const char *naziv, Direktorij *parent) {
    Direktorij *novi = malloc(sizeof(Direktorij));
    if (novi == NULL) {
        printf("Alokacija neuspjesna!\n");
        return NULL;
    }

    strcpy_s(novi->naziv, BUF_SIZE, naziv);
    novi->parent = parent;
    novi->next   = NULL;

    novi->subdir = malloc(sizeof(Direktorij));

    if (novi->subdir == NULL) {
        printf("Alokacija neuspjesna!\n");
        free(novi);
        return NULL;
    }

    novi->subdir->naziv[0] = '\0';
    novi->subdir->parent = novi;
    novi->subdir->subdir = NULL;
    novi->subdir->next   = NULL;

    return novi;
}

int md(Direktorij *current, const char *naziv) {
    Direktorij *check = current->subdir->next;
    while (check != NULL) {
        if (strcmp(check->naziv, naziv) == 0) {
            printf("Direktorij '%s' vec postoji!\n", naziv);
            return SUCCESS_FUNC;
        }
        check = check->next;
    }

    Direktorij *novi = stvori_direktorij(naziv, current);
    if (novi == NULL) {
        return MEM_ALLOC_ERROR;
    }

    novi->next = current->subdir->next;
    current->subdir->next = novi;
    printf("Kreiran direktorij '%s'.\n", naziv);
    return SUCCESS_FUNC;
}

Direktorij *cd_dir(Direktorij *current, const char *naziv) {
    Direktorij *check = current->subdir->next;
    while (check != NULL) {
        if (strcmp(check->naziv, naziv) == 0) {
            return check;
        }
        check = check->next;
    }

    printf("Direktorij '%s' nije pronadjen!\n", naziv);
    return current;
}

Direktorij *cd_nazad(Direktorij *current) {
    if (current->parent == NULL) {
        printf("Vec ste u root direktoriju!\n");
        return current;
    }
    return current->parent;
}

int dir(Direktorij *current) {
    Direktorij *ls_dir = current->subdir->next;
    printf("\nSadrzaj direktorija '%s':\n", current->naziv);

    if (ls_dir == NULL) {
        printf("  (prazan)\n");
        return SUCCESS_FUNC;
    }

    while (ls_dir != NULL) {
        printf("  <DIR> %s\n", ls_dir->naziv);
        ls_dir = ls_dir->next;
    }

    return SUCCESS_FUNC;
}

int free_mem(Direktorij *dir_node) {
    if (dir_node == NULL) {
        return SUCCESS_FUNC;
    }

    if (dir_node->subdir != NULL) {
        Direktorij *child = dir_node->subdir->next;
        while (child != NULL) {
            Direktorij *next_node = child->next;
            free_mem(child);
            child = next_node;
        }
        free(dir_node->subdir);
    }

    free(dir_node);

    return SUCCESS_FUNC;
}