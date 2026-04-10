# Base de données — gestion d'enseignement

Schéma SQL d'un système d'information d'établissement : étudiants, enseignants, formations, cours, évaluations, campus.

## Contenu

- `schema.sql` — 15 tables avec clés primaires, clés étrangères et index
- `insertions.sql` — jeu de données d'exemple
- `requetes.sql` — 6 requêtes SQL avec jointures et agrégats

## Les 15 tables

Entités principales : `ENS_ETUDIANT`, `ENS_ENSEIGNANT` (+ `ENS_CATEGORIE`), `ENS_FORMATION`, `ENS_MATIERE`, `ENS_COURS`, `ENS_CAMPUS`.

Associations : `ENS_EVALUER` (notes), `ENS_INSCRIRE` (étudiant → formation), `ENS_DISPENSER` (enseignant → cours), `ENS_PROPOSER` (formation → cours, avec coefficient), `ENS_SITUER` (formation → campus), `ENS_AVOIR` + `ENS_CHARGE_ADMIN` (charges admin), `ENS_BINOME` (binômes de TP).

## Exécution

Avec MySQL ou MariaDB :

```bash
mysql -u root -p < schema.sql
mysql -u root -p < insertions.sql
mysql -u root -p < requetes.sql
```

## Exemples de requêtes

Le fichier `requetes.sql` contient :
- Liste des étudiants d'une formation
- Moyenne par étudiant (`AVG` + `GROUP BY`)
- Moyenne par matière
- Nombre de cours dispensés par enseignant
- Étudiants ayant obtenu au moins 10
- Volume horaire total par formation
