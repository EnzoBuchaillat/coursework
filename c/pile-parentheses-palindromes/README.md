# Pile en C — parenthésage et palindromes

Deux problèmes classiques résolus avec une pile LIFO.

## Vérification de parenthésage

Parcours d'une expression caractère par caractère : chaque ouvrante est empilée, chaque fermante doit correspondre au sommet de la pile. L'expression est valide si la pile est vide à la fin. Gère les trois types de délimiteurs `()`, `[]` et `{}`.

Exemples :
- `([{}])` → OK
- `((a + b)` → incorrect (pile non vide à la fin)
- `[a + (b * c})]` → incorrect (types qui ne correspondent pas)

## Détection de palindromes

On empile la première moitié du mot, puis on dépile en comparant avec la seconde moitié.

Exemples : `kayak`, `radar`, `ressasser` sont des palindromes ; `bonjour`, `abcd` n'en sont pas.

## Structure

- `pile.h` / `pile.c` — pile de caractères fournie par l'IUT
- `main.c` — parenthésage et palindromes (ma contribution)

## Compilation

```bash
gcc -Wall -Wextra -o parenthesage main.c pile.c
./parenthesage
```
