# Manipulation de chaînes et fichiers en C

Exercice C sur la manipulation de chaînes de caractères et la lecture de fichiers texte ligne par ligne, sans utiliser les fonctions de la bibliothèque `string.h` pour la comparaison.

## Ce que fait le programme

- Crée un fichier `donnees.txt` avec quelques lignes de texte
- Lit la première ligne d'un fichier en utilisant `fgetc` caractère par caractère
- Implémente sa propre fonction `sont_egales` pour comparer deux chaînes
- Recherche si une ligne donnée apparaît dans un fichier
- Vérifie qu'un ensemble de lignes sont toutes présentes dans le fichier

## Compilation et exécution

```bash
gcc -Wall -Wextra -o manipulation manipulation_fichiers.c
./manipulation
```

## Concepts C démontrés

- Lecture de fichiers caractère par caractère avec `fgetc` et `fopen`
- Gestion du retour chariot (`\n`) pour détecter les fins de ligne
- Fonction récursive ou itérative pour comparer des chaînes sans `strcmp`
- Gestion des terminaisons de chaîne avec `'\0'`
- `rewind` pour relire un fichier depuis le début

## Contexte

TP réalisé en première année de BUT Informatique à l'IUT de Caen.
