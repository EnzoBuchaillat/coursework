-- ============================================================================
-- Exemples de requetes sur la base MLR
-- A executer apres schema.sql et insertions.sql
-- ============================================================================

USE MLR;

-- 1. Lister tous les etudiants de la premiere annee de BUT Informatique
SELECT e.ETU_NUM, e.ETU_NOM, e.ETU_PRENOM, f.FOR_INTITULE
FROM ENS_ETUDIANT e
JOIN ENS_INSCRIRE i ON e.ETU_NUM = i.ETU_NUM
JOIN ENS_FORMATION f ON i.FOR_NUM = f.FOR_NUM
WHERE f.FOR_INTITULE = 'BUT INFO 1'
ORDER BY e.ETU_NOM, e.ETU_PRENOM;

-- 2. Moyenne par etudiant (toutes matieres confondues)
SELECT
  e.ETU_NUM,
  e.ETU_NOM,
  e.ETU_PRENOM,
  ROUND(AVG(ev.EVA_NOTE), 2) AS moyenne_generale,
  COUNT(ev.EVA_NOTE) AS nb_notes
FROM ENS_ETUDIANT e
LEFT JOIN ENS_EVALUER ev ON e.ETU_NUM = ev.ETU_NUM
GROUP BY e.ETU_NUM, e.ETU_NOM, e.ETU_PRENOM
ORDER BY moyenne_generale DESC;

-- 3. Moyenne par matiere
SELECT
  m.MAT_LIBELLE,
  ROUND(AVG(ev.EVA_NOTE), 2) AS moyenne_matiere,
  COUNT(*) AS nb_evaluations
FROM ENS_MATIERE m
JOIN ENS_EVALUER ev ON m.MAT_NUM = ev.MAT_NUM
GROUP BY m.MAT_NUM, m.MAT_LIBELLE
ORDER BY moyenne_matiere DESC;

-- 4. Nombre de cours dispenses par chaque enseignant
SELECT
  ens.ENS_NOM,
  ens.ENS_PRENOM,
  cat.CAT_LIBELLE,
  COUNT(DISTINCT d.MAT_NUM, d.COU_NUMERO) AS nb_cours_dispenses
FROM ENS_ENSEIGNANT ens
JOIN ENS_CATEGORIE cat ON ens.CAT_CODE = cat.CAT_CODE
LEFT JOIN ENS_DISPENSER d ON ens.ENS_CODE = d.ENS_CODE
GROUP BY ens.ENS_CODE, ens.ENS_NOM, ens.ENS_PRENOM, cat.CAT_LIBELLE
ORDER BY nb_cours_dispenses DESC;

-- 5. Etudiants ayant reussi (note >= 10) dans au moins une matiere
SELECT DISTINCT e.ETU_NOM, e.ETU_PRENOM, m.MAT_LIBELLE, ev.EVA_NOTE
FROM ENS_ETUDIANT e
JOIN ENS_EVALUER ev ON e.ETU_NUM = ev.ETU_NUM
JOIN ENS_MATIERE m ON ev.MAT_NUM = m.MAT_NUM
WHERE ev.EVA_NOTE >= 10
ORDER BY e.ETU_NOM, m.MAT_LIBELLE;

-- 6. Formations proposees et leur volume horaire total
SELECT
  f.FOR_INTITULE,
  SUM(p.PRO_DUREE) AS volume_horaire_total,
  COUNT(*) AS nb_cours
FROM ENS_FORMATION f
JOIN ENS_PROPOSER p ON f.FOR_NUM = p.FOR_NUM
GROUP BY f.FOR_NUM, f.FOR_INTITULE;
