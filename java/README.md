# Projets Java — Programmation Orientée Objet

Ensemble de projets Java réalisés en première année de BUT Informatique à l'IUT de Caen. Chaque projet met l'accent sur un concept POO différent.

## Les projets

| Dossier | Concepts démontrés |
|---|---|
| [`jeu-bataille-cartes`](jeu-bataille-cartes) | Héritage, énums, exceptions custom, collections |
| [`supermarche-interfaces`](supermarche-interfaces) | Interfaces multiples (Pesable, Comptable), héritage, polymorphisme |
| [`reservation-salles`](reservation-salles) | Exceptions custom, énums, logique métier |
| [`animaux-polymorphisme`](animaux-polymorphisme) | Hiérarchie de classes, interfaces, `instanceof`, downcasting |
| [`gestion-courges`](gestion-courges) | Polymorphisme, collections, méthodes statiques |
| [`app-bancaire-javafx`](app-bancaire-javafx) | JavaFX (GUI), gestion d'événements, CSS, exceptions |

## Compilation

Chaque projet est dans son propre dossier `src/`. Pour compiler l'un d'eux :

```bash
cd <nom-du-projet>/src
javac *.java
java Main
```

(ou `Ferme` pour `gestion-courges`)

Pour `app-bancaire-javafx`, utiliser Maven :

```bash
cd app-bancaire-javafx
mvn javafx:run
```

## Concepts Java travaillés sur l'ensemble

- Classes, héritage et polymorphisme
- Interfaces et classes abstraites
- Exceptions custom (extension de `Exception`)
- Énumérations avec méthodes
- Collections (`ArrayList`, `List`)
- Encapsulation (getters/setters, visibilité)
- JavaFX pour l'interface graphique
- Tests avec JUnit (vu en TP)

## Contexte

Projets issus des TP et TD de l'UE de programmation Java en BUT Informatique 1A.
