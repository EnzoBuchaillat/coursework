# Jeu de plateau — SAE 1.03

Interface en ligne de commande d'un jeu de plateau à deux joueurs, écrite en C pour la SAE 1.03 de première année de BUT Informatique.

## Le jeu

Deux joueurs (NORD et SUD) s'affrontent sur une grille 6×6. Chaque joueur doit amener une de ses pièces dans le but adverse. Les pièces ont trois tailles (1, 2, 3) qui fixent le nombre de pas qu'elles peuvent faire à chaque tour.

## Ma contribution

Le fichier `src/main.c` contient toute l'interface utilisateur. J'y ai écrit l'affichage du plateau en couleurs ANSI, la phase de placement des pièces, la phase de jeu avec les mouvements dans quatre directions, et les règles à vérifier (ligne obligatoire après un déplacement, pas de demi-tour, échange sur contact, but uniquement sur le dernier pas). La gestion des sons est cross-platform macOS/Linux.

Le moteur de jeu (`src/board.h` et `board.c`) a été fourni par **Paul Dorbec** (IUT Grand Ouest Normandie). Je n'ai pas touché à ce fichier. `board.c` n'est pas dans le dépôt par respect pour le droit d'auteur du prof ; il faut se le procurer via l'IUT pour compiler.

## Compilation

Une fois `board.c` dans `src/` :

```bash
gcc -Wall -Wextra -o jeu src/main.c src/board.c
./jeu
```
