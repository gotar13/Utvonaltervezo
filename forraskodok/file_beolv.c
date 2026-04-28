//
// Created by Gothar Gergo on 11/7/2025.
//
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "debugmalloc.h"
#include "file_beolv.h"

/**
 * definalunk file elresi utjat a forditasi kornyezet alapjan alapjan
 */
#if defined(_WIN32)
    // Windows specifius kod
    #define TERKEP_UTVONAL "../terkep.txt"
#elif defined(__linux__)
    // Linux specifikus
    #define TERKEP_UTVONAL "terkep.txt"
#elif defined(__APPLE__)
    //macOS specifikus
    #define TERKEP_UTVONAL "../terkep.txt"
#endif

/**
 * Inicializalja (lenullazza) a varos listat,
 * hogy biztonsagos, ures allapotbol induljon.
 */
void varosSpec_Init(Varos_Spec *varos_spec) {
    varos_spec->tomb = NULL;
    varos_spec->darab = 0;
    varos_spec->kapacitas = 0;
}

/**
 * Inicializalja (lenullazza) az utak listat.
 */
void utakSpec_Init(Utak_Spec *utak_spec) {
    utak_spec->tomb = NULL;
    utak_spec->darab = 0;
    utak_spec->kapacitas = 0;
}

/**
 * Keres egy varost nev es iranyitoszam alapjan a listaban.
 * Visszateresi ertek:
 * - 0, ha nem talalta meg
 * - A varos ID-ja, ha megtalalta
 */
static int varos_Keres(Varos_Spec const *varos_spec, char const *nev, int const irsz) {
    if (varos_spec->darab==0) {
        return -1;
    }
    else {
        // Vegigmegyunk a tomb elejetol (0) a vegeig (darab - 1)
        for (int i = 0; i < varos_spec->darab; i++) {
            if (strcmp(nev, varos_spec->tomb[i].varosNev)==0 &&
                irsz == varos_spec->tomb[i].iranyitoSzam) {
                // visszaadjuk a hozza tartozo ID-t.
                return varos_spec->tomb[i].ID;
                }
        }
    }
    // Ha a ciklus vegigfutott es nem talaltuk meg, 0-t adunk vissza
    return -1;
}

/**
 * Hozzaad egy uj varost a listahoz (a realloc es malloc logikaval).
 * Visszaadja az uj varosnak generalt ID-t.
 */
static int varos_Hozzaad(Varos_Spec *varos_spec, char const *nev, int const iranyitoSzam) {
    // --- 1. Realloc logika (a "kulso" tomb novelese) ---
    // Ha a 'darab' elerte a 'kapacitas'-t, nincs tobb hely
    if (varos_spec->darab == varos_spec->kapacitas) {
        // Kezdetben 4 helyet foglalunk, utana mindig duplazunk
        int const ujKapacitas = (varos_spec->kapacitas == 0) ? 4 : varos_spec->kapacitas * 2;

        Varosok *tempTomb = (Varosok*)realloc(varos_spec->tomb, ujKapacitas * sizeof(Varosok));

        if (tempTomb == NULL) {
            perror("Sikertelen realloc (varos_Hozzaad)");
            exit(1); // Vegzetes hiba, nincs tobb memoria
        }
        
        // Ha sikerult, frissitjuk az eredeti pointert
        varos_spec->tomb = tempTomb;
        varos_spec->kapacitas = ujKapacitas;
    }

    // --- 2. Hozzaadas ---
    // Az uj elem indexe mindig az aktualis darabszam
    int const ujIndex = varos_spec->darab;

    // Adatok beallitasa a structban
    varos_spec->tomb[ujIndex].ID = ujIndex;
    varos_spec->tomb[ujIndex].iranyitoSzam = iranyitoSzam;

    // --- 3. Malloc logika (a "belso" nev foglalas) ---
    // Pontosan annyi helyet foglalunk, amennyi a nevnek kell (+1 a lezaro '\0')
    varos_spec->tomb[ujIndex].varosNev = (char*)malloc((strlen(nev) + 1) * sizeof(char));
    if (varos_spec->tomb[ujIndex].varosNev == NULL) {
        perror("Sikertelen malloc (varos_Hozzaad:nev)");
        exit(1);
    }
    // Adat atmasolasa az ideiglenes 'nev' bufferbol a vegleges helyre
    strcpy(varos_spec->tomb[ujIndex].varosNev, nev);

    varos_spec->darab++; // Noveljuk a tenyleges darabszamot
    
    return ujIndex; // Visszaadjuk az uj ID-t
}

/**
 * Hozzaad egy uj utat a listahoz.
 */
static void utak_Hozzaad(Utak_Spec *utakSpec, int const id1, int const id2, double const atlSebesseg, double const tavolsag) {
    // --- 1. Realloc logika ---
    if (utakSpec->darab == utakSpec->kapacitas) {
        int const ujKapacitas = (utakSpec->kapacitas == 0) ? 4 : utakSpec->kapacitas * 2;
        Utak *tempTomb = (Utak*)realloc(utakSpec->tomb, ujKapacitas * sizeof(Utak));
        
        //hibaellenorzes
        if (tempTomb == NULL) {
            perror("Sikertelen realloc (utak_Hozzaad)");
            exit(1);
        }
        utakSpec->tomb = tempTomb;
        utakSpec->kapacitas = ujKapacitas;
    }

    // Hozzaadas
    int const ujIndex = utakSpec->darab;
    
    utakSpec->tomb[ujIndex].varosID1 = id1;
    utakSpec->tomb[ujIndex].varosID2 = id2;
    utakSpec->tomb[ujIndex].atlSebesseg = atlSebesseg;
    utakSpec->tomb[ujIndex].tavolsag = tavolsag;

    utakSpec->darab++;
}

/**
 * Levagja a varosSpec feleslegesen lefoglalt memoriajat.
 * Ezutan: kapacitas == darab
 */
static void varosSpec_Trim(Varos_Spec *varosSpec) {
    if (varosSpec->darab == 0) {
        free(varosSpec->tomb);
        varosSpec->tomb = NULL;
        varosSpec->kapacitas = 0;
    } 
    else if (varosSpec->darab < varosSpec->kapacitas) {
        // Megprobaljuk "osszebb huzni" a tombot
        Varosok *tempTomb = (Varosok*)realloc(varosSpec->tomb, varosSpec->darab * sizeof(Varosok));

        if (tempTomb != NULL) {
            // Sikerult! Frissitjuk a pointert es a kapacitast.
            varosSpec->tomb = tempTomb;
            varosSpec->kapacitas = varosSpec->darab;
        }
    }
}

/**
 * Levagja az utakSpec feleslegesen lefoglalt memoriajat.
 */
static void utakSpec_Trim(Utak_Spec *utakSpec) {
    if (utakSpec->darab == 0) {
        free(utakSpec->tomb);
        utakSpec->tomb = NULL;
        utakSpec->kapacitas = 0;
    } 
    else {
        Utak *tempTomb = (Utak*)realloc(utakSpec->tomb, utakSpec->darab * sizeof(Utak));
        if (tempTomb != NULL) {
            utakSpec->tomb = tempTomb;
            utakSpec->kapacitas = utakSpec->darab;
        }
    }
}

/**
 * Felszabaditja a varosSpec ALTAL lefoglalt OSSZES memoriat.
 * (A belso neveket es a kulso tombot is)
 */
void varosSpec_Felszabadit(Varos_Spec const *varosSpec) {
    // Eloszor a "belso" foglalast (a neveket) szabaditjuk fel
    for (int i = 0; i < varosSpec->darab; i++) {
        free(varosSpec->tomb[i].varosNev);
    }
    // Utana a "kulso" foglalast (magat a tombot)
    free(varosSpec->tomb);
}

/**
 * Felszabaditja az utakSpec altal lefoglalt memoriat.
 * (Itt nincsenek belso pointerek, eleg a kulso tombot)
 */
void utakSpec_Felszabadit(Utak_Spec const *utakSpec) {
    free(utakSpec->tomb);
}

// Seged enum az allapotgephez
typedef enum {
    STATE_VAROS1_NEV,
    STATE_VAROS1_IRSZ,
    STATE_VAROS2_NEV,
    STATE_VAROS2_IRSZ,
    STATE_SEBESSEG,
    STATE_TAVOLSAG,
    STATE_KESZ // Sikeresen beolvastunk mindent
} OlvasasiAllapot;

/**
 * A fo feldolgozo fuggveny. Soronkent olvas es darabol.
 */
static void adatBazis_Felepit(FILE *fajlMutato, Varos_Spec *varosSpec, Utak_Spec *utakSpec) {
    char sorPuffer[256];

    while (fgets(sorPuffer, sizeof(sorPuffer), fajlMutato) != NULL) {

        sorPuffer[strcspn(sorPuffer, "\n")] = '\0';
        if (sorPuffer[0] == '\0' || sorPuffer[0] == '#') continue; //

        //Allapotgep inicializalasa
        OlvasasiAllapot allapot = STATE_VAROS1_NEV;

        // Ideiglenes tarolok az adatoknak
        char *v1Nev = NULL;
        char *v2Nev = NULL;
        int v1Irsz = 0, v2Irsz = 0;
        int seb = 0, tav = 0;

        // Elso token
        char *token = strtok(sorPuffer, ",");

        //amig van token es nem hibas a sor
        while (token != NULL) {
            switch (allapot) {
                case STATE_VAROS1_NEV:
                    v1Nev = token;
                    allapot = STATE_VAROS1_IRSZ; // Ugras a kovetkezo allapotra
                    break;

                case STATE_VAROS1_IRSZ:
                    v1Irsz = atoi(token);
                    allapot = STATE_VAROS2_NEV;
                    break;

                case STATE_VAROS2_NEV:
                    v2Nev = token;
                    allapot = STATE_VAROS2_IRSZ;
                    break;

                case STATE_VAROS2_IRSZ:
                    v2Irsz = atoi(token);
                    allapot = STATE_SEBESSEG;
                    break;

                case STATE_SEBESSEG:
                    seb = atoi(token);
                    allapot = STATE_TAVOLSAG;
                    break;

                case STATE_TAVOLSAG:
                    tav = atoi(token);
                    allapot = STATE_KESZ; // Minden adat megvan
                    break;

                case STATE_KESZ:
                    // ha meg jonne adat a sor vegen, azt mar figyelmen kivul hagyjuk
                    break;
            }
            // Kovetkezo token kirese
            token = strtok(NULL, ",");
        }

        // csak akkor dolgozzuk fel, ha eljutottunk a KESZ allapotig
        if (allapot == STATE_KESZ) {
            int varos1Id = varos_Keres(varosSpec, v1Nev, v1Irsz);
            int varos2Id = varos_Keres(varosSpec, v2Nev, v2Irsz);

            if (varos1Id == -1) {
                varos1Id = varos_Hozzaad(varosSpec, v1Nev, v1Irsz);
            }
            if (varos2Id == -1) {
                varos2Id = varos_Hozzaad(varosSpec, v2Nev, v2Irsz);
            }

            utak_Hozzaad(utakSpec, varos1Id, varos2Id, seb, tav);
        }
    }
}

//felel a fajl megnyitasaert es bezarasaert.
void file_Beolvas(Varos_Spec *varosSpec, Utak_Spec *utakSpec) {
    // Ellenorizzuk a fajl megnyitasat
    FILE *fajlMutato = fopen(TERKEP_UTVONAL, "r");
    if (fajlMutato == NULL) {
        perror("A 'terkep.txt' fajl megnyitasa sikertelen");
        return; 
    }
    
    // Atadjuk a munkat a feldolgozonak
    adatBazis_Felepit(fajlMutato, varosSpec, utakSpec);

    fclose(fajlMutato);

    // A beolvasas vegeztel levagjuk a felesleges memoriat
    varosSpec_Trim(varosSpec);
    utakSpec_Trim(utakSpec);


}