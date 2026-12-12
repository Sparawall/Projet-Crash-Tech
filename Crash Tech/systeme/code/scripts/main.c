#include "../headers/main.h"
//#include <windows.h> pour les test windows








int numeroMode(char* nom_mode){
	if(strcmp(nom_mode, "AGE_DATA")){
		return MODE_AGE_DATA;
	}else 
	if(strcmp(nom_mode, "CRASH_DATA")){
		return MODE_CRASH_DATA;
	}else
	if(strcmp(nom_mode, "HELP")){
		return MODE_HELP;
	}else
	if(strcmp(nom_mode, "YEAR_DATA")){
		return MODE_YEAR_DATA;
	}
	
	return -1;
}







int main(int argc, char* argv[]){
	//SetConsoleOutputCP(CP_UTF8); pour les test windows
    //SetConsoleCP(CP_UTF8); pour les test windows
	
	
	
	int mode;
	mode = numeroMode(argv[1]);
	
	printf("\n\n");
	if(argc < 2){
		printf("Commande non reconue.\n");
		printf("Après avoir indiqué le nom du programme, veuillez indiqué le nom du mode que vous souhaiter utiliser, ainsi que le nom du csv.\n");
		printf("Pour afficher la liste des commande\n tapper: ./crashTech help\n");
	}
	else if(argc==2){
		if(strcmp(argv[1], "year_data") == 0 || strcmp(argv[1], "age_data") == 0 || strcmp(argv[1], "crash_data") == 0){
			printf("Vous devez ajouter le nom du csv a la comande\n");
		}else if(strcmp(argv[1], "help") == 0){
			printf("Liste des commande:\n");
			printf("\t./crashTech year_data 'nom_du_csv'\n\t\t permet de lire les statistiques d'accidents pas année\n");
			printf("\t./crashTech age_data 'nom_du_csv'\n\t\t permet de lire les statistiques par rapport à l'âge des personnes impliquées dans les accidents\n");
			printf("\t./crashTech crash_data 'nom_du_csv'\n\t\t permet de lire les données liées à un accidents, cherché par son année et son identifiant de collision\n");
			printf("\t./crashTech help\n\t\t permet d'afficher cette liste de commande\n");
		}else{
			printf("Commande non reconue, pour afficher la liste des commande\n tapper: ./crashTech help\n");
		}
	}
	else if(argc==3){
		if(strcmp(argv[1], "year_data") == 0){
			mainYear_data(argv[2]);
		}
		else if(strcmp(argv[1], "age_data") == 0){
			mainAge_data(argv[2]);
		}
		else if(strcmp(argv[1], "crash_data") == 0){
			mainCrash_data(argv[2]);
		}
		else if(strcmp(argv[1], "help") == 0){
			printf("Pour afficher la liste de commande, utiliser: ./crashTech help\n");
		}else{
			printf("Commande non reconue, pour afficher la liste des commande\n tapper: ./crashTech help\n");
		}
	}else{
		printf("Trop d'argument passer en paramètre!\n Pour afficher la liste de commande, utiliser: ./crashTech help\n");
	}



	return 0;
}