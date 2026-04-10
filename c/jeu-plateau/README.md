# Jeu de plateau — SAE 1.03

Interface utilisateur d'un jeu de plateau à deux joueurs développée dans le cadre de la SAE 1.03 de première année de BUT Informatique.

## À propos du projet

Le jeu oppose deux joueurs (NORD et SUD) sur une grille 6×6. Chaque joueur doit amener une de ses pièces dans le but adverse. Les pièces ont trois tailles différentes (1, 2, 3) qui déterminent le nombre de pas qu'elles peuvent faire à chaque tour.

## Mon travail dans ce projet

**Ma contribution** : le fichier `src/main.c` — l'intégralité de l'interface utilisateur en ligne de commande.

**Ce que j'ai implémenté :**
- Affichage coloré du plateau avec des codes ANSI (couleurs de fond, surbrillance de la sélection, distinction visuelle des buts)
- Phase de placement des pièces (chaque joueur place 6 pièces en alternance)
- Phase de jeu avec gestion des mouvements dans 4 directions
- Détection des règles : ligne obligatoire après un mouvement, interdiction de demi-tour, option d'échange sur contact, but uniquement au dernier pas
- Gestion complète du flux de jeu jusqu'à la victoire
- Gestion des sons (cross-platform macOS/Linux)

## Code fourni par le prof

Le moteur de jeu (`src/board.h` et `board.c`) a été fourni par **Paul Dorbec** (enseignant à l'IUT Grand Ouest Normandie, département informatique). Il contient les règles métier du jeu. Je n'ai pas modifié ce fichier.

Le fichier `board.c` n'est pas inclus dans ce dépôt pour respecter le droit d'auteur de l'enseignant. Pour compiler le projet, il faut se procurer ce fichier via l'IUT.

## Compilation

Une fois `board.c` disponible dans le dossier `src/` :

```bash
gcc -Wall -Wextra -o jeu src/main.c src/board.c
./jeu
```

## Concepts démontrés

- Interface utilisateur en ligne de commande avec couleurs ANSI
- Gestion de l'état d'un jeu complexe
- Utilisation d'une bibliothèque externe (board.h)
- Gestion des entrées utilisateur et des erreurs
- Structures et énumérations en C
- Conditionnels sur la plateforme (`__APPLE__`)
