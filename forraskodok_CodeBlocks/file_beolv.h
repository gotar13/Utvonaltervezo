//
// Created by Gothar Gergo on 11/7/2025.
//
#ifndef FORRASKODOK_FILE_BEOLV_H
#define FORRASKODOK_FILE_BEOLV_H

typedef struct {
    int ID; //ugyan az mint a Utak.varosID
    char *varosNev;
    int iranyitoSzam;
} Varosok;

typedef struct {
    int varosID1; //ugyan az mint a Varosok.ID
    int varosID2; //ugyan az mint a Varosok.ID
    double atlSebesseg;
    double tavolsag;
} Utak;

typedef struct {
    Varosok *tomb;
    int darab;
    int kapacitas;
} Varos_Spec;

typedef struct {
    Utak *tomb;
    int darab;
    int kapacitas;
} Utak_Spec;

//incicializalas, vagy nullazas
void varosSpec_Init(Varos_Spec *varos_spec);

void utakSpec_Init(Utak_Spec *utak_spec);

void file_Beolvas(Varos_Spec *varos_Lista, Utak_Spec *utak_Lista);

void varosSpec_Felszabadit(Varos_Spec const *varosSpec);

void utakSpec_Felszabadit(Utak_Spec const *utakSpec);

#endif //FORRASKODOK_FILE_BEOLV_H