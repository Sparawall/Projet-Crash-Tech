# Crash Tech

Programme en C qui affiche des statistiques sur les accidents de la route en France (2005-2024).

Auteurs : Lucas POIRIER, Aïda GUEYE, Shazia ABDOULRAHIMANE

## Compilation

Une fois le fichier ZIP téléchargé dans le dossier Téléchargements, ouvrir un terminal et taper :

```bash
cd ~/Téléchargements
unzip Projet-Crash-Tech-main.zip
cd "Projet-Crash-Tech-main/Crash Tech"
make
```

## Lancement

```bash
./crashTech year_data  cy_crash_tech_small2_shuffled.csv
./crashTech age_data   cy_crash_tech_small2_shuffled.csv
./crashTech crash_data cy_crash_tech_small2_shuffled.csv
```

Le fichier CSV doit être dans le dossier `donne CSV`.

## Utilisation

- **year_data** : taper une année (2005 à 2024). `0` pour quitter.
- **age_data** : affiche la pyramide des âges. `1` pour filtrer, `0` pour quitter.
- **crash_data** : taper l'année et le numéro de l'accident (ex. `2005 1`). `0 0` pour quitter.
