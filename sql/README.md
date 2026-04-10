# Base de données — Gestion d'enseignement

Schéma de base de données SQL modélisant le système d'information d'un établissement d'enseignement : étudiants, enseignants, formations, cours, évaluations et campus.

## Contenu

- `schema.sql` — structure de la base (15 tables, clés primaires, clés étrangères, index)
- `insertions.sql` — jeu de données d'exemple (étudiants, enseignants, notes...)
- `requetes.sql` — 6 requêtes SQL complexes (jointures, agrégats, tri)

## Modèle de données

Les 15 tables couvrent :
- **ENS_ETUDIANT** — fiche étudiant
- **ENS_ENSEIGNANT** + **ENS_CATEGORIE** — enseignants et leurs catégories (MCF, PRAG...)
- **ENS_FORMATION** — diplômes proposés (BUT, Licence...)
- **ENS_MATIERE** + **ENS_COURS** — matières et cours associés
- **ENS_CAMPUS** — sites physiques de l'établissement
- **ENS_EVALUER** — notes des étudiants
- **ENS_INSCRIRE** — inscription étudiant → formation
- **ENS_DISPENSER** — enseignant → cours
- **ENS_PROPOSER** — formation → cours (avec coefficient et durée)
- **ENS_SITUER** — formation → campus
- **ENS_AVOIR** + **ENS_CHARGE_ADMIN** — charges administratives des enseignants
- **ENS_BINOME** — binômes d'étudiants pour les TPs

## Exécution

Avec MySQL ou MariaDB :

```bash
mysql -u root -p < schema.sql
mysql -u root -p < insertions.sql
mysql -u root -p < requetes.sql
```

## Exemples de requêtes

Le fichier `requetes.sql` contient des exemples variés :
- Liste des étudiants d'une formation
- Moyenne par étudiant avec `AVG` et `GROUP BY`
- Moyenne par matière
- Nombre de cours dispensés par enseignant
- Étudiants ayant réussi (note ≥ 10)
- Volume horaire total par formation

## Concepts SQL démontrés

- Modélisation relationnelle (MLR)
- Contraintes d'intégrité (clés primaires, clés étrangères composites)
- Index secondaires pour optimiser les jointures
- Jointures multiples (`JOIN`, `LEFT JOIN`)
- Fonctions d'agrégation (`AVG`, `COUNT`, `SUM`)
- Groupement et filtrage (`GROUP BY`, `HAVING`, `WHERE`)

## Contexte

TP réalisé en première année de BUT Informatique à l'IUT de Caen.
