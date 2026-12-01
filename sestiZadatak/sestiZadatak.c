#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE                100
#define MEM_ALLOC_ERROR         -1
#define FILE_OPEN_ERROR         -2
#define EMPTY_FILE_ERROR        -3
#define FORMAT_ERROR            -4
#define SUCCESS_FUNC             1

typedef struct _artikl {
    char    naziv[BUF_SIZE];
    int     kolicina;
    double  cijena;
    struct _artikl *next;
} Artikl;

typedef struct _racun {
    char    datum[11];
    Artikl  artikli; 
    struct _racun *next;
} Racun;

int     dodaj_artikl(Artikl* head, const char* naziv, int kol, double cijena);
Racun*  nadji_ili_dodaj_racun(Racun* head, const char* datum);
int     ucitaj_racun(Racun* head, const char* ime_dat);
int     free_mem(Racun* head);

int main() {
    Racun   head = { 0 }; 
    FILE   *file = fopen("racuni/racuni.txt", "r");
    char    buffer[BUF_SIZE];

    if (file == NULL) {
        return FILE_OPEN_ERROR;
    }

    while (fscanf(file, "%99s", buffer) == 1) {
        ucitaj_racun(&head, buffer);
    }

    fclose(file);

    char artikl[100], od[11], do_d[11];
    printf("Artikl, od (YYYY-MM-DD), do (YYYY-MM-DD): ");
    scanf("%99s %10s %10s", artikl, od, do_d);

    int     ukup_kol = 0;
    double  ukup_iznos = 0.0;

    for (Racun *racun = head.next; racun; racun = racun->next) {
        if (strcmp(racun->datum, od) >= 0 && strcmp(racun->datum, do_d) <= 0) {
            for (Artikl *a = racun->artikli.next; a; a = a->next) {
                if (strcmp(a->naziv, artikl) == 0) {
                    ukup_kol += a->kolicina;
                    ukup_iznos += a->kolicina * a->cijena;
                }
            }
        }
    }

    printf("Kolicina: %d, Potroseno: %.2f\n", ukup_kol, ukup_iznos);
    free_mem(&head);
    return 0;
}

int dodaj_artikl(Artikl* head, const char* naziv, int kol, double cijena) {
    Artikl* p = head;
    while (p->next && strcmp(p->next->naziv, naziv) < 0) {
        p = p->next;
    }
    if (p->next && strcmp(p->next->naziv, naziv) == 0) {
        p->next->kolicina += kol;
        return SUCCESS_FUNC;
    }

    Artikl* novi = malloc(sizeof(Artikl));
    if (novi == NULL) {
        return MEM_ALLOC_ERROR;
    }

    strcpy(novi->naziv, naziv);
    novi->kolicina  = kol;
    novi->cijena    = cijena;
    novi->next      = p->next;
    p->next         = novi;

    return SUCCESS_FUNC;
}

Racun* nadji_ili_dodaj_racun(Racun* head, const char* datum) {
    Racun* p = head;
    while (p->next && strcmp(p->next->datum, datum) < 0)
        p = p->next;

    if (p->next && strcmp(p->next->datum, datum) == 0)
        return p->next;

    Racun* novi = malloc(sizeof(Racun));
    if (novi == NULL) {
        return NULL;
    }

    strcpy(novi->datum, datum);
    novi->artikli.next  = NULL;
    novi->next          = p->next;
    p->next             = novi;

    return novi;
}

int ucitaj_racun(Racun* head, const char* ime_racuna) {
    char putanja[200];
    snprintf(putanja, sizeof(putanja), "racuni/%s", ime_racuna);

    FILE* file = fopen(putanja, "r");
    if (file == NULL) {
        return FILE_OPEN_ERROR;
    }

    char    red[256];
    int     ima_datum   = 0;
    Racun*  racun       = NULL;

    while (fgets(red, sizeof(red), file)) {
        char provjera;
        if (sscanf(red, " %c", &provjera) != 1) {
            continue;
        }

        if (!ima_datum) {
            char datum[11];
            int god, misec, dat;
            if (sscanf(red, " %10s", datum) != 1 ||
                sscanf(datum, "%4d-%2d-%2d", &god, &misec, &dat) != 3 ||
                strlen(datum) != 10 || datum[4] != '-' || datum[7] != '-') {
                fclose(file);
                return FORMAT_ERROR;
            }

            racun = nadji_ili_dodaj_racun(head, datum);

            if (racun == NULL) {
                fclose(file);
                return MEM_ALLOC_ERROR;
            }
            ima_datum = 1;
        }
        else {
            char    naziv[BUF_SIZE];
            int     kol;
            double  cijena;
            if (sscanf(red, " %99[^,], %d, %lf", naziv, &kol, &cijena) == 3) {
                if (dodaj_artikl(&racun->artikli, naziv, kol, cijena) != SUCCESS_FUNC) {
                    fclose(file);
                    return MEM_ALLOC_ERROR;
                }
            }
        }
    }

    fclose(file);
    return ima_datum ? SUCCESS_FUNC : EMPTY_FILE_ERROR;
}

int free_mem(Racun* head) {
    for (Racun* racun = head->next; racun; ) {
        Racun* next_racun = racun->next;
        for (Artikl* artikl = racun->artikli.next; artikl; ) {
            Artikl* next_artikl = artikl->next;
            free(artikl);
            artikl = next_artikl;
        }
        free(racun);
        racun = next_racun;
    }

    return SUCCESS_FUNC;
}