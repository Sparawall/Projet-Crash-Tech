#include "../headers/affichage.h"




















void printNBCaractere(int nb, char* c){
	for(int i = 0; i< nb; i++){
		printf(c);
	}
}





void printModeActuel(char* nom){
    printf("\n");
    printf(GRAS_BLANC "                             ┌─────────────");	printNBCaractere(strlen(nom), "─");		printf("────┐\n" REINIT);
	
    printf(GRAS_CYAN  "                             ✦    📜 MENU %s     ✦\n" 												REINIT, nom);
	
	printf(GRAS_BLANC "                             └─────────────");	printNBCaractere(strlen(nom), "─");		printf("────┘\n" REINIT);
	printf("\n");
}





void effaceLigne(int nb_ligne){
	for(int i = 0; i<nb_ligne; i++){
		printf("\033[1A");  // Retour au début de la ligne précédente
		printf("\033[K");// Effacer la ligne
	}
}










