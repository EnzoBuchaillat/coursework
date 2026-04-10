# Sudoku en C

Un Sudoku 9×9 jouable en ligne de commande. Chaque chiffre de 1 à 9 doit apparaître une seule fois par ligne, colonne et bloc 3×3.

## Fonctionnalités

- Grille de départ pré-remplie, cases vides affichées avec `.`
- Validation automatique de chaque coup (ligne, colonne, bloc)
- Protection des cases pré-remplies (impossibles à modifier)
- Compteur de coups joués
- Saisie sécurisée : pas de boucle infinie si l'utilisateur tape une lettre
- Option `q` pour quitter à tout moment

## Compilation

```bash
gcc -Wall -Wextra -o sudoku sudoku.c
./sudoku
```
