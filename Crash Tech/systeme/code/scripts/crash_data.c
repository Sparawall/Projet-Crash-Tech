#include "../headers/crash_data.h"






List_Victime* initList_Victime(int type, int gender, int age, int gravite){
	List_Victime* list = malloc(sizeof(List_Victime));
	if(list == NULL){
		printf("ERREUR D'ALLOCATION!!");
		exit(4);
	}
	
	list->type = type;
	list->genre = gender;
	list->age = age;
	list->gravite = gravite;
	
	list->suivant = NULL;

	return list;
}


List_Victime* freeList_Victime(List_Victime* list){
	if(list!=NULL){
		list->suivant = freeList_Victime(list->suivant);
		
		free(list);
		list = NULL;
	}
	
	return list;
}






List_Vehicule* initList_Vehicule(int vehicule_id, int purpose){
	List_Vehicule* list = malloc(sizeof(List_Vehicule));
	if(list == NULL){
		printf("ERREUR D'ALLOCATION!!");
		exit(4);
	}
	
	list->vehicule_id = vehicule_id;
	list->purpose = purpose;
	list->victimes = NULL;
	
	list->suivant = NULL;

	return list;
}


List_Vehicule* freeList_Vehicule(List_Vehicule* list){
	if(list!=NULL){
		list->suivant = freeList_Vehicule(list->suivant);
		list->victimes = freeList_Victime(list->victimes);
		
		free(list);
		list = NULL;
	}
	
	return list;
}






AVL_Crash* initAVL_Crash(long long id){
	AVL_Crash* noeud = malloc(sizeof(AVL_Crash));
	if(noeud == NULL){
		printf("ERREUR D'ALLOCATION!!");
		exit(4);
	}
	
	//noeud->id = (long)(year)*100000000 + (long)(collision_id);
	//noeud->id = (long long)(year)*100000000+(long long)(collision_id);
	noeud->id = id;
	noeud->vehicules = NULL;
	
	noeud->equilibre = 0;
	noeud->gauche = NULL;
	noeud->droite = NULL;
	
	return noeud;
}


AVL_Crash* freeAVL_Crash(AVL_Crash* avl){
	if(avl!=NULL){
		avl->gauche = freeAVL_Crash(avl->gauche);
		avl->droite = freeAVL_Crash(avl->droite);
		avl->vehicules = freeList_Vehicule(avl->vehicules);
		
		free(avl);
		avl = NULL;
	}
	
	return avl;
}







List_Victime* ajouteVictime(List_Victime* list, int* cellules){
	List_Victime* retour;
	if(list == NULL){
		retour = initList_Victime(cellules[USER_TYPE], cellules[GENDER], cellules[YEAR]-cellules[BIRTH_YEAR], cellules[SEVERITY]);
	}else{
		list->suivant = ajouteVictime(list->suivant, cellules);
		retour = list;
	}

	return retour;
}

List_Vehicule* ajouteVehicule(List_Vehicule* list, int* cellules){
	List_Vehicule* retour;
	if(list == NULL){
		retour = initList_Vehicule(cellules[VEHICLE_ID], cellules[PURPOSE]);
		retour->victimes = ajouteVictime(retour->victimes, cellules);
	}else{
		if(list->vehicule_id == cellules[VEHICLE_ID]){
			retour = list;
			retour->victimes = ajouteVictime(retour->victimes, cellules);
			if(cellules[USER_TYPE] == 1){
				list->purpose = cellules[PURPOSE];
			}
		}else{
			list->suivant = ajouteVehicule(list->suivant, cellules);
			retour = list;
		}
	}

	return retour;
}



AVL_Crash* ajouteAVL_Crash(AVL_Crash* avl, int* h, long long id , int* cellules){
	if(avl == NULL){
		*h=1;
		avl = initAVL_Crash(id);
		avl->vehicules = ajouteVehicule(avl->vehicules, cellules);
		return avl;
	}else{
		if(id < avl->id){
			avl->gauche = ajouteAVL_Crash(avl->gauche, h, id, cellules);
			*h= -*h;
		}else if(avl->id < id){
			avl->droite = ajouteAVL_Crash(avl->droite, h, id, cellules);
			
		}else{
			*h=0;
			avl->vehicules = ajouteVehicule(avl->vehicules, cellules);
			return avl;
		}
	}
	
	if(*h != 0){
		avl->equilibre += *h;
		avl = reequilibreAVL_Crash(avl);
		if(avl->equilibre == 0){
			*h = 0;
		}else{
			*h = 1;
		}
	}

	return avl;
}



//fonction réequilibrage AVL:
int min(int a, int b){
	if(a<b){
		return a;
	}
	return b;
}

int max(int a, int b){
	if(a<b){
		return b;
	}
	return a;
}

AVL_Crash* rotationGauche(AVL_Crash* avl){
	if(avl != NULL){
		AVL_Crash* pivot = avl->droite;
		if(pivot != NULL){
			avl->droite = pivot->gauche;
			pivot->gauche = avl;
			
						
			int equilibre_pivot = pivot->equilibre;
			int equilibre_avl = avl->equilibre;
			avl->equilibre = equilibre_avl - max(equilibre_pivot, 0) -1;
			pivot->equilibre = min(equilibre_avl-2 , min(equilibre_avl+equilibre_pivot-2, equilibre_pivot-1));
			
			
			return pivot;
		}else{
			printf("Impossible, le pivot n'existe pas, code de l'avl eroner");
		}
	}
	return avl;
}

AVL_Crash* rotationDroite(AVL_Crash* avl){
	if(avl != NULL){
		AVL_Crash* pivot = avl->gauche;
		if(pivot != NULL){
			avl->gauche = pivot->droite;
			pivot->droite = avl;
			
			
			int equilibre_pivot = pivot->equilibre;
			int equilibre_avl = avl->equilibre;
			avl->equilibre = equilibre_avl - min(equilibre_pivot, 0) +1;
			pivot->equilibre = max(equilibre_avl+2 , max(equilibre_avl+equilibre_pivot+2, equilibre_pivot+1));
			
			
			return pivot;
		}else{
			printf("Impossible, le pivot n'existe pas, code de l'avl eroner");
		}
	}
	return avl;
}

AVL_Crash* doubleRotationGauche(AVL_Crash* avl){
	avl->droite = rotationDroite(avl->droite);
	avl = rotationGauche(avl);
	return avl;
}

AVL_Crash* doubleRotationDroite(AVL_Crash* avl){
	avl->gauche = rotationGauche(avl->gauche);
	avl = rotationDroite(avl);
	return avl;
}




AVL_Crash* reequilibreAVL_Crash(AVL_Crash* avl){
	if(avl!=NULL){
		if(avl->equilibre <= -2){
			if(avl->gauche->equilibre <= 0){
				avl = rotationDroite(avl);
			}else{
				avl = doubleRotationDroite(avl);
			}
		}else if(2 <= avl->equilibre){
			if(0 <= avl->droite->equilibre){
				avl = rotationGauche(avl);
			}else{
				avl = doubleRotationGauche(avl);
			}
		}
	}
	return avl;
}




int nombreVehicule(List_Vehicule* list){
	int cpt = 0;
	while(list != NULL){
		cpt++;
		list = list->suivant;
	}
	return cpt;
}

int nombreVictime(List_Victime* list){
	int cpt = 0;
	while(list != NULL){
		cpt++;
		list = list->suivant;
	}
	return cpt;
}

int nombreVictimeTotal(List_Vehicule* list){
	int cpt = 0;
	while(list != NULL){
		cpt += nombreVictime(list->victimes);
		list = list->suivant;
	}
	return cpt;
}







//fonction a suprimer, présent uniquement pour la maintenance:

void printAVL(AVL_Crash* avl){
	if (avl!= NULL){
		printf("(");
		if(avl->gauche != NULL){
			printAVL(avl->gauche);
			printf(", ");
		}
		printf("%lld", avl->id);
		if(avl->droite != NULL){
			printf(", ");
			printAVL(avl->droite);
		}
		printf(")");
	}
}

void printVehicule(List_Vehicule* list){
	if(list != NULL){
		printf("[id:%i, purpose:%i]", list->vehicule_id, list->purpose);
		if(list->suivant != NULL){
			printf("->");
			printVehicule(list->suivant);
		}
	}
}

void printVictime(List_Victime* list){
	if(list != NULL){
		printf("[type:%i, genre:%i, age:%i, gravité:%i]", list->type, list->genre, list->age, list->gravite);
		if(list->suivant != NULL){
			printf("->");
			printVictime(list->suivant);
		}
	}
}

void printVehiculeFromCrash(AVL_Crash* avl, long long id){
	if(id < avl->id){
		printVehiculeFromCrash(avl->gauche, id);
	}else if(avl->id < id){
		printVehiculeFromCrash(avl->droite, id);
	}else{
		printVehicule(avl->vehicules);
	}
	
}


void printVictimeFromVehicule(List_Vehicule* list, int vehicule_id){
	if(list != NULL){
		if(list->vehicule_id == vehicule_id){
			printVictime(list->victimes);
		}else{
			printVictimeFromVehicule(list->suivant, vehicule_id);
		}
	}
	
}


void printVictimeFromCrash(AVL_Crash* avl, long long id, int vehicule_id){
	if(id < avl->id){
		printVictimeFromCrash(avl->gauche, id, vehicule_id);
	}else if(avl->id < id){
		printVictimeFromCrash(avl->droite, id, vehicule_id);
	}else{
		printVictimeFromVehicule(avl->vehicules, vehicule_id);
	}
	
}





void printChargement(int avance, int total){
	avance = ((avance*100)/total)/5;
	int max = 20;
	printf("\n[");
	for(int i = 0; i< avance; i++){
		printf("#");
	}
	for(int i = max; avance<i; i--){
		printf("-");
	}
	printf("]\n");
}







long long demandeCrashID(){
	int verif;
	int annee, id;
	do{
		printf("Veuillez sélectionner l'année et l'ID du crash\nPour quitter, écrivez '0' pour l'année\n");
		verif = scanf("%i %i", &annee, &id );
		if(verif != 2){
			printf("ERREUR, veuillez respecter le format demandé.");
		}else{
			if(annee == 0){
				return 0;
			}
			if(annee<ANNEE_DEBUT || ANNEE_FIN<annee){
				printf("ERREUR, veuillez indiqué une année comprise entre %i et %i\n ou donnée l'année 0 pour quitter.\n", ANNEE_DEBUT, ANNEE_FIN);
			}
			if(id<0 || 99999999<id){
				printf("ERREUR, veuillez indiqué un identifiant supérieur ou égale a 0 et inférieur à 99999999\n");
			}
		}
		
	}while(verif != 2 || annee<ANNEE_DEBUT || ANNEE_FIN<annee || id<0 || 99999999<id);
	
	return (long long)(annee)*100000000 +id;
}


AVL_Crash* rechercheAVL_Crash(AVL_Crash* avl, long long id){
	if(avl != NULL){
		if(id < avl->id){
			return rechercheAVL_Crash(avl->gauche, id);
		}else if(avl->id < id){
			return rechercheAVL_Crash(avl->droite, id);
		}
	}
	return avl;
}


void afficheCrash(long long id, AVL_Crash* avl){
	printf("=========================|Identifiant du Crash: %lld|=========================\n", id);
		
	if(avl != NULL){
		int collision_id = id%100000000;
		int annee = (id - collision_id)/100000000;
		List_Vehicule* vehicules = avl->vehicules;
		List_Victime* victimes = NULL;
		int num_victime;
		
		printf("\t¤Année: %i\n", annee);
		printf("\t¤ID de collision: %i\n", collision_id);
		printf("\n\tNombre de vehicule accidenté: %i\n", nombreVehicule(avl->vehicules));
		printf("\n\tNombre de victime total: %i\n", nombreVictimeTotal(avl->vehicules));
		
		printf("\n\tListe des véhicule et des victimes qui leur sont associé\n");
		while(vehicules != NULL){
			printf("\t\t|Véhicule %i\n\t\t|Type de trajet: ", vehicules->vehicule_id);
			switch (vehicules->purpose){
				case -1:case 0:
					printf("non renseigné\n");
					break;
				case 1:
					printf("Domicile-travail\n");
					break;
				case 2:
					printf("Domicile-ecole\n");
					break;
				case 3:
					printf("Courses\n");
					break;
				case 4:
					printf("Déplacement proffessionnel\n");
					break;
				case 5:
					printf("loisirs\n");
					break;
				default:
					printf("autres\n");
					break;
			}
			victimes = vehicules->victimes;
			num_victime = 0;
			while(victimes != NULL){
				num_victime++;
				printf("\t\t\t-Victime %i: ", num_victime);
				switch (victimes->type){
					case 1:
						printf("conducteur, ");
						break;
					case 2:
						printf("passager, ");
						break;
					case 3:
						printf("pieton, ");
						break;
				}
				switch (victimes->genre){
					case 1:
						printf("homme, ");
						break;
					case 2:
						printf("femme, ");
						break;
					default:
						printf("genre autre, ");
						break;
				}
				printf("%i ans, ", victimes->age);
				switch (victimes->gravite){
					case 1:
						printf("indemne\n");
						break;
					case 2:
						printf("tué\n");
						break;
					case 3:
						printf("blessé grave\n");
						break;
					case 4:
						printf("blessé léger\n");
						break;
				}
				victimes = victimes->suivant;
			}
			printf("\n");
			vehicules = vehicules->suivant;
		}
		
	}else{
		printf("Aucun crash ne porte cette identifiant.\n");
		
	}
	
	printf("======================================================================================\n");
}







AVL_Crash* genereAVL_Crash(CSV* fichier){
	AVL_Crash* avl = NULL;
	int h = 0;
	
	
	int i=0;
	while(csvLecteurLigne(fichier) != EOF){
		ligneAint(fichier);//permet d'enregistrer la ligne lu dans un tableau de int
		avl = ajouteAVL_Crash(avl, &h, (long long)(fichier->cellules[YEAR])*100000000 +(long long)(fichier->cellules[COLLISION_ID]), fichier->cellules);
		
		if(i%144368 == 0){
			printChargement(i, 2887354);
		}
		i++;
	}
	
	
	return avl;
}















void mainCrash_data(char* nom_fichier){
	
	
	CSV* fichier = csvOuvreLecture(nom_fichier);
	AVL_Crash* avl = genereAVL_Crash(fichier);
	csvFerme(fichier);
	
	
	

	long long crash_id=1;
	
	while(crash_id){
		crash_id = demandeCrashID();//retourne 0 et implique une fin de programme si l'utilisateur décide d'arreter
		if(crash_id == 0){
			continue;
		}
		
		afficheCrash(crash_id, rechercheAVL_Crash(avl, crash_id));
		
	}
	
	
	//pour fermer le fichier une fois qu'on en a plus besoins
    
	avl = freeAVL_Crash(avl);
}




/*
int main(){
	
	

	
	
	
	mainCrash_data("../../../donne CSV/cy_crash_tech_big_shuffled.csv");
	
	
	
	

	

	
	
	
	
	printf("Programe accomplie avec succès !\n");






	return 0;
}*/