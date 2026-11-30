#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define mLine 256
#define mName 100
#define Dlen 12

//artikal
typedef struct artikl
{
    char naziv[mName];
    int kolicina;
    double cijena;
    struct artikl *next;
} artikl;

//racun
typedef struct racun
{
    char datum[Dlen];
    artikl *artikli;
    struct racun *next;
} racun;

//kreiranje racuna
racun* kreirajRacun(const char* datum) {
    racun* r = (racun*)malloc(sizeof(racun));
    if (!r) return NULL;
    strncpy(r->datum, datum, Dlen - 1);
    r->datum[Dlen - 1] = '\0';
    r->artikli = NULL;
    r->next = NULL;
    return r;
}
//kreiranje artikla
artikl* kreirajArtikl(const char* naziv, int kolicina, double cijena) {
    artikl* a = (artikl*)malloc(sizeof(artikl));
    if (!a) return NULL;
    strncpy(a->naziv, naziv, mName - 1);
    a->naziv[mName - 1] = '\0';
    a->kolicina = kolicina;
    a->cijena = cijena;
    a->next = NULL;
    return a;
}
//sortiranje racuna po datumu YYYY-MM-DD
void dodajRacunSort(racun** head, racun* novi) {
    if (*head == NULL || strcmp(novi->datum, (*head)->datum) < 0) {
        novi->next = *head;
        *head = novi;
        return;
    }

    racun* current = *head;
    while (current->next != NULL && strcmp(novi->datum, current->next->datum) > 0) {
        current = current->next;
    }
    novi->next = current->next;
    current->next = novi;
}
//sortiranje artikala po nazivu
void dodajArtiklSort(artikl** head, artikl* novi) {
    if (*head == NULL || strcmp(novi->naziv, (*head)->naziv) < 0) {
        novi->next = *head;
        *head = novi;
        return;
    }

    artikl* current = *head;
    while (current->next != NULL && strcmp(novi->naziv, current->next->naziv) > 0) {
        current = current->next;
    }
    novi->next = current->next;
    current->next = novi;
}
//ucitavanje pojedinacnog racuna iz datoteke
racun* loadPojedRacun(const char* filename){
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Upozorenje: Ne mogu otvoriti datoteku %s\n", filename);
        return NULL;    
    }

    char line[mLine];
    char datum[Dlen];

    if (!fgets(line, mLine, file)) {
        fclose(file);
        return NULL;
    }
    line[strcspn(line, "\r\n")] = 0;
    strncpy(datum, line, Dlen - 1);
    datum[Dlen - 1] = '\0';

    racun* noviRacun = kreirajRacun(datum);
    if (!noviRacun) {
        fclose(file);
        return NULL;
    }

    while (fgets(line, mLine, file))
    {
        if (strlen(line) <= 1) continue;

        char naziv[mName];
        int kolicina;
        double cijena;

        /*Varijacija bez razmaka
        if (sscanf(line, "%s %d %lf", naziv, &kolicina, &cijena) != 3) {
            continue;
        }

        artikl* noviArtikl = kreirajArtikl(naziv, kolicina, cijena);
        if (!noviArtikl) {
            fclose(file);
            return NULL;
        }

        dodajArtiklSort(&noviRacun->artikli, noviArtikl);
        akosan ja ovo mora pisat da skuzin da nece radit dobro onda neka i Vi citajte*/
        //ovo je rjesenje da cita sve znakove do prvog zareza (napisano uz pinkicu pomoci umjetne inteligencije)
        if (sscanf(line, " %99[^,], %d, %lf", naziv, &kolicina, &cijena) == 3) {
            artikl* noviArtikl = kreirajArtikl(naziv, kolicina, cijena);
            if (noviArtikl) {
                dodajArtiklSort(&noviRacun->artikli, noviArtikl);
            }
        }
        
    }

    fclose(file);
    return noviRacun;
}

//ucitavanje svih racuna iz datoteke
racun* loadRacuni(const char* filename){
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Greska: Ne mogu otvoriti datoteku %s\n", filename);
        return NULL;
    }

    racun* head = NULL;
    char racunName[mName];

    while (fscanf(file, "%99s", racunName) == 1)
    {
        racun* noviRacun = loadPojedRacun(racunName);
        if (noviRacun) {
            dodajRacunSort(&head, noviRacun);
        }
    }
    

    fclose(file);
    return head;
}

//postorsnja na artikl u odredenom vremenskom periodu
void potrosnja(racun* head, const char* trazeniArtikl, const char* datumOd, const char* datumDo) {
    int ukupnaKolicina = 0;
    double ukupnoPotroseno = 0.0;

    racun* currRacun = head;
    while (currRacun != NULL) {
        if (strcmp(currRacun->datum, datumDo) > 0) {
            break;
        }

        if (strcmp(currRacun->datum, datumOd) >= 0) {
            artikl* currArtikl = currRacun->artikli;
            while (currArtikl != NULL) {
                int cmp = strcmp(currArtikl->naziv, trazeniArtikl);
                if (cmp == 0) {
                    ukupnaKolicina += currArtikl->kolicina;
                    ukupnoPotroseno += currArtikl->kolicina * currArtikl->cijena;
                } else if (cmp > 0) {
                    break;
                }
                currArtikl = currArtikl->next;
            }
        }
        currRacun = currRacun->next;
    }

    printf("\nRezultat za artikl '%s' (%s do %s):\n", trazeniArtikl, datumOd, datumDo);
    printf("Ukupno kupljena kolicina: %d\n", ukupnaKolicina);
    printf("Ukupno potroseno novaca: %.2f EUR\n", ukupnoPotroseno);
}
//pogodi sta radi molimte
 void ispisiSve(racun* head) {
    racun* r = head;
    while (r != NULL) {
        printf("Racun datum: %s\n", r->datum);
        artikl* a = r->artikli;
        while (a != NULL) {
            printf("   - %-15s | kom: %-3d | cijena: %.2f\n", a->naziv, a->kolicina, a->cijena);
            a = a->next;
        }
        r = r->next;
    }
}
//nisu besplatni
void freeRacuni(racun* head) {
    racun* currentRacun = head;
    while (currentRacun != NULL) {
        artikl* currentArtikl = currentRacun->artikli;
        while (currentArtikl != NULL) {
            artikl* tempArtikl = currentArtikl;
            currentArtikl = currentArtikl->next;
            free(tempArtikl);
        }
        racun* tempRacun = currentRacun;
        currentRacun = currentRacun->next;
        free(tempRacun);
    }
}

int main() {
    racun* listaRacuna = loadRacuni("racuni.txt");
    if (!listaRacuna) {
        printf("Nema ucitanih racuna ili greska pri otvaranju datoteka.\n");
        return 1;
    }

    printf("--- UCITANI I SORTIRANI RACUNI ---\n");
    ispisiSve(listaRacuna);

    char trazeniArtikl[mName];
    char datumOd[Dlen];
    char datumDo[Dlen];

    printf("\n--- UPIT O POTROSNJI ---\n");
    printf("Unesite naziv artikla: ");
    fgets(trazeniArtikl, mName, stdin);
    trazeniArtikl[strcspn(trazeniArtikl, "\r\n")] = 0;

    printf("Unesite pocetni datum (YYYY-MM-DD): ");
    scanf("%11s", datumOd);

    printf("Unesite zavrsni datum (YYYY-MM-DD): ");
    scanf("%11s", datumDo);

    potrosnja(listaRacuna, trazeniArtikl, datumOd, datumDo);

    freeRacuni(listaRacuna);

    return 0;
}