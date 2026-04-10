/*
 * Sudoku — jeu en ligne de commande
 * Projet BUT Informatique — IUT de Caen
 * Auteur : Enzo Buchaillat
 *
 * Le joueur remplit une grille 9x9 en respectant les règles du Sudoku :
 * chaque chiffre de 1 à 9 doit apparaître une et une seule fois par ligne,
 * par colonne et par bloc 3x3. Les cases pré-remplies ne peuvent pas être modifiées.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAILLE 9
#define TAILLE_BLOC 3

/* Affiche la grille avec les en-têtes de colonnes et un visuel de blocs 3x3.
 * Les cases vides sont affichées avec un point, les cases pré-remplies avec la
 * valeur initiale, et les coups du joueur normalement. */
static void afficher_grille(int grille[TAILLE][TAILLE], int initiale[TAILLE][TAILLE])
{
    printf("\n     0 1 2   3 4 5   6 7 8\n");
    printf("   +-------+-------+-------+\n");

    for (int i = 0; i < TAILLE; i++) {
        printf(" %d | ", i);

        for (int j = 0; j < TAILLE; j++) {
            if (grille[i][j] == 0) {
                printf(". ");
            } else if (initiale[i][j] != 0) {
                /* Case pré-remplie : on la distingue visuellement */
                printf("%d ", grille[i][j]);
            } else {
                printf("%d ", grille[i][j]);
            }

            if (j % TAILLE_BLOC == TAILLE_BLOC - 1) {
                printf("| ");
            }
        }
        printf("\n");

        if (i % TAILLE_BLOC == TAILLE_BLOC - 1) {
            printf("   +-------+-------+-------+\n");
        }
    }
    printf("\n");
}

/* Retourne 1 si la valeur peut être placée à la position (lig, col)
 * sans violer les règles (ligne, colonne, bloc 3x3). Retourne 0 sinon. */
static int coup_valide(int grille[TAILLE][TAILLE], int lig, int col, int valeur)
{
    /* Vérification ligne et colonne */
    for (int i = 0; i < TAILLE; i++) {
        if (grille[lig][i] == valeur || grille[i][col] == valeur) {
            return 0;
        }
    }

    /* Vérification bloc 3x3 */
    int debut_lig = (lig / TAILLE_BLOC) * TAILLE_BLOC;
    int debut_col = (col / TAILLE_BLOC) * TAILLE_BLOC;

    for (int i = debut_lig; i < debut_lig + TAILLE_BLOC; i++) {
        for (int j = debut_col; j < debut_col + TAILLE_BLOC; j++) {
            if (grille[i][j] == valeur) {
                return 0;
            }
        }
    }

    return 1;
}

/* Retourne 1 si la grille est complètement remplie. */
static int grille_complete(int grille[TAILLE][TAILLE])
{
    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            if (grille[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

/* Copie la grille source vers la grille destination. Sert à mémoriser
 * les positions initiales (non modifiables) au lancement de la partie. */
static void copier_grille(int source[TAILLE][TAILLE], int dest[TAILLE][TAILLE])
{
    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            dest[i][j] = source[i][j];
        }
    }
}

/* Lit une entrée utilisateur de façon sécurisée : vide le buffer en cas
 * d'erreur pour éviter les boucles infinies quand l'utilisateur tape une lettre. */
static int lire_entier(const char *prompt, int min, int max, int *resultat)
{
    char buffer[64];

    printf("%s", prompt);
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return 0;
    }

    /* Permet de quitter avec 'q' */
    if (buffer[0] == 'q' || buffer[0] == 'Q') {
        return -1;
    }

    int valeur;
    if (sscanf(buffer, "%d", &valeur) != 1) {
        printf("Entree invalide. Merci de saisir un nombre.\n");
        return 0;
    }

    if (valeur < min || valeur > max) {
        printf("Valeur hors limites (attendu entre %d et %d).\n", min, max);
        return 0;
    }

    *resultat = valeur;
    return 1;
}

/* Boucle principale du jeu. L'utilisateur peut quitter à tout moment avec 'q'. */
static void jouer(int grille[TAILLE][TAILLE])
{
    int initiale[TAILLE][TAILLE];
    copier_grille(grille, initiale);

    int nb_coups = 0;

    printf("=== SUDOKU ===\n");
    printf("Regles : chiffres de 1 a 9, uniques par ligne, colonne et bloc 3x3.\n");
    printf("Tapez 'q' a tout moment pour quitter.\n");

    while (!grille_complete(grille)) {
        afficher_grille(grille, initiale);
        printf("Coups joues : %d\n\n", nb_coups);

        int lig, col, valeur;
        int resultat_lig = lire_entier("Ligne (0-8) : ", 0, TAILLE - 1, &lig);
        if (resultat_lig == -1) { printf("Abandon de la partie.\n"); return; }
        if (resultat_lig == 0) continue;

        int resultat_col = lire_entier("Colonne (0-8) : ", 0, TAILLE - 1, &col);
        if (resultat_col == -1) { printf("Abandon de la partie.\n"); return; }
        if (resultat_col == 0) continue;

        int resultat_val = lire_entier("Valeur (1-9) : ", 1, TAILLE, &valeur);
        if (resultat_val == -1) { printf("Abandon de la partie.\n"); return; }
        if (resultat_val == 0) continue;

        /* Vérifie que la case n'est pas pré-remplie */
        if (initiale[lig][col] != 0) {
            printf("Erreur : la case [%d][%d] est pre-remplie et ne peut pas etre modifiee.\n", lig, col);
            continue;
        }

        /* Vérifie que la case est vide */
        if (grille[lig][col] != 0) {
            printf("Erreur : la case [%d][%d] contient deja %d.\n", lig, col, grille[lig][col]);
            continue;
        }

        /* Vérifie le coup selon les règles du Sudoku */
        if (!coup_valide(grille, lig, col, valeur)) {
            printf("Erreur : la valeur %d ne peut pas etre placee en [%d][%d].\n", valeur, lig, col);
            continue;
        }

        grille[lig][col] = valeur;
        nb_coups++;
    }

    printf("\n*** BRAVO ! Grille terminee en %d coups. ***\n", nb_coups);
    afficher_grille(grille, initiale);
}

int main(void)
{
    int grille[TAILLE][TAILLE] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    jouer(grille);
    return 0;
}
