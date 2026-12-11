//year_data.c : statistiques des accidents par annee

#include "../headers/year_data.h"

#include "affichage.h"


//Met toutes les cases du tableau a zero
void initialiser_year_data(Year_data tab[], int nb_annees){
  for(int i=0; i<nb_annees; i++){
    tab[i].nb_accident = 0;
    for(int j=0; j<4; j++){
      tab[i].nb_severite[j] = 0;
    }
  }
}

//Ajoute une victime dans le tableau
void ajouter_victime_year_data(Year_data tab[], int annee, int id_accident, int severite){

  //Annee hors de la periode : on ignore
  if(annee < ANNEE_DEBUT || annee > ANNEE_FIN){
    return;
  }

  int i = annee - ANNEE_DEBUT;   //2005 -> case 0

  //Les accidents sont numerotes 1, 2, 3... chaque annee.
  //Le plus grand numero vu = le nombre d'accidents de l'annee.
  if(id_accident > tab[i].nb_accident){
    tab[i].nb_accident = id_accident;
  }

  //Severite 1 a 4 -> case 0 a 3
  if(severite >= 1 && severite <= 4){
    tab[i].nb_severite[severite - 1]++;
  }
}

//Affiche les statistiques d'une annee
void afficher_year_data(Year_data *year_stat, int annee){

    clrscr();
    printf("\n");
    printf(GRAS_BLANC  "                             ┌─────────────────────────┐\n" REINIT);
    printf(GRAS_MAGENTA"                             ✦     🚗  ANNÉE %d      ✦\n" REINIT, annee);
    printf(GRAS_BLANC  "                             └─────────────────────────┘\n\n" REINIT);

    printf(GRAS_MAGENTA"\n                           ✦ ─────────────────────────── ✦\n\n"REINIT);
    printf(           "                                  💥 Accidents : %d\n", year_stat->nb_accident);
    printf(           "                                  ✅ Indemnes : %d\n", year_stat->nb_severite[0]);
    printf(           "                                  ⚰️ Tués : %d\n", year_stat->nb_severite[1]);
    printf(           "                                  🩸 Blessés graves : %d\n", year_stat->nb_severite[2]);
    printf(           "                                  🩹 Blessés légers : %d\n", year_stat->nb_severite[3]);
    printf(GRAS_MAGENTA"                           ✦ ─────────────────────────── ✦\n\n"REINIT);
}

//Menu pour consulter les annees
void menu_year_data(Year_data tab[]){
  int annee;
  int c;

  while(1){
  
    clrscr();
    printf("\n");
    printf(GRAS_BLANC "                             ┌─────────────────────────┐\n" REINIT);
    printf(GRAS_CYAN  "                             ✦    📜 MENU YEAR DATA    ✦\n" REINIT);
    printf(GRAS_BLANC "                             └─────────────────────────┘\n\n" REINIT);
  
    printf(GRAS_CYAN "\n  Entrez une année entre %d et %d ou '0' pour quitter :   👉  "REINIT, ANNEE_DEBUT, ANNEE_FIN);


    //scanf renvoie 1 si on a tape un nombre
    if(scanf("%d", &annee) != 1){
       printf(ROUGE "  ❓ Choix invalide. Veuillez entrer un nombre entre %d et %d :  👉  " REINIT, ANNEE_DEBUT, ANNEE_FIN);
    }
    else if(annee == 0){
      printf(GRAS_JAUNE "\n\n  Au revoir ! 🚪\n\n" REINIT);
      return;
    }
    else if(annee >= ANNEE_DEBUT && annee <= ANNEE_FIN){
      afficher_year_data(&tab[annee - ANNEE_DEBUT], annee);
    }
    else{
      printf(ROUGE "  ❓ Choix invalide. Veuillez entrer un nombre entre %d et %d :  👉  " REINIT, ANNEE_DEBUT, ANNEE_FIN);
    }

    //On vide le reste de la ligne (sinon des lettres bloquent le menu)
    c = getchar();
    while(c != '\n'){
      c = getchar();
    }
  }
}

//Mode year_data : lit le csv puis lance le menu 
void mainYear_data(char* nom_fichier){
  Year_data tab[NB_ANNEES];
  initialiser_year_data(tab, NB_ANNEES);

  CSV* fichier_csv = csvOuvreLecture(nom_fichier);

  //On lit le csv ligne par ligne jusqu'a la fin
  while(csvLecteurLigne(fichier_csv) != EOF){
    ligneAint(fichier_csv);   
    ajouter_victime_year_data(tab,
                              fichier_csv->cellules[YEAR],
                              fichier_csv->cellules[COLLISION_ID],
                              fichier_csv->cellules[SEVERITY]);
  }

  csvFerme(fichier_csv);

  menu_year_data(tab);
}
