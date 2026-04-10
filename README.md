# Coursework

Projets réalisés pendant ma première année de BUT Informatique à l'IUT de Caen (2025-2026). Ce dépôt regroupe les travaux rendus et notés dans les UE de programmation C, Java et bases de données.

Tous les projets ont été écrits à la main dans le cadre des cours. Quand une bibliothèque a été fournie par les enseignants (`board.h`, `ppm.h`, `pile.h`), c'est indiqué explicitement dans le README du projet concerné.

## Organisation

```
.
├── c/      projets en C
├── java/   projets en Java (POO)
└── sql/    bases de données relationnelles
```

## Projets en C — [`c/`](c)

| Projet | Domaine |
|---|---|
| [`jeu-plateau`](c/jeu-plateau) | Interface en ligne de commande pour un jeu de plateau 6×6 à deux joueurs, couleurs ANSI, phases placement/jeu *(SAE 1.03)* |
| [`sudoku`](c/sudoku) | Jeu de Sudoku en ligne de commande, validation des règles et protection des cases pré-remplies |
| [`traitement-images-ppm`](c/traitement-images-ppm) | Filtres sur images PPM : niveaux de gris, négatif, canal rouge, luminosité |
| [`structures-et-tri`](c/structures-et-tri) | Génération et tri de personnes (nom, prénom, date) avec tri par sélection générique |
| [`pile-parentheses-palindromes`](c/pile-parentheses-palindromes) | Vérification de parenthésage et détection de palindromes via une pile |
| [`manipulation-fichiers`](c/manipulation-fichiers) | Manipulation de chaînes et lecture de fichiers texte sans `string.h` |

Concepts travaillés : pointeurs, allocation mémoire, structures, fichiers, algorithmes de base, découpage en modules (`.h` / `.c`).

## Projets en Java — [`java/`](java)

Six projets courts qui illustrent chacun un concept de programmation orientée objet : héritage, interfaces multiples, exceptions custom, polymorphisme, collections, et une application JavaFX. Détails dans [`java/README.md`](java/README.md).

Concepts travaillés : classes et héritage, interfaces et classes abstraites, exceptions, énumérations, collections, JavaFX, JUnit.

## Projets SQL — [`sql/`](sql)

| Projet | Contenu |
|---|---|
| [`sql/`](sql) | Schéma relationnel d'un système de gestion d'enseignement (15 tables), données d'exemple et 6 requêtes complexes |

Concepts travaillés : modélisation relationnelle, contraintes d'intégrité, jointures, agrégats, sous-requêtes.

## À propos

Ce dépôt est un cahier de travail d'étudiant, pas un portfolio de projets finis. L'objectif est de garder une trace lisible de ce que j'ai appris et de rendre le code facilement consultable. Certains projets sont volontairement simples : ils servent à pratiquer un concept précis plutôt qu'à livrer un produit.

---

**Enzo Buchaillat** — BUT Informatique — IUT de Caen
📧 buchaillatenzo@gmail.com · [GitHub](https://github.com/EnzoBuchaillat)
