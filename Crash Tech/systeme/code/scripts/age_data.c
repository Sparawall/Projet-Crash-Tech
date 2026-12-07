#include "../headers/age_data.h"



void initialiser_liste_ages(ListeAges *liste) {
    if (liste == NULL) {
        return;
    }
    liste->tete = NULL;
    for (int i = 0; i < AGE_MAX; i++) {
        liste->par_age[i] = NULL;
    }
}

NoeudAge *creer_noeud_age(int age) {
    NoeudAge *noeud = (NoeudAge *)malloc(sizeof(NoeudAge));
    if (noeud == NULL) {
        printf("ERREUR D'ALLOCATION!!\n");
        exit(4);
    }

    noeud->age = age;
    noeud->total = 0;
    noeud->suivant = NULL;

    for (int t = 0; t < 4; t++) {
        noeud->types[t] = 0;
        for (int g = 0; g < 3; g++) {
            noeud->croise[t][g] = 0;
        }
    }
    for (int g = 0; g < 3; g++) {
        noeud->genres[g] = 0;
    }

    return noeud;
}

int indice_genre(int genre_csv) {
    if (genre_csv == 1 || genre_csv == 2) {
        return genre_csv;
    }
    return 0;
}

void inserer_victime_age(ListeAges *liste, int age, int type_usager, int genre_csv) {
    if (liste == NULL || age < 0 || age >= AGE_MAX || type_usager < 1 || type_usager > 3) {
        return;
    }

    int idx_g = indice_genre(genre_csv);
    NoeudAge *noeud = liste->par_age[age];

    if (noeud == NULL) {
        noeud = creer_noeud_age(age);
        noeud->suivant = liste->tete;
        liste->tete = noeud;
        liste->par_age[age] = noeud;
    }

    noeud->total++;
    noeud->types[type_usager]++;
    noeud->genres[idx_g]++;
    noeud->croise[type_usager][idx_g]++;
}

void liberer_liste_ages(ListeAges *liste) {
    if (liste == NULL) {
        return;
    }

    NoeudAge *courant = liste->tete;
    while (courant != NULL) {
        NoeudAge *suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }

    liste->tete = NULL;
    for (int i = 0; i < AGE_MAX; i++) {
        liste->par_age[i] = NULL;
    }
}

void charger_ages_csv(CSV *fichier_csv, ListeAges *liste) {
    if (fichier_csv == NULL || liste == NULL) {
        return;
    }

    long long lignes_lues = 0;
    long long victimes_ajoutees = 0;

    while (csvLecteurLigne(fichier_csv) != EOF) {
        lignes_lues++;

        int nb = ligneAint(fichier_csv);
        if (nb < 8) {
            continue;
        }

        int annee = fichier_csv->cellules[0];
        int type_usager = fichier_csv->cellules[4];
        int genre = fichier_csv->cellules[6];
        int annee_naissance = fichier_csv->cellules[7];

        if (annee < 2005 || annee > 2024 || annee_naissance <= 1850 || annee_naissance > annee) {
            continue;
        }

        int age = annee - annee_naissance;
        if (age < 0 || age >= AGE_MAX || type_usager < 1 || type_usager > 3) {
            continue;
        }

        inserer_victime_age(liste, age, type_usager, genre);
        victimes_ajoutees++;
    }

    printf("Chargement termine : %lld lignes lues, %lld victimes analysees.\n",
           lignes_lues, victimes_ajoutees);
}

int indice_filtre_genre(int filtre_genre) {
    if (filtre_genre == 3) {
        return 0;
    }
    return filtre_genre;
}

long long compter_noeud(const NoeudAge *noeud, int filtre_type, int filtre_genre) {
    if (noeud == NULL) {
        return 0;
    }
    if (filtre_type > 0 && filtre_genre > 0) {
        return noeud->croise[filtre_type][indice_filtre_genre(filtre_genre)];
    }
    if (filtre_type > 0) {
        return noeud->types[filtre_type];
    }
    if (filtre_genre > 0) {
        return noeud->genres[indice_filtre_genre(filtre_genre)];
    }
    return noeud->total;
}

long long calculer_total_filtre(const ListeAges *liste, FiltresAge filtres) {
    long long total = 0;
    for (int age = 0; age < AGE_MAX; age++) {
        total += compter_noeud(liste->par_age[age], filtres.filtre_type, filtres.filtre_genre);
    }
    return total;
}

int pourcentage_vers_diezes(double pct) {
    if (pct <= 0.0) {
        return 0;
    }
    int nb = (int)(pct / PAS_POURCENTAGE + 0.5);
    if (nb == 0) {
        nb = 1;
    }
    if (nb > MAX_DIEZES) {
        nb = MAX_DIEZES;
    }
    return nb;
}

void afficher_bloc_homme(long long nb, double pct) {
    int d = pourcentage_vers_diezes(pct);
    int espaces = MAX_DIEZES - d;

    for (int i = 0; i < espaces; i++) {
        putchar(' ');
    }
    for (int i = 0; i < d; i++) {
        putchar('#');
    }
    printf(" %5.1f%% (%4lld)", pct, nb);
}

void afficher_bloc_femme(long long nb, double pct) {
    int d = pourcentage_vers_diezes(pct);
    int espaces = MAX_DIEZES - d;

    for (int i = 0; i < d; i++) {
        putchar('#');
    }
    for (int i = 0; i < espaces; i++) {
        putchar(' ');
    }
    printf(" %5.1f%% (%4lld)", pct, nb);
}

void afficher_ligne_pyramide(const NoeudAge *noeud, long long total_global, FiltresAge filtres) {
    long long hommes = (filtres.filtre_genre == 2) ? 0 : compter_noeud(noeud, filtres.filtre_type, 1);
    long long femmes = (filtres.filtre_genre == 1) ? 0 : compter_noeud(noeud, filtres.filtre_type, 2);

    if (hommes == 0 && femmes == 0) {
        return;
    }

    double pct_h = (hommes * 100.0) / (double)total_global;
    double pct_f = (femmes * 100.0) / (double)total_global;

    printf("  ");
    afficher_bloc_homme(hommes, pct_h);
    printf(" || %2d ans || ", noeud->age);
    afficher_bloc_femme(femmes, pct_f);
    putchar('\n');
}

void afficher_ligne_types(const NoeudAge *noeud, long long total_global, FiltresAge filtres) {
    const char *noms[4] = { "", "Conducteur", "Passager", "Pieton" };
    int debut = (filtres.filtre_type == 0) ? 1 : filtres.filtre_type;
    int fin = (filtres.filtre_type == 0) ? 3 : filtres.filtre_type;

    long long total_age = 0;
    for (int t = debut; t <= fin; t++) {
        total_age += compter_noeud(noeud, t, filtres.filtre_genre);
    }
    if (total_age == 0) {
        return;
    }

    printf("\n  Age %2d ans\n", noeud->age);
    for (int t = debut; t <= fin; t++) {
        long long nb = compter_noeud(noeud, t, filtres.filtre_genre);
        double pct = (nb * 100.0) / (double)total_global;
        int d = pourcentage_vers_diezes(pct);

        printf("    %-10s || ", noms[t]);
        for (int i = 0; i < d; i++) {
            putchar('#');
        }
        for (int i = d; i < MAX_DIEZES; i++) {
            putchar(' ');
        }
        printf(" %5.1f%% (%4lld)\n", pct, nb);
    }
}

void afficher_resultats_age(const ListeAges *liste, FiltresAge filtres) {
    if (liste == NULL) {
        return;
    }

    long long total_global = calculer_total_filtre(liste, filtres);
    if (total_global == 0) {
        printf("\nAucune victime ne correspond a ces filtres.\n");
        return;
    }

    printf("\n========================================================================================\n");
    if (filtres.mode_stats == 2) {
        printf("        PYRAMIDE DES AGES  |  1 '#' = %.1f%%  |  Total : %lld\n",
               PAS_POURCENTAGE, total_global);
        printf("========================================================================================\n");
        printf("             HOMMES (%%)             ||   AGE    ||             FEMMES (%%)             \n");
        printf("----------------------------------------------------------------------------------------\n");
    } else {
        printf("     REPARTITION PAR TYPE D'USAGER  |  1 '#' = %.1f%%  |  Total : %lld\n",
               PAS_POURCENTAGE, total_global);
        printf("========================================================================================\n");
    }

    for (int age = 0; age < AGE_MAX; age++) {
        const NoeudAge *noeud = liste->par_age[age];
        if (noeud == NULL) {
            continue;
        }
        if (filtres.mode_stats == 2) {
            afficher_ligne_pyramide(noeud, total_global, filtres);
        } else {
            afficher_ligne_types(noeud, total_global, filtres);
        }
    }

    printf("========================================================================================\n");
}

int lire_choix(const char *message, int min, int max) {
    char buf[128];
    int val;
    while (1) {
        printf("%s", message);
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            return -1;
        }
        if (sscanf(buf, " %d", &val) == 1 && val >= min && val <= max) {
            return val;
        }
        printf("Choix invalide (%d a %d).\n", min, max);
    }
}

void menu_interactif(ListeAges *liste) {
    if (liste == NULL) {
        return;
    }

    FiltresAge filtres_init = { 2, 0, 0 };
    afficher_resultats_age(liste, filtres_init);

    while (1) {
        printf("\n1 -> Filtrer / changer de mode\n");
        printf("0 -> Quitter\n");

        int action = lire_choix("Choix : ", 0, 1);
        if (action <= 0) {
            break;
        }

        FiltresAge filtres;
        printf("Mode (1 = type d'usager, 2 = pyramide H/F) : ");
        filtres.mode_stats = lire_choix("", 1, 2);
        if (filtres.mode_stats == -1) {
            break;
        }

        printf("Type (0 = tous, 1 = conducteur, 2 = passager, 3 = pieton) : ");
        filtres.filtre_type = lire_choix("", 0, 3);
        if (filtres.filtre_type == -1) {
            break;
        }

        printf("Genre (0 = tous, 1 = homme, 2 = femme, 3 = autre) : ");
        filtres.filtre_genre = lire_choix("", 0, 3);
        if (filtres.filtre_genre == -1) {
            break;
        }

        afficher_resultats_age(liste, filtres);
    }
}

void mainAge_data(char* nom_fichier) {

    CSV *fichier_csv = csvOuvreLecture(nom_fichier);
    ListeAges liste;
    initialiser_liste_ages(&liste);

    charger_ages_csv(fichier_csv, &liste);
    menu_interactif(&liste);

    liberer_liste_ages(&liste);
    csvFerme(fichier_csv);
}
