#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#include <limits.h>

typedef struct Cvor Cvor;
typedef struct ListaSusjeda ListaSusjeda;
typedef struct Graf Graf;
typedef struct KonfiguracijaMape KonfiguracijaMape;

struct Cvor{
    int indeks;
    int tezina;
    Cvor* sljedeci;
};

struct ListaSusjeda{
    Cvor* prvi;
};

struct Graf{
    int brojCvorova;
    float gustina;
    char ime[128];
    ListaSusjeda* susjedi;
};

struct KonfiguracijaMape{
    char ime[128];
    int brojCvorova;
    float gustina;
};

int najboljiPoredak[20];
int minimalnaUkupnaUdaljenost = INT_MAX;


Cvor* kreirajCvor(int i, int t){
    Cvor* c = (Cvor*)malloc(sizeof(Cvor));

    if(c == NULL){
        printf("Neuspjesno alociranje memorije za kreiranje cvora!\n");
        exit(1);
    }

    c->indeks = i;
    c->tezina = t;
    c->sljedeci = NULL;

    return c;
}

void dodajNaPocetak(Cvor** head, Cvor* c){
    c->sljedeci = *head;
    *head = c;
}

void dodajNaKraj(Cvor** head, Cvor* c){
    if(*head == NULL){
        *head = c;
    }else{
        Cvor* temp = *head;

        while(temp->sljedeci != NULL){
            temp = temp->sljedeci;
        }

        temp->sljedeci = c;
    }
}

void zamijeni(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void brisanjeListe(Cvor* c){
    Cvor* temp;
    while(c != NULL){
        temp = c;
        c = c->sljedeci;
        free(temp);
    }
}

int trazenjeIndeksa(Cvor* c, int n){
    while(c != NULL){
        if(c->indeks == n)
            return 1;
        c = c->sljedeci;
    }
    return 0;
}

Graf* kreirajGraf(char ime[128], int brojCvorova, float gustina){
    Graf* g = (Graf*)malloc(sizeof(Graf));

    if(g == NULL){
        printf("Neuspjesno alociranje memorije za kreiranje grafa!\n");
        exit(1);
    }

    strcpy(g->ime, ime);
    g->brojCvorova = brojCvorova;
    g->gustina = gustina;

    g->susjedi = (ListaSusjeda*)malloc(sizeof(ListaSusjeda) * brojCvorova);
    for(int i = 0; i < brojCvorova; i++){
        g->susjedi[i].prvi = NULL;
    }

    return g;
}

void generisiGrane(Graf* g, int seed){
    int n = g->brojCvorova;
    if(n<2) return;

    srand(seed);

    long long maxBrGrana = ((long long)n * (n-1)) / 2;
    long long BrGrana = (long long)round(maxBrGrana * g->gustina);

    int trenutnoGrana = 0;
    int pregledaniParovi = 0;

    for(int u = 0; u < n; u++) {
        for(int v = u + 1; v < n; v++) {
            long long preostaloMjesta = maxBrGrana - pregledaniParovi;
            long long preostaloGrana = BrGrana - trenutnoGrana;

            if (preostaloGrana <= 0) break;

            if (rand() % preostaloMjesta < preostaloGrana) {
                int tezina = (rand() % 100) + 1;

                dodajNaPocetak(&(g->susjedi[u].prvi), kreirajCvor(v, tezina));
                dodajNaPocetak(&(g->susjedi[v].prvi), kreirajCvor(u, tezina));

                trenutnoGrana++;
            }
            pregledaniParovi++;
        }
    }
}

void brisanjeGrafa(Graf* g){
    if (g == NULL) return;

    for(int i = 0; i < g->brojCvorova; i++){
        brisanjeListe(g->susjedi[i].prvi);
    }
    free(g->susjedi);
    free(g);
}

int najmanjeUdaljenCvor(int oznacen[], int udaljenost[], int n){
    int trazeni = -1;
    int najmanjaUdaljenost = INT_MAX;

    for(int i = 0; i < n; i++)
        if(oznacen[i] == 0 && najmanjaUdaljenost > udaljenost[i]){
            trazeni = i;
            najmanjaUdaljenost = udaljenost[i];
        }

    return trazeni;
}

int najkraciPutDijkstra(Graf* g, int u, int v, int ispis, int* rekonstruisanPut, int* duzinaPuta){
    int oznacen[g->brojCvorova];
    int udaljenost[g->brojCvorova];
    int put[g->brojCvorova];

    for(int i=0; i<g->brojCvorova; i++){
        udaljenost[i] = INT_MAX;
        oznacen[i] = 0;
        put[i] = -1;
    }
    udaljenost[v] = 0;

    for(int i=0; i<g->brojCvorova; i++){
        int c = najmanjeUdaljenCvor(oznacen, udaljenost, g->brojCvorova);

        if (c == -1) break;

        oznacen[c] = 1;

        Cvor *susjed = g->susjedi[c].prvi;
        while(susjed != NULL){
            if(oznacen[susjed->indeks] == 0 && udaljenost[c] != INT_MAX && udaljenost[susjed->indeks] > udaljenost[c] + (susjed->tezina))
            {
                udaljenost[susjed->indeks] = udaljenost[c] + (susjed->tezina);
                put[susjed->indeks] = c;
            }
            susjed = susjed->sljedeci;
        }
    }

    if (udaljenost[u] == INT_MAX) {
        if (ispis) {
            printf("Put izmedju %d i %d ne postoji!\n", u, v);
        }
        if (duzinaPuta) *duzinaPuta = 0;
        return INT_MAX;
    }

    int privremeni[g->brojCvorova];
    int brojac = 0;
    int t = u;
    while(t != -1) {
        privremeni[brojac++] = t;
        t = put[t];
    }

    if (rekonstruisanPut && duzinaPuta) {
        *duzinaPuta = brojac;
        for (int i = 0; i < brojac; i++) {
            rekonstruisanPut[i] = privremeni[i];
        }
    }

    if (ispis) {
        printf("%d", privremeni[0]);
        for (int i = 1; i < brojac; i++) {
            printf(" -> %d", privremeni[i]);
        }
        printf(" (Duzina dionice: %d)\n", udaljenost[u]);
    }

    return udaljenost[u];
}

void permutujMedjulokacije(Graf* g, int* medju, int l, int r, int start, int kraj) {
    int trenutnaUdaljenost = 0;
    int trenutniCvor = start;
    int moguceProci = 1;

    for (int i = 0; i < l; i++) {
        int d = najkraciPutDijkstra(g, trenutniCvor, medju[i], 0, NULL, NULL);
        if (d == INT_MAX) {
            moguceProci = 0;
            break;
        }
        trenutnaUdaljenost += d;
        trenutniCvor = medju[i];
    }

    if (!moguceProci || trenutnaUdaljenost >= minimalnaUkupnaUdaljenost) {
        return;
    }

    if (l == r) {
        int dzadnji = najkraciPutDijkstra(g, trenutniCvor, medju[r], 0, NULL, NULL);
        if (dzadnji != INT_MAX) {
            trenutnaUdaljenost += dzadnji;
            trenutniCvor = medju[r];

            int dKraj = najkraciPutDijkstra(g, trenutniCvor, kraj, 0, NULL, NULL);
            if (dKraj != INT_MAX) {
                trenutnaUdaljenost += dKraj;
                if (trenutnaUdaljenost < minimalnaUkupnaUdaljenost) {
                    minimalnaUkupnaUdaljenost = trenutnaUdaljenost;
                    for (int i = 0; i <= r; i++) {
                        najboljiPoredak[i] = medju[i];
                    }
                }
            }
        }
    } else {
        for (int i = l; i <= r; i++) {
            zamijeni(&medju[l], &medju[i]);
            permutujMedjulokacije(g, medju, l + 1, r, start, kraj);
            zamijeni(&medju[l], &medju[i]);
        }
    }
}

void izvrsiAutomatskoMjerenje(Graf* g) {
    printf("\n=======================================\n");
    printf("POKRETANJE MJERENJA VREMENA ZA MAPU: %s\n", g->ime);
    printf("=======================================\n");

    srand(time(NULL));

    double vremenaDirektan[5];
    double vremenaMedju[5];

    for (int i = 0; i < 5; i++) {
        int start = rand() % g->brojCvorova;
        int kraj = rand() % g->brojCvorova;

        clock_t pocetakT = clock();
        najkraciPutDijkstra(g, start, kraj, 0, NULL, NULL);
        clock_t krajT = clock();
        vremenaDirektan[i] = ((double)(krajT - pocetakT)) / CLOCKS_PER_SEC * 1000.0;

        int medju[3];
        for (int j = 0; j < 3; j++) {
            medju[j] = rand() % g->brojCvorova;
        }

        minimalnaUkupnaUdaljenost = INT_MAX;
        pocetakT = clock();
        permutujMedjulokacije(g, medju, 0, 2, start, kraj);
        krajT = clock();
        vremenaMedju[i] = ((double)(krajT - pocetakT)) / CLOCKS_PER_SEC * 1000.0;
    }

    printf("\nREZULTATI MJERENJA (u milisekundama):\n");
    printf("---------------------------------------\n");
    printf("Mjerenje | Direktan put (Dijkstra) | Sa 3 medjulokacije (Permutacije)\n");
    printf("---------------------------------------\n");
    double sumaDirektan = 0, sumaMedju = 0;
    for (int i = 0; i < 5; i++) {
        printf(" #%d   | %12.3f ms | %20.3f ms\n", i + 1, vremenaDirektan[i], vremenaMedju[i]);
        sumaDirektan += vremenaDirektan[i];
        sumaMedju += vremenaMedju[i];
    }
    printf("---------------------------------------\n");
    printf("Prosjek | %12.3f ms | %20.3f ms\n", sumaDirektan / 5.0, sumaMedju / 5.0);
    printf("=======================================\n");
}

void izvrsiRucnuPretragu(Graf* g) {
    int pocetni, krajnji;
    printf("\n--- AKTUELNA MAPA: %s (%d cvorova) ---\n", g->ime, g->brojCvorova);
    printf("Unesite pocetnu lokaciju (0 - %d): ", g->brojCvorova - 1);
    scanf("%d", &pocetni);
    printf("Unesite krajnju lokaciju (0 - %d): ", g->brojCvorova - 1);
    scanf("%d", &krajnji);

    if (pocetni < 0 || pocetni >= g->brojCvorova || krajnji < 0 || krajnji >= g->brojCvorova) {
        printf("\nGreska: Unijeli ste nepostojece cvorove na ovoj mapi!\n");
        return;
    }

    int brojMedju;
    printf("Koliko medjulokacija zelite da obidjete? (0 za direktan put): ");
    scanf("%d", &brojMedju);

    if (brojMedju == 0) {
        printf("\nRezultat pretrage najkraceg puta:\n");
        int rez = najkraciPutDijkstra(g, pocetni, krajnji, 1, NULL, NULL);
        if (rez == INT_MAX) {
            printf("OBAVJESTENJE: Put ne postoji!\n");
        } else {
            printf("Ukupna udaljenost: %d\n", rez);
        }
    }
    else if (brojMedju > 0 && brojMedju <= 5) {
        int medjulokacije[5];
        int validanUnos = 1;

        for (int i = 0; i < brojMedju; i++) {
            printf("Unesite %d. medjulokaciju: ", i + 1);
            scanf("%d", &medjulokacije[i]);
            if (medjulokacije[i] < 0 || medjulokacije[i] >= g->brojCvorova) {
                validanUnos = 0;
            }
        }

        if (!validanUnos) {
            printf("GRESKA: Jedna ili vise medjulokacija ne postoje!\n");
        } else {
            minimalnaUkupnaUdaljenost = INT_MAX;
            permutujMedjulokacije(g, medjulokacije, 0, brojMedju - 1, pocetni, krajnji);

            if (minimalnaUkupnaUdaljenost == INT_MAX) {
                printf("OBAVJESTENJE: Nemoguca ruta!\n");
            } else {
                printf("\n=======================================\n");
                printf("Ukupna duzina kompletnog puta: %d\n", minimalnaUkupnaUdaljenost);
                printf("Optimalni redoslijed obilaska: %d", pocetni);
                for(int i = 0; i < brojMedju; i++) {
                    printf(" -> [%d]", najboljiPoredak[i]);
                }
                printf(" -> %d\n", krajnji);
                printf("=======================================\n");

                printf("\nKOMPLETAN PUT SA SVIM PRELAZNIM CVOROVIMA:\n");

                int* dionicaPut = (int*)malloc(sizeof(int) * g->brojCvorova);
                int duzinaDionice = 0;
                int trenutniStart = pocetni;

                printf("%d", trenutniStart);

                for (int i = 0; i < brojMedju; i++) {
                    najkraciPutDijkstra(g, trenutniStart, najboljiPoredak[i], 0, dionicaPut, &duzinaDionice);
                    for (int j = 1; j < duzinaDionice; j++) {
                        printf(" -> %d", dionicaPut[j]);
                    }
                    trenutniStart = najboljiPoredak[i];
                }

                najkraciPutDijkstra(g, trenutniStart, krajnji, 0, dionicaPut, &duzinaDionice);
                for (int j = 1; j < duzinaDionice; j++) {
                    printf(" -> %d", dionicaPut[j]);
                }
                printf("\n");

                free(dionicaPut);

                printf("\nDETALJNA NAVIGACIJA PO DIJELOVIMA PUTA:\n");
                trenutniStart = pocetni;
                for (int i = 0; i < brojMedju; i++) {
                    printf("\n[Dionica: %d do usputne stanice %d]:\n", trenutniStart, najboljiPoredak[i]);
                    najkraciPutDijkstra(g, trenutniStart, najboljiPoredak[i], 1, NULL, NULL);
                    trenutniStart = najboljiPoredak[i];
                }
                printf("\n[Zadnja dionica: od %d do krajnjeg cilja %d]:\n", trenutniStart, krajnji);
                najkraciPutDijkstra(g, trenutniStart, krajnji, 1, NULL, NULL);
            }
        }
    } else {
        printf("OGRANICENJE: Maksimalan broj medjulokacija je 5.\n");
    }
}

void izvrsiMjerenjeZaSveMape(KonfiguracijaMape* sveMape, int brojMapa) {
    printf("\n=======================================\n");
    printf("POKRETANJE MJERENJA ZA SVE MAPE\n");
    printf("=======================================\n");

    for (int i = 0; i < brojMapa; i++) {
        printf("\nGenerisem graf za mapu: %s...\n", sveMape[i].ime);
        Graf* privremeniGraf = kreirajGraf(sveMape[i].ime, sveMape[i].brojCvorova, sveMape[i].gustina);
        generisiGrane(privremeniGraf, i + 1);

        izvrsiAutomatskoMjerenje(privremeniGraf);

        brisanjeGrafa(privremeniGraf);
        printf("Mapa %s je uspjesno obrisana iz memorije.\n", sveMape[i].ime);
        printf("---------------------------------------\n");
    }
    printf("\n=======================================\n");
    printf("SVA MJERENJA SU USPJESNO ZAVRSENA!\n");
    printf("=======================================\n");
}

int main(){
    KonfiguracijaMape mape[9] = {
        {"Crna Gora", 566, 0.3},
        {"Bosna i Hercegovina", 784, 0.5},
        {"Srbija", 929, 0.8},

        {"Madjarska", 1037, 0.3},
        {"Grcka", 2987, 0.8},
        {"Rumunija", 4690, 0.5},

        {"Kazahstan", 6237, 0.5},
        {"Kina", 8476, 0.8},
        {"Rusija", 9911, 0.3}
    };

    printf("APLIKACIJA ZA PRONALAZENJE NAJKRACEG PUTA U GRAFU!\n");
    printf("by LUKA DJUKANOVIC\n\n");

    printf("Dobrodosli! \n\n");

    while(1){
        int izbor;
        printf("============= GLAVNI MENI =============\n");
            for(int i = 0; i < 9 ; i++){
                printf("[%d] - %s (%d cvorova, gustina %.1f)\n", i + 1, mape[i].ime, mape[i].brojCvorova, mape[i].gustina);
            }
            printf("[10] - Automatsko mjerenje vremena za sve mape\n");
            printf("[0] - Izlaz\n");
            printf("=======================================\n\n");
        printf("Vas izbor: ");
        scanf("%d", &izbor);

        if(izbor == 0)break;

        if(izbor == 10){
            izvrsiMjerenjeZaSveMape(mape, 9);
            continue;
        }

        if(izbor < 0 || izbor > 10){
            printf("Nevazeci unos! Molimo pokusajte ponovo.");
            continue;
        }

        int indeks = izbor - 1;

        printf("Ucitavanje '%s'... \n", mape[indeks].ime);
        Graf* g = kreirajGraf(mape[indeks].ime, mape[indeks].brojCvorova, mape[indeks].gustina);
        generisiGrane(g, indeks + 1);
        printf("Graf '%s' je napravljen.\n\n", mape[indeks].ime);

        printf("============= OPCIJE [%s] =============\n", mape[indeks].ime);
        printf("[1] - Pokreni mjerenje prosjecnog vremena pretrage.\n");
        printf("[2] - Pokreni pretragu puta izmedju dva grada.\n");
        printf("[0] - Glavni meni.\n");
        printf("=======================================\n\n");
        printf("Vas izbor: ");
        int izborOpcije;
        scanf("%d", &izborOpcije);

        if(izborOpcije == 1){
            izvrsiAutomatskoMjerenje(g);
        } else if(izborOpcije == 2){
            izvrsiRucnuPretragu(g);
        }

        brisanjeGrafa(g);
        printf("\n---------------------------------------\n");
        printf("Memorija oslobodjena. Povratak na glavni meni...\n");
    }

    printf("\nKraj sesije. Hvala na koristenju!\n");
    return 0;
}
