# Structures et tri en C

TP qui génère un tableau de 20 personnes (nom, prénom, date de naissance) et les trie par différents critères avec un tri par sélection générique.

## Ce que fait le programme

1. Génère 20 personnes avec des noms pseudo-aléatoires et des dates de naissance entre 1950 et 2005
2. Affiche le tableau généré
3. Trie par nom (alphabétique, prénom en critère secondaire)
4. Trie par date de naissance (chronologique)

Le tri est écrit une seule fois et prend un pointeur sur fonction en comparateur, ce qui évite de dupliquer la boucle de tri pour chaque critère.

## Compilation

```bash
gcc -Wall -Wextra -o tri tri_personnes.c
./tri
```

## Exemple de sortie

```
--- Personnes generees ---
  Bufomo     Geno        19/02/1993
  Sysa       Jede        19/09/1991
  Kypy       Fuju        18/11/2003
  ...

--- Triees par nom (alphabetique) ---
  Bycu       Myby        22/07/1987
  Bufomo     Geno        19/02/1993
  Gedyfu     Jepe        02/06/1986
  ...

--- Triees par date de naissance (chronologique) ---
  Rome       Reveja      24/02/1984
  Sebo       Mita        09/01/1986
  ...
```
