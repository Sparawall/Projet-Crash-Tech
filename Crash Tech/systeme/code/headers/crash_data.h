#ifndef CRASH_DATA_H
#define CRASH_DATA_H





#include <stdio.h>
#include "lecteur_csv.h"
#include "affichage.h"
#include "securiter.h"




typedef struct _list_victimes{
	int type;
	int genre;
	int age;
	int gravite;
	
	struct _list_victimes* suivant;
}List_Victime;


typedef struct _list_vehicule{
	int vehicule_id;
	int purpose;
	List_Victime* victimes;
	
	struct _list_vehicule* suivant;
}List_Vehicule;


typedef struct _avl_crash{
	long long id;
	List_Vehicule* vehicules;
	
	int equilibre;
	struct _avl_crash* gauche;
	struct _avl_crash* droite;
}AVL_Crash;







void afficheCrash(long long id, AVL_Crash* avl);

AVL_Crash* ajouteAVL_Crash(AVL_Crash* avl, int* h, long long id , int* cellules);

List_Vehicule* ajouteVehicule(List_Vehicule* list, int* cellules);

List_Victime* ajouteVictime(List_Victime* list, int* cellules);

long long demandeCrashID();

AVL_Crash* doubleRotationDroite(AVL_Crash* avl);

AVL_Crash* doubleRotationGauche(AVL_Crash* avl);

AVL_Crash* freeAVL_Crash(AVL_Crash* avl);

List_Vehicule* freeList_Vehicule(List_Vehicule* list);

List_Victime* freeList_Victime(List_Victime* list);

AVL_Crash* genereAVL_Crash(CSV* fichier);

AVL_Crash* initAVL_Crash(long long id);

List_Vehicule* initList_Vehicule(int vehicule_id, int purpose);

List_Victime* initList_Victime(int type, int gender, int age, int gravite);

int nombreVehicule(List_Vehicule* list);

int nombreVictime(List_Victime* list);

int nombreVictimeTotal(List_Vehicule* list);

AVL_Crash* rechercheAVL_Crash(AVL_Crash* avl, long long id);

AVL_Crash* reequilibreAVL_Crash(AVL_Crash* avl);

AVL_Crash* rotationDroite(AVL_Crash* avl);

AVL_Crash* rotationGauche(AVL_Crash* avl);


void mainCrash_data(char* nom_fichier);

int max(int a, int b);

int min(int a, int b);


#endif