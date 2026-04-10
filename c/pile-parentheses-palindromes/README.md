# Pile en C — Parenthésage et palindromes

Utilisation d'une structure de pile pour résoudre deux problèmes classiques qui illustrent bien l'intérêt des piles en algorithmique.

## Problèmes résolus

### 1. Vérification de parenthésage

Vérifie qu'une expression mathématique est correctement parenthésée en tenant compte des trois types de délimiteurs : `()`, `[]` et `{}`.

**Algorithme** : parcours caractère par caractère ; chaque ouvrante est empilée, chaque fermante doit correspondre au sommet de la pile. L'expression est valide si la pile est vide à la fin.

**Exemples** :
- `([{}])` → OK
- `((a + b)` → INCORRECT (pile non vide à la fin)
- `[a + (b * c})]` → INCORRECT (types ne correspondent pas)

### 2. Détection de palindromes

Vérifie si un mot se lit de la même façon dans les deux sens.

**Algorithme** : empiler la première moitié du mot, puis dépiler en comparant avec la seconde moitié.

**Exemples** :
- `kayak`, `radar`, `ressasser` → palindromes
- `bonjour`, `abcd` → pas des palindromes

## Compilation et exécution

```bash
gcc -Wall -Wextra -o parenthesage main.c pile.c
./parenthesage
```

## Structure du projet

- `pile.h` — interface de la pile de caractères (fournie par l'IUT)
- `pile.c` — implémentation de la pile (fournie par l'IUT)
- `main.c` — vérification de parenthésage et détection de palindromes (ma contribution)

## Concepts démontrés

- Utilisation d'une structure de données (pile LIFO)
- Séparation interface / implémentation (.h / .c)
- Algorithmes classiques basés sur pile
- Tests unitaires inline dans le main

## Contexte

TP réalisé en première année de BUT Informatique à l'IUT de Caen. La pile (`pile.h` / `pile.c`) a été fournie par l'enseignant, le fichier `main.c` qui implémente le parenthésage et les palindromes est mon travail.
