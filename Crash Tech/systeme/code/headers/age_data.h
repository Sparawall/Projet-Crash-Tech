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




void afficher_bloc_femme(long long nb, double pct, double k_f);

void afficher_bloc_homme(long long nb, double pct, double k_h);

void afficher_ligne_pyramide(const NoeudAge *noeud, long long total_global, FiltresAge filtres, double k_h, double k_f);

void afficher_ligne_types(const NoeudAge *noeud, long long total_global, FiltresAge filtres, double k);

void afficher_resultats_age(const ListeAges *liste, FiltresAge filtres);

double calculer_max_cote_pyramide(const ListeAges *liste, FiltresAge filtres, long long total_global, int cote_genre);

double calculer_max_types(const ListeAges *liste, FiltresAge filtres, long long total_global);

long long calculer_total_filtre(const ListeAges *liste, FiltresAge filtres);

void charger_ages_csv(CSV *fichier_csv, ListeAges *liste);

long long compter_noeud(const NoeudAge *noeud, int filtre_type, int filtre_genre);

NoeudAge *creer_noeud_age(int age);

void initialiser_liste_ages(ListeAges *liste);

void inserer_victime_age(ListeAges *liste, int age, int type_usager, int genre_csv) ;

void liberer_liste_ages(ListeAges *liste);

int lire_choix(const char *message, int min, int max);

void mainAge_data(char* nom_fichier);

void menu_interactif(ListeAges *liste);

int pourcentage_vers_diezes_k(double pct, double k);


#endif