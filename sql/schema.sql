-- ============================================================================
-- Schema de base de donnees : Gestion d'enseignement (MLR)
-- Projet BUT Informatique — IUT de Caen
-- Auteur : Enzo Buchaillat
--
-- Ce schema modelise le systeme d'informations d'un etablissement :
-- etudiants, enseignants, formations, cours, evaluations, campus.
-- 15 tables avec cles primaires, cles etrangeres et index.
-- ============================================================================

DROP DATABASE IF EXISTS MLR;
CREATE DATABASE IF NOT EXISTS MLR;
USE MLR;

-- ----------------------------------------------------------------------------
-- TABLE : ENS_EVALUER  (evaluation d'un etudiant sur un cours a une date donnee)
-- ----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS ENS_EVALUER
 (
   ETU_NUM VARCHAR(20) NOT NULL  ,
   MAT_NUM DECIMAL(2) NOT NULL  ,
   COU_NUMERO DECIMAL(2) NOT NULL  ,
   EVA_DATE DATE NOT NULL  ,
   EVA_COMMENT VARCHAR(100) NULL  ,
   EVA_NOTE DECIMAL(4,2) NULL  
   , PRIMARY KEY (ETU_NUM,MAT_NUM,COU_NUMERO,EVA_DATE) 
 ) 
 comment = "";

-- -----------------------------------------------------------------------------
--       INDEX DE LA TABLE ENS_EVALUER
-- -----------------------------------------------------------------------------


CREATE  INDEX I_FK_ENS_EVALUER_ENS_ETUDIANT
     ON ENS_EVALUER (ETU_NUM ASC);


CREATE  INDEX I_FK_ENS_EVALUER_ENS_COURS
     ON ENS_EVALUER (MAT_NUM ASC,COU_NUMERO ASC);


-- -----------------------------------------------------------------------------
--       TABLE : ENS_MATIERE
-- -----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS ENS_MATIERE
 (
   MAT_NUM DECIMAL(2) NOT NULL  ,
   MAT_LIBELLE VARCHAR(32) NULL  
   , PRIMARY KEY (MAT_NUM) 
 ) 
 comment = "";

-- -----------------------------------------------------------------------------
--       TABLE : ENS_CHARGE_ADMIN
-- -----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS ENS_CHARGE_ADMIN
 (
   CHA_CODE DECIMAL(2) NOT NULL  ,
   CHA_LIBELLE CHAR(40) NULL  
   , PRIMARY KEY (CHA_CODE) 
 ) 
 comment = "";

-- -----------------------------------------------------------------------------
--       TABLE : ENS_ETUDIANT
-- -----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS ENS_ETUDIANT
 (
   ETU_NUM VARCHAR(20) NOT NULL  ,
   ETU_NOM VARCHAR(20) NOT NULL  ,
   ETU_PRENOM VARCHAR(20) NOT NULL  ,
   ETU_DATE_NAISSANCE DATE NULL  
   , PRIMARY KEY (ETU_NUM) 
 ) 
 comment = "";

-- -----------------------------------------------------------------------------
--       TABLE : ENS_FORMATION
-- -----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS ENS_FORMATION
 (
   FOR_NUM DECIMAL(3) NOT NULL  ,
   FOR_INTITULE VARCHAR(10) NOT NULL  ,
   FOR_DESCRIPTION VARCHAR(100) NULL  
      DEFAULT "null"
   , PRIMARY KEY (FOR_NUM) 
 ) 
 comment = "";

-- -----------------------------------------------------------------------------
--       TABLE : ENS_CATEGORIE
-- -----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS ENS_CATEGORIE
 (
   CAT_CODE CHAR(5) NOT NULL  ,
   CAT_LIBELLE CHAR(32) NULL  
   , PRIMARY KEY (CAT_CODE) 
 ) 
 comment = "";

-- -----------------------------------------------------------------------------
--       TABLE : ENS_CAMPUS
-- -----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS ENS_CAMPUS
 (
   CAM_CODE DECIMAL(2) NOT NULL  ,
   CAM_VILLE VARCHAR(20) NOT NULL  ,
   CAM_ADRESSE VARCHAR(50) NULL  
   , PRIMARY KEY (CAM_CODE,CAM_VILLE) 
 ) 
 comment = "";

-- -----------------------------------------------------------------------------
--       TABLE : ENS_ENSEIGNANT
-- -----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS ENS_ENSEIGNANT
 (
   ENS_CODE DECIMAL(3) NOT NULL  ,
   CAT_CODE CHAR(5) NOT NULL  ,
   ENS_NOM VARCHAR(32) NULL  ,
   ENS_PRENOM VARCHAR(32) NULL  ,
   ENS_COURRIEL CHAR(32) NULL  
   , PRIMARY KEY (ENS_CODE) 
 ) 
 comment = "";

-- -----------------------------------------------------------------------------
--       INDEX DE LA TABLE ENS_ENSEIGNANT
-- -----------------------------------------------------------------------------


CREATE  INDEX I_FK_ENS_ENSEIGNANT_ENS_CATEGO
     ON ENS_ENSEIGNANT (CAT_CODE ASC);


-- -----------------------------------------------------------------------------
--       TABLE : ENS_COURS
-- -----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS ENS_COURS
 (
   MAT_NUM DECIMAL(2) NOT NULL  ,
   COU_NUMERO DECIMAL(2) NOT NULL  ,
   COU_DESCRIPTION VARCHAR(100) NULL  ,
   COU_TYPE VARCHAR(3) NULL  
   , PRIMARY KEY (MAT_NUM,COU_NUMERO) 
 ) 
 comment = "";

-- -----------------------------------------------------------------------------
--       INDEX DE LA TABLE ENS_COURS
-- -----------------------------------------------------------------------------


CREATE  INDEX I_FK_ENS_COURS_ENS_MATIERE
     ON ENS_COURS (MAT_NUM ASC);


-- -----------------------------------------------------------------------------
--       TABLE : ENS_INSCRIRE
-- -----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS ENS_INSCRIRE
 (
   ETU_NUM VARCHAR(20) NOT NULL  ,
   FOR_NUM DECIMAL(3) NOT NULL  ,
   INS_DATE_DEBUT DATE NOT NULL  ,
   INS_DATE_FIN DATE NULL  
   , PRIMARY KEY (ETU_NUM,FOR_NUM,INS_DATE_DEBUT) 
 ) 
 comment = "";

-- -----------------------------------------------------------------------------
--       INDEX DE LA TABLE ENS_INSCRIRE
-- -----------------------------------------------------------------------------


CREATE  INDEX I_FK_ENS_INSCRIRE_ENS_ETUDIANT
     ON ENS_INSCRIRE (ETU_NUM ASC);


CREATE  INDEX I_FK_ENS_INSCRIRE_ENS_FORMATIO
     ON ENS_INSCRIRE (FOR_NUM ASC);


-- -----------------------------------------------------------------------------
--       TABLE : ENS_DISPENSER
-- -----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS ENS_DISPENSER
 (
   MAT_NUM DECIMAL(2) NOT NULL  ,
   COU_NUMERO DECIMAL(2) NOT NULL  ,
   ENS_CODE DECIMAL(3) NOT NULL  
   , PRIMARY KEY (MAT_NUM,COU_NUMERO,ENS_CODE) 
 ) 
 comment = "";

-- -----------------------------------------------------------------------------
--       INDEX DE LA TABLE ENS_DISPENSER
-- -----------------------------------------------------------------------------


CREATE  INDEX I_FK_ENS_DISPENSER_ENS_COURS
     ON ENS_DISPENSER (MAT_NUM ASC,COU_NUMERO ASC);


CREATE  INDEX I_FK_ENS_DISPENSER_ENS_ENSEIGN
     ON ENS_DISPENSER (ENS_CODE ASC);


-- -----------------------------------------------------------------------------
--       TABLE : ENS_PROPOSER
-- -----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS ENS_PROPOSER
 (
   FOR_NUM DECIMAL(3) NOT NULL  ,
   MAT_NUM DECIMAL(2) NOT NULL  ,
   COU_NUMERO DECIMAL(2) NOT NULL  ,
   PRO_COEF DECIMAL(3,1) NULL  ,
   PRO_DUREE DECIMAL(3) NULL  
   , PRIMARY KEY (FOR_NUM,MAT_NUM,COU_NUMERO) 
 ) 
 comment = "";

-- -----------------------------------------------------------------------------
--       INDEX DE LA TABLE ENS_PROPOSER
-- -----------------------------------------------------------------------------


CREATE  INDEX I_FK_ENS_PROPOSER_ENS_FORMATIO
     ON ENS_PROPOSER (FOR_NUM ASC);


CREATE  INDEX I_FK_ENS_PROPOSER_ENS_COURS
     ON ENS_PROPOSER (MAT_NUM ASC,COU_NUMERO ASC);


-- -----------------------------------------------------------------------------
--       TABLE : ENS_SITUER
-- -----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS ENS_SITUER
 (
   FOR_NUM DECIMAL(3) NOT NULL  ,
   CAM_CODE DECIMAL(2) NOT NULL  ,
   CAM_VILLE VARCHAR(20) NOT NULL  
   , PRIMARY KEY (FOR_NUM,CAM_CODE,CAM_VILLE) 
 ) 
 comment = "";

-- -----------------------------------------------------------------------------
--       INDEX DE LA TABLE ENS_SITUER
-- -----------------------------------------------------------------------------


CREATE  INDEX I_FK_ENS_SITUER_ENS_FORMATION
     ON ENS_SITUER (FOR_NUM ASC);


CREATE  INDEX I_FK_ENS_SITUER_ENS_CAMPUS
     ON ENS_SITUER (CAM_CODE ASC,CAM_VILLE ASC);


-- -----------------------------------------------------------------------------
--       TABLE : ENS_AVOIR
-- -----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS ENS_AVOIR
 (
   ENS_CODE DECIMAL(3) NOT NULL  ,
   CHA_CODE DECIMAL(2) NOT NULL  ,
   AVO_DATE_DEBUT DATE NOT NULL  ,
   AVO_DATE_FIN DATE NULL  
   , PRIMARY KEY (ENS_CODE,CHA_CODE,AVO_DATE_DEBUT) 
 ) 
 comment = "";

-- -----------------------------------------------------------------------------
--       INDEX DE LA TABLE ENS_AVOIR
-- -----------------------------------------------------------------------------


CREATE  INDEX I_FK_ENS_AVOIR_ENS_ENSEIGNANT
     ON ENS_AVOIR (ENS_CODE ASC);


CREATE  INDEX I_FK_ENS_AVOIR_ENS_CHARGE_ADMI
     ON ENS_AVOIR (CHA_CODE ASC);


-- -----------------------------------------------------------------------------
--       TABLE : ENS_BINOME
-- -----------------------------------------------------------------------------

CREATE TABLE IF NOT EXISTS ENS_BINOME
 (
   ETU_NUM_2 VARCHAR(20) NOT NULL  ,
   ETU_NUM_1 VARCHAR(20) NOT NULL  ,
   BIN_COMPTE_ORACLE VARCHAR(8) NULL  
   , PRIMARY KEY (ETU_NUM_2,ETU_NUM_1) 
 ) 
 comment = "";

-- -----------------------------------------------------------------------------
--       INDEX DE LA TABLE ENS_BINOME
-- -----------------------------------------------------------------------------


CREATE  INDEX I_FK_ENS_BINOME_ENS_ETUDIANT
     ON ENS_BINOME (ETU_NUM_2 ASC);


CREATE  INDEX I_FK_ENS_BINOME_ENS_ETUDIANT1
     ON ENS_BINOME (ETU_NUM_1 ASC);



-- -----------------------------------------------------------------------------
--       CREATION DES REFERENCES DE TABLE
-- -----------------------------------------------------------------------------


ALTER TABLE ENS_EVALUER 
  ADD FOREIGN KEY FK_ENS_EVALUER_ENS_ETUDIANT (ETU_NUM)
      REFERENCES ENS_ETUDIANT (ETU_NUM) ;


ALTER TABLE ENS_EVALUER 
  ADD FOREIGN KEY FK_ENS_EVALUER_ENS_COURS (MAT_NUM,COU_NUMERO)
      REFERENCES ENS_COURS (MAT_NUM,COU_NUMERO) ;


ALTER TABLE ENS_ENSEIGNANT 
  ADD FOREIGN KEY FK_ENS_ENSEIGNANT_ENS_CATEGORI (CAT_CODE)
      REFERENCES ENS_CATEGORIE (CAT_CODE) ;


ALTER TABLE ENS_COURS 
  ADD FOREIGN KEY FK_ENS_COURS_ENS_MATIERE (MAT_NUM)
      REFERENCES ENS_MATIERE (MAT_NUM) ;


ALTER TABLE ENS_INSCRIRE 
  ADD FOREIGN KEY FK_ENS_INSCRIRE_ENS_ETUDIANT (ETU_NUM)
      REFERENCES ENS_ETUDIANT (ETU_NUM) ;


ALTER TABLE ENS_INSCRIRE 
  ADD FOREIGN KEY FK_ENS_INSCRIRE_ENS_FORMATION (FOR_NUM)
      REFERENCES ENS_FORMATION (FOR_NUM) ;


ALTER TABLE ENS_DISPENSER 
  ADD FOREIGN KEY FK_ENS_DISPENSER_ENS_COURS (MAT_NUM,COU_NUMERO)
      REFERENCES ENS_COURS (MAT_NUM,COU_NUMERO) ;


ALTER TABLE ENS_DISPENSER 
  ADD FOREIGN KEY FK_ENS_DISPENSER_ENS_ENSEIGNAN (ENS_CODE)
      REFERENCES ENS_ENSEIGNANT (ENS_CODE) ;


ALTER TABLE ENS_PROPOSER 
  ADD FOREIGN KEY FK_ENS_PROPOSER_ENS_FORMATION (FOR_NUM)
      REFERENCES ENS_FORMATION (FOR_NUM) ;


ALTER TABLE ENS_PROPOSER 
  ADD FOREIGN KEY FK_ENS_PROPOSER_ENS_COURS (MAT_NUM,COU_NUMERO)
      REFERENCES ENS_COURS (MAT_NUM,COU_NUMERO) ;


ALTER TABLE ENS_SITUER 
  ADD FOREIGN KEY FK_ENS_SITUER_ENS_FORMATION (FOR_NUM)
      REFERENCES ENS_FORMATION (FOR_NUM) ;


ALTER TABLE ENS_SITUER 
  ADD FOREIGN KEY FK_ENS_SITUER_ENS_CAMPUS (CAM_CODE,CAM_VILLE)
      REFERENCES ENS_CAMPUS (CAM_CODE,CAM_VILLE) ;


ALTER TABLE ENS_AVOIR 
  ADD FOREIGN KEY FK_ENS_AVOIR_ENS_ENSEIGNANT (ENS_CODE)
      REFERENCES ENS_ENSEIGNANT (ENS_CODE) ;


ALTER TABLE ENS_AVOIR 
  ADD FOREIGN KEY FK_ENS_AVOIR_ENS_CHARGE_ADMIN (CHA_CODE)
      REFERENCES ENS_CHARGE_ADMIN (CHA_CODE) ;


ALTER TABLE ENS_BINOME 
  ADD FOREIGN KEY FK_ENS_BINOME_ENS_ETUDIANT (ETU_NUM_2)
      REFERENCES ENS_ETUDIANT (ETU_NUM) ;


ALTER TABLE ENS_BINOME 
  ADD FOREIGN KEY FK_ENS_BINOME_ENS_ETUDIANT1 (ETU_NUM_1)
      REFERENCES ENS_ETUDIANT (ETU_NUM) ;