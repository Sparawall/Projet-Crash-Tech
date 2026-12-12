//year_data.h : statistiques des accidents par annee

#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lecteur_csv.h"
#include "affichage.h"
#include "securiter.h"

#define ANNEE_DEBUT 2005
#define ANNEE_FIN 2024
#define NB_ANNEES (ANNEE_FIN - ANNEE_DEBUT + 1)

//Une case du tableau = une annee
typedef struct {
  int nb_accident;
  int nb_severite[4];     //indemnes, tues, blesses graves, blesses legers
  char dernier_id[20];    //numero du dernier accident compte
} Year_data;

void initialiser_year_data(Year_data tab[], int nb_annees);
void ajouter_victime_year_data(Year_data tab[], int annee, int id_accident, int severite);
void afficher_year_data(Year_data *year_stat, int annee);
void menu_year_data(Year_data tab[]);
void mainYear_data(char* nom_fichier);

#endif