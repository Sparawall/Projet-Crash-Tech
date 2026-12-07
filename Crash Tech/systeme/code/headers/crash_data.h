#ifndef CRASH_DATA_H
#define CRASH_DATA_H





#include <stdio.h>
#include "lecteur_csv.h"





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









AVL_Crash* reequilibreAVL_Crash(AVL_Crash* avl);

void mainCrash_data(char* nom_fichier);



#endif