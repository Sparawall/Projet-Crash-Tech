# Crash Tech

Programme en C qui affiche des statistiques sur les accidents de la route en France (2005-2024).

Auteurs : Lucas POIRIER, Aïda GUEYE, Shazia ABDOULRAHIMANE

## Avant de commencer

1. Dézipper le fichier `Projet-Crash-Tech-main.zip`  
2. Placer le fichier CSV à utiliser dans le dossier `Projet-Crash-Tech-main/Crash Tech/donne CSV/`. Le fichier `cy_crash_tech_small2_shuffled.csv` s'y trouve déjà.

## Compilation

Ouvrir un terminal dans le dossier où se trouve le dossier dézippé et taper :

```bash
cd "Projet-Crash-Tech-main/Crash Tech"
make
```

## Lancement

```bash
./crashTech YEAR_DATA  cy_crash_tech_small2_shuffled.csv
./crashTech AGE_DATA   cy_crash_tech_small2_shuffled.csv
./crashTech CRASH_DATA cy_crash_tech_small2_shuffled.csv
```

Le fichier CSV doit être dans le dossier `donne CSV`.

## Utilisation

**YEAR_DATA**
- Entrer une année entre 2005 et 2024 (ex. `2017`) pour afficher ses statistiques.
- Entrer `0` pour quitter.

**AGE_DATA**
- La pyramide des âges s'affiche au lancement.
- Entrer `1` pour changer l'affichage, puis répondre aux trois questions :
  - Mode : `1` = par type d'usager, `2` = pyramide hommes/femmes
  - Type : `0` = tous, `1` = conducteur, `2` = passager, `3` = piéton
  - Genre : `0` = tous, `1` = homme, `2` = femme
- Entrer `0` pour quitter.

**CRASH_DATA**
- Entrer l'année et l'identifiant de l'accident, séparés par un espace (ex. `2005 1`).
- Entrer `0 0` pour quitter.
