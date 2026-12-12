#ifndef AGE_DATA_H
#define AGE_DATA_H


#include <stdio.h>
#include <stdlib.h>

#include "lecteur_csv.h"
#include "affichage.h"
#include "securiter.h"

#define AGE_MAX 150
#define MAX_DIEZES 20
#define PAS_POURCENTAGE 0.5


typedef struct NoeudAge {
    int age;
    int total;
    int types[4];
    int genres[3];
    int croise[4][3];
    struct NoeudAge *suivant;
} NoeudAge;

typedef struct ListeAges {
    NoeudAge *tete;
    NoeudAge *par_age[AGE_MAX];
} ListeAges;

typedef struct FiltresAge {
    int mode_stats;
    int filtre_type;
    int filtre_genre;
} FiltresAge;



void mainAge_data(char* nom_fichier);


#endif