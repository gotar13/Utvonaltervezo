//
// Created by Gothar Gergo on 11/24/2025.
//

#ifndef FORRASKODOK_GRAF_H
#define FORRASKODOK_GRAF_H

#include "file_beolv.h"

enum state
{
    TAV,
    IDO,
    LEGKVAROS
};

double **graf_felepit(Utak_Spec const *utak, Varos_Spec const *varosokspec, enum state s);

void graf_felszabadit(double **graf, int n);

double dijkstra(double **szomszedsagi, int meret, int kezdIndex, int celIndex, Varos_Spec *varosok);

double BFS(double **szomszedsagi, int meret, int kezdIndex, int celIndex, Varos_Spec *varosok);

#endif //FORRASKODOK_GRAF_H