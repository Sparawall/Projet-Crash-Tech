#include "../headers/age_data.h"




int testAlloc(void* adresse, char* variable, char* fichier, char* fonction){
	if( adresse == NULL){
		printf("Erreur d'allocation de %s dans le fichier %s, dans la fonction %s,", variable, fichier, fonction);
		exit(4);
	}
	return 1;
}





void videBuffer(){
	int c;
	do{
		c = getchar();
	}while(c != '\n');
}




