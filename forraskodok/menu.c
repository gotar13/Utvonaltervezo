//
// Created by Gothar Gergo on 11/24/2025.
//
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "file_beolv.h"
#include "graf.h"

#define ANSI_RESET     "\x1B[0m"
#define ANSI_BOLD      "\x1B[1m"

// Segedfuggveny: kisbetusse alakit egy stringet egy pufferbe, hogy ossze tudjuk hasonlitani
static void kisbetu(char *szoveg) {
    for(int i=0; szoveg[i]; i++) szoveg[i] = tolower((unsigned char)szoveg[i]);
}

static int varos_valaszt(Varos_Spec *varosok, char const *kerdes) {
    char bemenet[100], bemenet_kis[100], varos_kis[100];

    int talalatok[varosok->darab];
    int db;

    while (1) {
        printf("\n%s ", kerdes);

        // A %[^\n] beolvassa a teljes sort a szokozokkel egyutt az enterig.
        if (scanf(" %[^\n]", bemenet) != 1) continue;

        // Bemenet kisbetusitese
        strcpy(bemenet_kis, bemenet);
        kisbetu(bemenet_kis);

        db = 0;
        // Kereses
        for (int i = 0; i < varosok->darab; i++) {
            strcpy(varos_kis, varosok->tomb[i].varosNev);
            kisbetu(varos_kis);

            if (strstr(varos_kis, bemenet_kis) != NULL) {
                talalatok[db++] = i;
            }
        }

        // Kiertekeles
        if (db == 0) {
            printf("\nNincs talalat!\n");
        }
        else if (db == 1) {
            printf("\nElfogadva: " ANSI_BOLD "%s\n" ANSI_RESET, varosok->tomb[talalatok[0]].varosNev);
            return varosok->tomb[talalatok[0]].ID;
        }
        else {
            printf("\nTobb talalat:\n");
            for (int i = 0; i < db; i++) {
                // Megnezzuk, hogy ennek a varosnak a neve szerepel-e maskor is a talalatok kozott
                int azonos_nev_szamlalo = 0;
                for (int j = 0; j < db; j++) {
                    if (strcmp(varosok->tomb[talalatok[i]].varosNev, varosok->tomb[talalatok[j]].varosNev) == 0) {
                        azonos_nev_szamlalo++;
                    }
                }

                // Kiirjuk a sorszamot es a nevet
                printf(" %d. %s", i+1, varosok->tomb[talalatok[i]].varosNev);

                // Ha tobb mint 1 ilyen nevu van a listaban, akkor kiirjuk az iranyitoszamot is
                if (azonos_nev_szamlalo > 1) {
                    printf(" (Irsz: %d)", varosok->tomb[talalatok[i]].iranyitoSzam);
                }

                printf("\n");
            }
            int valasz;
            printf("\nValassz (1-%d): ", db);
            if (scanf("%d", &valasz) == 1 && valasz > 0 && valasz <= db) {
                return varosok->tomb[talalatok[valasz-1]].ID;
            }
            printf("\nHibas valasztas.\n");
        }
    }
}

static enum state kereses_mod(void)
{
    int s;
    printf("Valasszon utvonaltervezesi modot:\n");
    printf(" 1. Legrovidebb ut (km)\n");
    printf(" 2. Leggyorsabb ut (ido)\n");
    printf(" 3. Legkevesebb varost erinto ut\n");
    while (1)
    {
        printf("\nValassz (1-3): ");
        if (scanf("%d", &s) == 1 && s > 0 && s < 4)
        {
            switch (s)
            {
                case 1: return TAV;
                case 2: return IDO;
                case 3: return LEGKVAROS;
            }
        }
        printf("Hibas valasztas!\n");

        while (getchar() != '\n');
    }
}

void utvonal_tervezes_indit(Varos_Spec *varosok, int *start_id, int *cel_id, enum state *mod) {
    *start_id = varos_valaszt(varosok, "Honnan indulsz? ");
    *cel_id = varos_valaszt(varosok, "Mi az uti cel? ");

    printf("\nTervezes inditasa...\n\n");

    *mod = kereses_mod();
}