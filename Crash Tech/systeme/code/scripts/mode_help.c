#include "../headers/mode_help.h"




void mainHelp(){
	printf("Voici la liste des commandes:\n");
	printf("\t\U0000279F " GRAS_VERT "./crashTech AGE_DATA nom_fichier.csv"REINIT"\n\t\tpermet de lire les statistiques par rapport à l'âge des personnes impliquées dans les accidents\n");
	printf("\t\U0000279F " GRAS_VERT "./crashTech CRASH_DATA nom_fichier.csv"REINIT"\n\t\tpermet de lire les données liées à un accidents, cherché par son année et son identifiant de collision\n");
	printf("\t\U0000279F " GRAS_VERT "./crashTech YEAR_DATA nom_fichier.csv"REINIT"\n\t\tpermet de lire les statistiques d'accidents pas année\n");
	printf("\t\U0000279F " GRAS_VERT "./crashTech HELP"REINIT"\n\t\tpermet d'afficher cette liste de commande\n");
}