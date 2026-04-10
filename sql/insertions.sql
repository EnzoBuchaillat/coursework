-- ============================================================================
-- Insertions de donnees d'exemple pour la base MLR
-- A executer apres schema.sql
-- ============================================================================

USE MLR;

-- Categories d'enseignants
INSERT INTO ENS_CATEGORIE (CAT_CODE, CAT_LIBELLE) VALUES
  ('PROF', 'Professeur des universites'),
  ('MDC', 'Maitre de conferences'),
  ('PRAG', 'Professeur agrege'),
  ('VACAT', 'Vacataire');

-- Campus
INSERT INTO ENS_CAMPUS (CAM_CODE, CAM_VILLE, CAM_ADRESSE) VALUES
  (1, 'Caen', '6 boulevard Marechal Juin, 14000 Caen'),
  (2, 'Ifs', 'Campus 3 - Bd Marechal Juin, 14123 Ifs'),
  (3, 'Cherbourg', 'Site de Cherbourg-Octeville');

-- Matieres
INSERT INTO ENS_MATIERE (MAT_NUM, MAT_LIBELLE) VALUES
  (1, 'Programmation Java'),
  (2, 'Programmation C'),
  (3, 'Bases de donnees'),
  (4, 'Mathematiques'),
  (5, 'Anglais');

-- Enseignants
INSERT INTO ENS_ENSEIGNANT (ENS_CODE, CAT_CODE, ENS_NOM, ENS_PRENOM, ENS_COURRIEL) VALUES
  (1, 'MDC',  'Dupont', 'Jean',   'jean.dupont@unicaen.fr'),
  (2, 'PROF', 'Martin', 'Sophie', 'sophie.martin@unicaen.fr'),
  (3, 'PRAG', 'Durand', 'Luc',    'luc.durand@unicaen.fr'),
  (4, 'MDC',  'Moreau', 'Anne',   'anne.moreau@unicaen.fr');

-- Cours (par matiere)
INSERT INTO ENS_COURS (MAT_NUM, COU_NUMERO, COU_DESCRIPTION, COU_TYPE) VALUES
  (1, 1, 'Bases Java : syntaxe et POO',      'CM'),
  (1, 2, 'Heritage, interfaces, exceptions', 'TD'),
  (2, 1, 'Pointeurs et memoire en C',        'TP'),
  (3, 1, 'Modelisation entite-association',  'CM'),
  (3, 2, 'SQL avance et optimisation',       'TP'),
  (5, 1, 'Comprehension ecrite technique',   'TD');

-- Formations
INSERT INTO ENS_FORMATION (FOR_NUM, FOR_INTITULE, FOR_DESCRIPTION) VALUES
  (1, 'BUT INFO 1', 'Premiere annee BUT Informatique'),
  (2, 'BUT INFO 2', 'Deuxieme annee BUT Informatique'),
  (3, 'BUT INFO 3', 'Troisieme annee BUT Informatique');

-- Etudiants
INSERT INTO ENS_ETUDIANT (ETU_NUM, ETU_NOM, ETU_PRENOM, ETU_DATE_NAISSANCE) VALUES
  ('22300001', 'Buchaillat', 'Enzo',   '2007-03-15'),
  ('22300002', 'Bernard',    'Marie',  '2006-11-22'),
  ('22300003', 'Petit',      'Lucas',  '2007-01-08'),
  ('22300004', 'Robert',     'Chloe',  '2006-08-30'),
  ('22300005', 'Richard',    'Noah',   '2007-05-12');

-- Inscriptions des etudiants a une formation
INSERT INTO ENS_INSCRIRE (ETU_NUM, FOR_NUM, INS_DATE_DEBUT, INS_DATE_FIN) VALUES
  ('22300001', 1, '2025-09-01', NULL),
  ('22300002', 1, '2025-09-01', NULL),
  ('22300003', 1, '2025-09-01', NULL),
  ('22300004', 2, '2024-09-01', NULL),
  ('22300005', 2, '2024-09-01', NULL);

-- Notes d'evaluation
INSERT INTO ENS_EVALUER (ETU_NUM, MAT_NUM, COU_NUMERO, EVA_DATE, EVA_COMMENT, EVA_NOTE) VALUES
  ('22300001', 1, 1, '2025-11-15', 'Bon travail',        15.5),
  ('22300001', 2, 1, '2025-11-20', 'Maitrise les pointeurs', 17.0),
  ('22300001', 3, 1, '2025-12-05', NULL,                  14.0),
  ('22300002', 1, 1, '2025-11-15', NULL,                  12.0),
  ('22300002', 3, 1, '2025-12-05', 'A progresser',         9.5),
  ('22300003', 1, 1, '2025-11-15', NULL,                  16.0),
  ('22300003', 3, 1, '2025-12-05', NULL,                  13.0);

-- Cours proposes dans chaque formation avec coefficient et duree
INSERT INTO ENS_PROPOSER (FOR_NUM, MAT_NUM, COU_NUMERO, PRO_COEF, PRO_DUREE) VALUES
  (1, 1, 1, 2.0, 24),
  (1, 1, 2, 1.5, 18),
  (1, 2, 1, 2.0, 20),
  (1, 3, 1, 1.5, 16),
  (1, 3, 2, 2.0, 22),
  (1, 5, 1, 1.0, 14);

-- Qui enseigne quoi
INSERT INTO ENS_DISPENSER (MAT_NUM, COU_NUMERO, ENS_CODE) VALUES
  (1, 1, 2),  -- Sophie Martin -> Java CM
  (1, 2, 1),  -- Jean Dupont   -> Java TD
  (2, 1, 1),  -- Jean Dupont   -> C TP
  (3, 1, 4),  -- Anne Moreau   -> BDD CM
  (3, 2, 4),  -- Anne Moreau   -> BDD TP
  (5, 1, 3);  -- Luc Durand    -> Anglais TD

-- Implantation des formations sur les campus
INSERT INTO ENS_SITUER (FOR_NUM, CAM_CODE, CAM_VILLE) VALUES
  (1, 2, 'Ifs'),
  (2, 2, 'Ifs'),
  (3, 2, 'Ifs');
