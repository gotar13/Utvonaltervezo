//
// Created by Gothar Gergo on 11/1/2025.
//
#include <stdio.h>
#include <stdlib.h>

#include "cim.h"
#include "file_beolv.h"
#include "graf.h"
#include "menu.h"

#define ANSI_RESET     "\x1B[0m"
#define ANSI_BOLD      "\x1B[1m"

/**
 *    $$\   $$\   $$\                                            $$\   $$\
 *    $$ |  $$ |  $$ |                                           $$ |  $$ |
 *    $$ |  $$ |$$$$$$\ $$\    $$\  $$$$$$\  $$$$$$$\   $$$$$$\  $$ |$$$$$$\    $$$$$$\   $$$$$$\ $$\    $$\  $$$$$$\  $$$$$$$$\  $$$$$$\
 *    $$ |  $$ |\_$$  _|\$$\  $$  |$$  __$$\ $$  __$$\  \____$$\ $$ |\_$$  _|  $$  __$$\ $$  __$$\\$$\  $$  |$$  __$$\ \____$$  |$$  __$$\
 *    $$ |  $$ |  $$ |   \$$\$$  / $$ /  $$ |$$ |  $$ | $$$$$$$ |$$ |  $$ |    $$$$$$$$ |$$ |  \__|\$$\$$  / $$$$$$$$ |  $$$$ _/ $$ /  $$ |
 *    $$ |  $$ |  $$ |$$\ \$$$  /  $$ |  $$ |$$ |  $$ |$$  __$$ |$$ |  $$ |$$\ $$   ____|$$ |       \$$$  /  $$   ____| $$  _/   $$ |  $$ |
 *    \$$$$$$  |  \$$$$  | \$  /   \$$$$$$  |$$ |  $$ |\$$$$$$$ |$$ |  \$$$$  |\$$$$$$$\ $$ |        \$  /   \$$$$$$$\ $$$$$$$$\ \$$$$$$  |
 *     \______/    \____/   \_/     \______/ \__|  \__| \_______|\__|   \____/  \_______|\__|         \_/     \_______|\________| \______/
 */

int main(void) {
    header();
    printf("Udvozollek az utvonaltervezoben!\n\n");
    Varos_Spec varosok;
    Utak_Spec utak;

    /**
    * Nullaza a valtozokat es a tombot is NULL pointerre allitja
    */
    varosSpec_Init(&varosok);
    utakSpec_Init(&utak);

    //file beolvasasa
    file_Beolvas(&varosok, &utak);

    /**
     * Kiirjuk az osszes utat es az utak adatait DEBUG
     */
    // for (int i = 0; i < utak.darab; i++) {
    //     printf("  Ut %d: VarosID %d <-> VarosID %d (Tav: %.2f km, Seb: %.2f km/h)\n",
    //         i,
    //         utak.tomb[i].varosID1,
    //         utak.tomb[i].varosID2,
    //         utak.tomb[i].tavolsag,
    //         utak.tomb[i].atlSebesseg
    //     );
    // }
    // printf("\n\n");

    /**
    * Kiirjuk az osszes varost es iranyitoszamukat DEBUG
    */
    // for (int i = 0; i < varosok.darab; i++) {
    //     printf("%d. varos neve: %s, iranyitoszama: %d\n",
    //         varosok.tomb[i].ID,
    //         varosok.tomb[i].varosNev,
    //         varosok.tomb[i].iranyitoSzam
    //         );
    // }

    //Felhasználói Interakció (Menü)
    int startID, celID;
    enum state mod = TAV;

    utvonal_tervezes_indit(&varosok,&startID,&celID,&mod);

    double **szomszedsagi_matrix = graf_felepit(&utak, &varosok, mod);

    printf("\n");
    double eredmeny; // Segédváltozó az eredmény tárolására

    switch (mod)
    {
    case TAV:
        printf(ANSI_BOLD"LEGROVIDEBB UT: (km)\n"ANSI_RESET);
        eredmeny = dijkstra(szomszedsagi_matrix, varosok.darab, startID, celID, &varosok);

        if (eredmeny == -1) {
            printf("\n"ANSI_BOLD"Nem talalhato ut a ket varos kozott.\n"ANSI_RESET);
        } else {
            printf("\nOssz tavolsag: "ANSI_BOLD"%g km\n"ANSI_RESET, eredmeny);
        }
        break;

    case IDO:
        printf(ANSI_BOLD"LEGGYORSABB UT: (h)\n");
        eredmeny = dijkstra(szomszedsagi_matrix, varosok.darab, startID, celID, &varosok);

        // ha -1 akkor nem vezet ut
        if (eredmeny == -1) {
            printf("\n"ANSI_BOLD"Nem vezet ut a celhoz. :(((\n"ANSI_RESET);
        } else {
            printf("\nOssz ido: "ANSI_BOLD"%g h\n"ANSI_RESET, eredmeny);
        }
        break;

    case LEGKVAROS:
        printf(ANSI_BOLD"LEGKEVESEBB VAROST ERINTO UT:\n"ANSI_RESET);
        eredmeny = BFS(szomszedsagi_matrix, varosok.darab, startID, celID, &varosok);

        if (eredmeny == -1) {
            printf("\n"ANSI_BOLD"Nem vezet ut a celhoz. :(((\n"ANSI_RESET);
        } else {
            // Csak akkor vonunk ki 1-et, ha érvényes az út
            printf("\nErintett varosok: "ANSI_BOLD"%g\n"ANSI_RESET, eredmeny - 1);
        }
        break;

    default:
        printf(ANSI_BOLD"LEGROVIDEBB UT: (km)\n"ANSI_RESET);
        eredmeny = dijkstra(szomszedsagi_matrix, varosok.darab, startID, celID, &varosok);

        if (eredmeny == -1) {
            printf("\n"ANSI_BOLD"Nem vezet ut a celhoz. :(((\n"ANSI_RESET);
        } else {
            printf("\nOssz tavolsag: "ANSI_BOLD"%g km\n"ANSI_RESET, eredmeny);
        }
        break;
    }

    //Felszabaditas
    varosSpec_Felszabadit(&varosok);
    utakSpec_Felszabadit(&utak);
    graf_felszabadit(szomszedsagi_matrix, varosok.darab);

    printf("\nProgram vege.\n");
    system ("PAUSE");
    return 0;
}