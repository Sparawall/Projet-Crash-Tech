#include "../headers/main.h"








void apelleMode0P(int mode){
	switch (mode){
		case -1:
			printNR();
			break;
			
			
		case MODE_HELP:
			mainHelp();
			break;
			
			
		default:// mode existant mais paramètre manquant
			printf(GRAS_ROUGE"Utilisation de commande incorrecte.\n"REINIT);
			printf("Après avoir choisi ce mode, vous devez renseignez le fichier csv a utilisé\n");
			break;
	}
}



void apelleMode1P(int mode, char* p1){
	switch (mode){
		case -1:
			printNR();
			break;
			
		case MODE_AGE_DATA:
			mainAge_data(p1);
			printf(GRAS_JAUNE "\n\n  Au revoir ! 🚪\n\n" REINIT);
			break;
			
			
		case MODE_CRASH_DATA:
			mainCrash_data(p1);
			printf(GRAS_JAUNE "\n\n  Au revoir ! 🚪\n\n" REINIT);
			break;
			
			
		case MODE_YEAR_DATA:
			mainYear_data(p1);
			printf(GRAS_JAUNE "\n\n  Au revoir ! 🚪\n\n" REINIT);
			break;
		
		default:
			printf(GRAS_JAUNE"Trop de parametre on été donné\n"REINIT);
			printf("seul le premier après './crashTech' à été garder\n\n");
			apelleMode0P(mode);
			break;
	}
	
	
}





int numeroMode(char* nom_mode){
	if(strcmp(nom_mode, "AGE_DATA") == 0){
		return MODE_AGE_DATA;
	}else 
	if(strcmp(nom_mode, "CRASH_DATA") == 0){
		return MODE_CRASH_DATA;
	}else
	if(strcmp(nom_mode, "HELP") == 0){
		return MODE_HELP;
	}else
	if(strcmp(nom_mode, "YEAR_DATA") == 0){
		return MODE_YEAR_DATA;
	}
	
	return -1;
}




void printConseilLC(){
	printf("Pour afficher la liste des commande\ntapper:./crashTech HELP\n");
}


void printNR(){
	printf(GRAS_ROUGE"Commande non reconnue.\n"REINIT);
	printConseilLC();
}








int main(int argc, char* argv[]){

	

	

	
	int mode;
	if(argc>1){
	mode = numeroMode(argv[1]);
	}
	
	printf("\n\n");
	switch (argc){//nombre de paramètre en entrée
	
		case 1:// utilisation de ./crashTech
			printf(GRAS_ROUGE"Commande incomplète.\n"REINIT);
			printf("Après avoir indiqué le nom du programme, veuillez indiqué le nom du mode que vous souhaiter utiliser, ainsi que le nom du csv.\n");
			printConseilLC();
			break;
			
			
			
		case 2:// utilisation de ./crashTech parametre1
			apelleMode0P(mode);
			break;
			
			
			
		case 3:// utilisation de ./crashTech parametre1 parametre2
			apelleMode1P(mode, argv[2]);
			break;
			
			
			
		default:
			printf(GRAS_JAUNE"Trop de parametre on été donné"REINIT"\nseul les 2 premier après './crashTech' ont été garder\n\n");
			apelleMode1P(mode, argv[2]);
			break;
	}
	printf("\n");

	return 0;
}
