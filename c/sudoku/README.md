# Sudoku en C

Un jeu de Sudoku en ligne de commande écrit en C. Le joueur remplit une grille 9x9 classique en respectant les règles du Sudoku : chaque chiffre de 1 à 9 doit apparaître une et une seule fois par ligne, colonne et bloc 3x3.

## Fonctionnalités

- Grille de départ pré-remplie (grille d'exemple connue)
- Affichage formaté avec en-têtes de colonnes et séparateurs de blocs 3x3
- Cases vides affichées avec un point (`.`) pour plus de lisibilité
- Vérification automatique de la validité de chaque coup (ligne, colonne, bloc)
- Protection des cases pré-remplies (impossibles à modifier)
- Compteur de coups joués
- Saisie sécurisée (pas de boucle infinie si l'utilisateur tape une lettre)
- Option pour quitter à tout moment avec `q`

## Compilation et exécution

```bash
gcc -Wall -Wextra -o sudoku sudoku.c
./sudoku
```

## Concepts C utilisés

- Tableaux 2D statiques
- Fonctions avec paramètres tableaux
- Gestion sécurisée de l'entrée utilisateur (`fgets` + `sscanf`)
- Constantes avec `#define`
- Découpage en fonctions avec mots-clés `static`

## Contexte

Projet personnel réalisé en première année de BUT Informatique à l'IUT de Caen.
