#include "../headers/age_data.h"



// Initialise la liste chainee et le tableau d'acces direct par age a NULL
void initialiser_liste_ages(ListeAges *liste) {
    if (liste == NULL) {
        return;
    }
    liste->tete = NULL;
    for (int i = 0; i < AGE_MAX; i++) {
        liste->par_age[i] = NULL;
    }
}

// Alloue et initialise un nouveau noeud pour un age donne
NoeudAge *creer_noeud_age(int age) {
    NoeudAge *noeud = (NoeudAge *)malloc(sizeof(NoeudAge));
    if (noeud == NULL) {
        printf(ROUGE "  ❗ Erreur d'allocation  " REINIT);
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

// Ajoute une victime dans le noeud de son age (via le tableau) et cree le noeud en tete si besoin
void inserer_victime_age(ListeAges *liste, int age, int type_usager, int genre_csv) {
    if (liste == NULL || age < 0 || age >= AGE_MAX || type_usager < 1 || type_usager > 3) {
        return;
    }
    if (genre_csv != 1 && genre_csv != 2) {
        return;
    }

    NoeudAge *noeud = liste->par_age[age];

    if (noeud == NULL) {
        noeud = creer_noeud_age(age);
        noeud->suivant = liste->tete;
        liste->tete = noeud;
        liste->par_age[age] = noeud;
    }

    noeud->total++;
    noeud->types[type_usager]++;
    noeud->genres[genre_csv]++;
    noeud->croise[type_usager][genre_csv]++;
}

// Libere tous les noeuds de la liste chainee et remet le tableau par_age a NULL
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

// Lit toutes les lignes du CSV, calcule l'age et remplit la structure des ages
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
        if (genre != 1 && genre != 2) {
            continue;
        }

        inserer_victime_age(liste, age, type_usager, genre);
        victimes_ajoutees++;

        printChargement(fichier_csv);
    }

    printf("Chargement terminé : %lld lignes lues, %lld victimes analysees.\n",
           lignes_lues, victimes_ajoutees);
}

// Retourne l'effectif d'un noeud selon les filtres de type d'usager et de genre actifs
long long compter_noeud(const NoeudAge *noeud, int filtre_type, int filtre_genre) {
    if (noeud == NULL) {
        return 0;
    }
    if (filtre_type > 0 && filtre_genre > 0) {
        return noeud->croise[filtre_type][filtre_genre];
    }
    if (filtre_type > 0) {
        if (filtre_genre == 1 || filtre_genre == 2) {
            return noeud->croise[filtre_type][filtre_genre];
        }
        return noeud->types[filtre_type];
    }
    if (filtre_genre > 0) {
        return noeud->genres[filtre_genre];
    }
    return noeud->total;
}

// Calcule le nombre total de victimes correspondant aux filtres selectionnes
long long calculer_total_filtre(const ListeAges *liste, FiltresAge filtres) {
    long long total = 0;
    for (int age = 0; age < AGE_MAX; age++) {
        total += compter_noeud(liste->par_age[age], filtres.filtre_type, filtres.filtre_genre);
    }
    return total;
}

// Trouve le pourcentage maximum pour un cote de la pyramide (1 = Hommes, 2 = Femmes)
double calculer_max_cote_pyramide(const ListeAges *liste, FiltresAge filtres, long long total_global, int cote_genre) {
    if (liste == NULL || total_global <= 0) {
        return 0.0;
    }
    if ((cote_genre == 1 && filtres.filtre_genre == 2) ||
        (cote_genre == 2 && filtres.filtre_genre == 1)) {
        return 0.0;
    }

    double max_pct = 0.0;
    for (int age = 0; age < AGE_MAX; age++) {
        const NoeudAge *noeud = liste->par_age[age];
        if (noeud == NULL) {
            continue;
        }
        long long nb = compter_noeud(noeud, filtres.filtre_type, cote_genre);
        double pct = (nb * 100.0) / (double)total_global;
        if (pct > max_pct) {
            max_pct = pct;
        }
    }
    return max_pct;
}

// Trouve le pourcentage maximum dans le mode d'affichage par type d'usager
double calculer_max_types(const ListeAges *liste, FiltresAge filtres, long long total_global) {
    if (liste == NULL || total_global <= 0) {
        return 0.0;
    }

    double max_pct = 0.0;
    int debut = 1;
    int fin = 3;
    if (filtres.filtre_type != 0) {
        debut = filtres.filtre_type;
        fin = filtres.filtre_type;
    }

    for (int age = 0; age < AGE_MAX; age++) {
        const NoeudAge *noeud = liste->par_age[age];
        if (noeud == NULL) {
            continue;
        }
        for (int t = debut; t <= fin; t++) {
            long long nb = compter_noeud(noeud, t, filtres.filtre_genre);
            double pct = (nb * 100.0) / (double)total_global;
            if (pct > max_pct) {
                max_pct = pct;
            }
        }
    }
    return max_pct;
}

// Convertit un pourcentage en nombre de '#' (entre 0 et 20) avec le facteur k du cote
int pourcentage_vers_diezes_k(double pct, double k) {
    if (pct <= 0.0 || k <= 0.0) {
        return 0;
    }
    int nb = (int)(pct / k + 0.5);
    if (nb == 0) {
        nb = 1;
    }
    if (nb > MAX_DIEZES) {
        nb = MAX_DIEZES;
    }
    return nb;
}

// Affiche le bloc Hommes aligne vers le centre avec espaces, '#' et pourcentage
void afficher_bloc_homme(long long nb, double pct, double k_h) {
    int d = pourcentage_vers_diezes_k(pct, k_h);
    int espaces = MAX_DIEZES - d;

    printf(GRAS_CYAN);
    printf("(%7lld) %5.1f%%   ", nb, pct);
    
    for (int i = 0; i < espaces; i++) {
        putchar(' ');
    }
    for (int i = 0; i < d; i++) {
        putchar('#');
    }
    printf(REINIT);
}

// Affiche le bloc Femmes partant du centre avec '#', espaces et pourcentage
void afficher_bloc_femme(long long nb, double pct, double k_f) {
    int d = pourcentage_vers_diezes_k(pct, k_f);
    int espaces = MAX_DIEZES - d;

    printf(GRAS_MAGENTA);
    for (int i = 0; i < d; i++) {
        putchar('#');
    }
    for (int i = 0; i < espaces; i++) {
        putchar(' ');
    }
    printf(" %5.1f%% (%7lld)", pct, nb);
    printf(REINIT);
}

// Affiche une ligne complete de la pyramide (Hommes || Age || Femmes)
void afficher_ligne_pyramide(const NoeudAge *noeud, long long total_global, FiltresAge filtres, double k_h, double k_f) {
    long long hommes = 0;
    if (filtres.filtre_genre != 2) {
        hommes = compter_noeud(noeud, filtres.filtre_type, 1);
    }

    long long femmes = 0;
    if (filtres.filtre_genre != 1) {
        femmes = compter_noeud(noeud, filtres.filtre_type, 2);
    }

    if (hommes == 0 && femmes == 0) {
        return;
    }

    double pct_h = (hommes * 100.0) / (double)total_global;
    double pct_f = (femmes * 100.0) / (double)total_global;

    afficher_bloc_homme(hommes, pct_h, k_h);
    printf(GRAS_JAUNE" || %3d ans || "REINIT, noeud->age);
    afficher_bloc_femme(femmes, pct_f, k_f);
    putchar('\n');
}

// Affiche les statistiques d'un age detaillees par type d'usager
void afficher_ligne_types(const NoeudAge *noeud, long long total_global, FiltresAge filtres, double k) {
    const char *noms[4] = { "", "Conducteur", "Passager", "Piéton" };
    int debut = 1;
    int fin = 3;
    if (filtres.filtre_type != 0) {
        debut = filtres.filtre_type;
        fin = filtres.filtre_type;
    }

    long long total_age = 0;
    for (int t = debut; t <= fin; t++) {
        total_age += compter_noeud(noeud, t, filtres.filtre_genre);
    }
    if (total_age == 0) {
        return;
    }

    printf(GRAS_JAUNE"\n  Âge %2d ans\n"REINIT, noeud->age);
    for (int t = debut; t <= fin; t++) {
        long long nb = compter_noeud(noeud, t, filtres.filtre_genre);
        double pct = (nb * 100.0) / (double)total_global;
        int d = pourcentage_vers_diezes_k(pct, k);
        
        printf(GRAS_CYAN);
        printf("    %-10s || ", noms[t]);
        for (int i = 0; i < d; i++) {
            putchar('#');
        }
        for (int i = d; i < MAX_DIEZES; i++) {
            putchar(' ');
        }
        printf(" %5.1f%% (%4lld)\n", pct, nb);
        printf(REINIT);
    }
}

// Calcule les facteurs k et affiche toute la pyramide ou les stats par type
void afficher_resultats_age(const ListeAges *liste, FiltresAge filtres) {
    if (liste == NULL) {
        return;
    }

    long long total_global = calculer_total_filtre(liste, filtres);
    if (total_global == 0) {
        printf("\n  ❓ Aucune victime ne correspond à ces filtres.\n");
        return;
    }

    double max_h = calculer_max_cote_pyramide(liste, filtres, total_global, 1);
    double max_f = calculer_max_cote_pyramide(liste, filtres, total_global, 2);

    double k_h = 1.0;
    if (max_h > 0.0) {
        k_h = max_h / (double)MAX_DIEZES;
    }

    double k_f = 1.0;
    if (max_f > 0.0) {
        k_f = max_f / (double)MAX_DIEZES;
    }

    double max_types = calculer_max_types(liste, filtres, total_global);
    double k_types = 1.0;
    if (max_types > 0.0) {
        k_types = max_types / (double)MAX_DIEZES;
    }

    printf(GRAS_VERT"\n  ✦ ─────────────────────────────────────────────────────────────────────────────────── ✦\n\n"REINIT);

    if (filtres.mode_stats == 2) {
        printf(GRAS_VERT"\tPYRAMIDE DES ÂGES | k_H=%.2f%% (max %.1f%%) | k_F=%.2f%% (max %.1f%%) | Total:%lld\n"REINIT,
               k_h, max_h, k_f, max_f, total_global);
        printf(GRAS_VERT"\n  ✦ ─────────────────────────────────────────────────────────────────────────────────── ✦\n\n"REINIT);
        printf(GRAS_JAUNE"             HOMMES (%%)                 ||   AGE   ||            FEMMES (%%)             \n");
        printf("-------------------------------------------------------------------------------------------\n"REINIT);
    } else {
        printf(GRAS_VERT"REPARTITION PAR TYPE | k=%.2f%% (max %.1f%% = %d '#') | Total : %lld\n"REINIT,
               k_types, max_types, MAX_DIEZES, total_global);
        printf(GRAS_VERT"\n ✦ ─────────────────────────────────────────────────────────────────────────────────── ✦\n\n"REINIT);
    }

    for (int age = 0; age < AGE_MAX; age++) {
        const NoeudAge *noeud = liste->par_age[age];
        if (noeud == NULL) {
            continue;
        }
        if (filtres.mode_stats == 2) {
            afficher_ligne_pyramide(noeud, total_global, filtres, k_h, k_f);
        } else {
            afficher_ligne_types(noeud, total_global, filtres, k_types);
        }
    }

    printf(GRAS_VERT"\n  ✦ ─────────────────────────────────────────────────────────────────────────────────── ✦\n\n"REINIT);
}

// Lit et valide un choix entier compris entre min et max sur l'entree standard
int lire_choix(const char *message, int min, int max) {
    int val;
    while (1) {
        printf("%s", message);
		
        if (scanf("%d", &val) == 1 && val >= min && val <= max) {
			videBuffer();
            return val;
        }
		videBuffer();
        printf(ROUGE "  ❓ Choix invalide (%d a %d) \n"REINIT, min, max);
    }
}

// Gere l'affichage initial puis la boucle des filtres interactifs
void menu_interactif(ListeAges *liste) {
    if (liste == NULL) {
        return;
    }

    FiltresAge filtres_init = { 2, 0, 0 };
    afficher_resultats_age(liste, filtres_init);

    while (1) {
        printf("\n1 -> Filtrer / Changer de mode\n");
        printf("0 -> Quitter\n");

        int action = lire_choix("❓ Choix : ", 0, 1);
        if (action <= 0) {
            break;
        }

        FiltresAge filtres;
        printf(" 🌐 Mode (1 = Type d'usager, 2 = Pyramide H/F) : ");
        filtres.mode_stats = lire_choix("", 1, 2);
        if (filtres.mode_stats == -1) {
            break;
        }

        printf(" 🚕 Type (0 = Tous, 1 = Conducteur, 2 = Passager, 3 = Piéton) : ");
        filtres.filtre_type = lire_choix("", 0, 3);
        if (filtres.filtre_type == -1) {
            break;
        }

        printf("♂️♀️ Genre (0 = Tous, 1 = Homme, 2 = Femme) : ");
        filtres.filtre_genre = lire_choix("", 0, 2);
        if (filtres.filtre_genre == -1) {
            break;
        }
		
		clrscr();
		printModeActuel("AGE DATA");
        afficher_resultats_age(liste, filtres);
    }
}

// Lance le chargement du CSV, le menu et la liberation memoire
void mainAge_data(char *nom_fichier) {
	printModeActuel("AGE DATA");
    CSV *fichier_csv = csvOuvreLecture(nom_fichier);
    ListeAges liste;
    initialiser_liste_ages(&liste);

    charger_ages_csv(fichier_csv, &liste);
    menu_interactif(&liste);

    liberer_liste_ages(&liste);
    csvFerme(fichier_csv);
}
