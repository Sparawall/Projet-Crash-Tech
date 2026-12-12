#ifndef LECTEUR_CSV_H
#define LECTEUR_CSV_H





#include <stdio.h>
#include <string.h>

#include <stdlib.h>//pour le exit
#include "affichage.h"



#define CHEMIN_CSV "donne CSV/"
#define LONGEUR_LIGNE_MAX 83
#define ANNEE_DEBUT 2005
#define ANNEE_FIN 2024







enum Categorie{
	YEAR,
	COLLISION_ID,
	VEHICLE_ID,
	LOCATION,
	USER_TYPE,
	SEVERITY,
	GENDER,
	BIRTH_YEAR,
	PURPOSE,
	NB_COLONE
};




typedef struct{
	FILE* fichier;
	long taille_fichier;
	long position_fichier;
	char* ligne; //ligne complète récupérer du csv
	int nb_colone;
	char** noms_colone;
	int* cellules; //ligne du csv traité et décomposer en valeur numérique
}CSV;










int csvFerme(CSV* fichier_csv);

int csvLecteurLigne(CSV* fichier_csv);

CSV* csvOuvreLecture(char* nom);

CSV* initCSV(FILE* fichier, int nb_colone);

int ligneAint(CSV* fichier_csv);

int ligneAstr(CSV* fichier_csv);

int nbIncoherenceLecture(CSV* fichier_csv);

void printChargement(CSV* fichier_csv);




#endif