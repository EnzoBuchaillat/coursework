# Projets Java — POO

Six projets Java écrits en TP et TD, chacun centré sur un concept de programmation orientée objet.

## Les projets

| Dossier | Concepts |
|---|---|
| [`jeu-bataille-cartes`](jeu-bataille-cartes) | Héritage, énums, exceptions custom, collections |
| [`supermarche-interfaces`](supermarche-interfaces) | Interfaces multiples (Pesable, Comptable), polymorphisme |
| [`reservation-salles`](reservation-salles) | Exceptions custom, énums, logique métier |
| [`animaux-polymorphisme`](animaux-polymorphisme) | Hiérarchie de classes, `instanceof`, downcasting |
| [`gestion-courges`](gestion-courges) | Polymorphisme, collections, méthodes statiques |
| [`app-bancaire-javafx`](app-bancaire-javafx) | JavaFX (GUI), événements, CSS, exceptions |

## Compilation

Chaque projet a son propre dossier `src/`. Pour compiler :

```bash
cd <nom-du-projet>/src
javac *.java
java Main
```

(Pour `gestion-courges`, la classe principale est `Ferme`.)

L'app bancaire utilise Maven :

```bash
cd app-bancaire-javafx
mvn javafx:run
```
