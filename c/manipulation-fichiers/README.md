# Manipulation de chaînes et fichiers en C

TP qui manipule des chaînes de caractères et lit des fichiers texte sans utiliser `string.h`.

## Ce que fait le programme

Il crée un fichier `donnees.txt`, le lit caractère par caractère avec `fgetc`, réimplémente une fonction `sont_egales` pour comparer deux chaînes sans `strcmp`, et vérifie qu'une liste de lignes est bien présente dans le fichier.

## Compilation

```bash
gcc -Wall -Wextra -o manipulation manipulation_fichiers.c
./manipulation
```
