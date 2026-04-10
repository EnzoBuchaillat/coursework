# Structures et tri en C

Programme C qui génère aléatoirement un tableau de personnes (nom, prénom, date de naissance) et les trie selon différents critères à l'aide d'un tri par sélection générique.

## Ce que fait le programme

1. Génère 20 personnes avec des noms et prénoms pseudo-aléatoires et des dates de naissance entre 1950 et 2005
2. Affiche le tableau généré
3. Trie par nom (alphabétique, avec le prénom comme critère secondaire)
4. Trie par date de naissance (chronologique)

## Compilation et exécution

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

## Concepts C démontrés

- **Structures imbriquées** : `struct personne` contient un `struct date`
- **Tri générique par pointeur sur fonction** : une seule fonction `tri_selection` qui accepte un comparateur en paramètre, permet de trier selon plusieurs critères sans dupliquer le code
- **Génération pseudo-aléatoire** : noms par alternance de consonnes et voyelles, dates valides en tenant compte du nombre de jours par mois
- **Utilisation de `strcmp`** pour la comparaison lexicographique

## Contexte

TP réalisé en première année de BUT Informatique à l'IUT de Caen.
