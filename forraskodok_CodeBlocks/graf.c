//
// Created by Gothar Gergo on 11/24/2025.
//
#include "graf.h"
#include "debugmalloc.h"

//visszafele olvassuk a szulok tombjet
void utvonal_kiir(int szulo[], int jelenlegi, Varos_Spec const *varosok) {
    // Ha a jelenlegi varosnak nincs szuloje (-1), akkor o a START
    if (szulo[jelenlegi] == -1) {
        printf("%s", varosok->tomb[jelenlegi].varosNev);
        return;
    }

    // Előbb Irjuk ki az elozoeket (a szulot)
    utvonal_kiir(szulo, szulo[jelenlegi], varosok);

    // Majd írjuk ki a jelenlegit
    printf(" -> %s", varosok->tomb[jelenlegi].varosNev);
}

double dijkstra(double **szomszedsagi, int meret, int kezdIndex, int celIndex, Varos_Spec *varosok)
{
    double tavolsag[meret];
    bool latogatott[meret];
    int szulo[meret]; // Ez tarolja az utvonalat!

    double ossz_suly = 0;
    for (int i = 0; i < meret; i++) {
        for (int j = 0; j < meret; j++) {
            ossz_suly += szomszedsagi[i][j];
        }
    }
    // A vegtelen legyen nagyobb, mint az osszes ut osszege
    double VEGTELEN = ossz_suly + 1.0;

    // Inicializalás
    for (int i = 0; i < meret; i++) {
        tavolsag[i] = VEGTELEN;
        latogatott[i] = false;
        szulo[i] = -1; // -1 jelzi, hogy nincs szuloje (meg)
    }

    tavolsag[kezdIndex] = 0;

    for (int szamolo= 0; szamolo < meret - 1; szamolo++) {
        //Legkozelebbi csomopont kivalasztasa
        int u = -1;
        double min_tav = VEGTELEN;

        for (int j = 0; j < meret; j++) {
            if (!latogatott[j] && tavolsag[j] < min_tav) {
                min_tav = tavolsag[j];
                u = j;
            }
        }

        if (u == -1 || u == celIndex){
            break; // Celba ertunk vagy nincs ut
        }
        latogatott[u] = true;

        // Szomszedok frissitese
        for (int v = 0; v < meret; v++) {
            // Ha van el, meg nem voltunk ott, és rovidebb erre az ut
            if (szomszedsagi[u][v] != 0 && !latogatott[v] && tavolsag[u] + szomszedsagi[u][v] < tavolsag[v]) {
                tavolsag[v] = tavolsag[u] + szomszedsagi[u][v];
                szulo[v] = u; // v-be u-bol jottunk
                }
        }
    }

    // KIIRAS
    if (tavolsag[celIndex] != VEGTELEN) {
        printf("\nUTVONAL: ");
        utvonal_kiir(szulo, celIndex, varosok);
        return tavolsag[celIndex];
    }
    return -1;
}

double BFS(double **szomszedsagi, int meret, int kezdIndex, int celIndex, Varos_Spec *varosok)
{
    int tavolsag[meret]; // Hany varos (lepes) a tavolsag
    int szulo[meret];    // Utvonal tarolasa
    bool latogatott[meret];

    int sor[meret];
    int eleje = 0; // Honnan veszunk ki
    int vege = 0;  // Hova rakunk be

    // Inicializálás
    for (int i = 0; i < meret; i++) {
        tavolsag[i] = -1; // -1 jelzi, hogy még nem értük el
        latogatott[i] = false;
        szulo[i] = -1;
    }

    latogatott[kezdIndex] = true;
    tavolsag[kezdIndex] = 0;
    sor[vege++] = kezdIndex; // Berakjuk a sorba

    while (eleje < vege) { // Amig a sor nem ures
        int u = sor[eleje++]; // Kiveszunk a sor elejerol

        if (u == celIndex) {
            printf("\nUTVONAL: ");
            utvonal_kiir(szulo, celIndex, varosok);
            return tavolsag[u]; // Megtalaltuk, visszaadjuk a lepesszamot
        }

        // Szomszédok vizsgálata
        for (int v = 0; v < meret; v++) {
            // Ha van el (nem 0), es meg nem voltunk ott
            if (szomszedsagi[u][v] != 0 && !latogatott[v]) {
                latogatott[v] = true;
                tavolsag[v] = tavolsag[u] + 1; // A tav eggyel no
                szulo[v] = u;                  // v-be u-bol jottunk
                sor[vege++] = v;               // Berakjuk a sor vegere
            }
        }
    }
    return -1;
}

static double **szomszedsagi_km(Utak_Spec const *utak, double **matrix)
{
    int honnan, hova;
    for (int i = 0; i < utak->darab; i++) {
        honnan = utak->tomb[i].varosID1;
        hova = utak->tomb[i].varosID2;
        matrix[honnan][hova] = utak->tomb[i].tavolsag;
    }
    return matrix;
}

static double **szomszedsagi_h(Utak_Spec const *utak, double **matrix)
{
    int honnan, hova;
    double ido_s;
    for (int i = 0; i < utak->darab; i++) {
        honnan = utak->tomb[i].varosID1;
        hova = utak->tomb[i].varosID2;
        ido_s = (utak->tomb[i].tavolsag/utak->tomb[i].atlSebesseg);
        matrix[honnan][hova] = ido_s;
    }
    return matrix;
}

static double **szomszedsagi_min_varos(Utak_Spec const *utak, double **matrix)
{
    int honnan, hova;
    for (int i = 0; i < utak->darab; i++) {
        honnan = utak->tomb[i].varosID1;
        hova = utak->tomb[i].varosID2;
        matrix[honnan][hova] = 1;
    }
    return matrix;
}

static void szomszedsagi_ures(int const sorok, double ***matrix)
{
    *matrix = (double**)malloc(sorok * sizeof(double*));
    if ((*matrix) == NULL) {
        perror("Memoriahiba (szomszedsagi_ures -> oszlop)");
        exit(0);
    }
    for (int i = 0; i < sorok; i++) {
        (*matrix)[i] = (double*)calloc(sorok , sizeof(double));

        if ((*matrix)[i] == NULL) {
            perror("Memoriahiba (szomszedsagi_ures -> sor)");
            exit(0);
        }
    }
}


double **graf_felepit(Utak_Spec const *utak, Varos_Spec const *varosokspec, enum state const s)
{
    int sorok = varosokspec->darab;
    double **szomszedsagi = NULL;
    szomszedsagi_ures(sorok, &szomszedsagi);
    switch (s)
    {
        case TAV:
            szomszedsagi = szomszedsagi_km(utak, szomszedsagi);
            break;
        case IDO:
            szomszedsagi = szomszedsagi_h(utak, szomszedsagi);
            break;
        case LEGKVAROS:
            szomszedsagi = szomszedsagi_min_varos(utak, szomszedsagi);
            break;
        default: szomszedsagi = szomszedsagi_km(utak, szomszedsagi);
    }

    /* Kiirja a szomszedsagi matrix tartalmat DEBUG **/
    // for (int i = 0; i < sorok; i++) {
    //     for (int j=0; j<sorok;j++)
    //     {
    //         printf("%g", szomszedsagi[i][j]);
    //         printf(" ");
    //     }
    //     printf("\n");
    // }

    return szomszedsagi;
}

void graf_felszabadit(double **graf, int const n)
{
    for (int i=0;i<n;i++)
    {
        free(graf[i]);
    }
    free(graf);
}