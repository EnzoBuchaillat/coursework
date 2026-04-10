/*
 * Jeu de plateau SAE 1.03 — interface utilisateur en ligne de commande
 * Projet BUT Informatique 1A — IUT de Caen
 * Auteur du main.c : Enzo Buchaillat
 *
 * Le moteur de jeu (board.h / board.c) est fourni par Paul Dorbec (IUT Grand Ouest Normandie).
 * Ce fichier implémente uniquement l'interface utilisateur : affichage coloré du plateau,
 * gestion des phases de placement et de jeu, interactions clavier, et détection du vainqueur.
 *
 * Règles : jeu à 2 joueurs sur une grille 6x6, chaque joueur doit amener une pièce
 * dans le but adverse. Voir board.h pour les règles détaillées.
 */

#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include "board.h"

/* --- COULEURS ANSI --- */
#define REINIT   "\033[0m"

/* Couleurs de texte */
#define TXT_SUD    "\033[1;31m"  /* Rouge */
#define TXT_NORD   "\033[1;36m"  /* Cyan */
#define TXT_BLANC  "\033[1;37m"
#define TXT_NOIR   "\033[0;30m"

/* Couleurs de fond */
#define FOND_1    "\033[48;5;235m"  /* Gris foncé */
#define FOND_2    "\033[48;5;240m"  /* Gris plus clair */
#define FOND_SEL  "\033[48;5;220m"  /* Jaune (sélection) */

/* Fonds des buts */
#define FOND_BUT_SUD   "\033[48;5;88m"  /* Rouge sombre */
#define FOND_BUT_NORD  "\033[48;5;24m"  /* Bleu sombre */

#define GRAS  "\033[1m"

/*
 * Joue un fichier son en arrière-plan, de façon silencieuse si aucun lecteur n'est disponible.
 * Utilise afplay sur macOS et aplay sur Linux. Si le fichier n'existe pas ou si la commande
 * n'est pas disponible, la fonction ne fait rien — pas de plantage.
 */
static void jouer_son(const char *nom_fichier)
{
    char commande[256];

#ifdef __APPLE__
    snprintf(commande, sizeof(commande), "afplay %s >/dev/null 2>&1 &", nom_fichier);
#else
    snprintf(commande, sizeof(commande), "aplay -q %s >/dev/null 2>&1 &", nom_fichier);
#endif

    /* On ignore volontairement le code de retour : si le son échoue, le jeu continue. */
    (void)system(commande);
}


/* --- GÉRER --- */

void vider_tpm() 
{
    int c = 0;
    while (c != '\n' && c != EOF) 
    {
        c = getchar(); 
    }
}

void nettoyer_ecran() 
{
    printf("\033[H\033[J"); 
}

void attendre_erreur() 
{
    usleep(1500000); 
}

void pause_animation() 
{
    usleep(400000); 
}

bool est_demi_tour(direction direction_actuelle, int direction_precedente) 
{
    if (direction_precedente == -1) 
    {
        return false;
    }
    if (direction_actuelle == NORTH && direction_precedente == SOUTH) 
    {
        return true;
    }
    if (direction_actuelle == SOUTH && direction_precedente == NORTH) 
    {
        return true;
    }
    if (direction_actuelle == EAST  && direction_precedente == WEST) 
    {
        return true;
    }
    if (direction_actuelle == WEST  && direction_precedente == EAST)  
    {
        return true;
    }
    else
    {
        return false;
    } 
}

/* --- AFFICHAGE --- */

char* recuperer_couleur_fond(int lig, int col, int lig_sel, int col_sel) 
{
    if (lig == lig_sel && col == col_sel) 
    {
        return FOND_SEL;
    }
    if ((lig + col) % 2 == 0) 
    {
        return FOND_1;
    }
    else
    {
        return FOND_2;
    }
    
}

void afficher_barre_but(char* couleur_fond, char* texte) 
{
    printf("      "); 
    for(int i = 0; i < DIMENSION; i++) 
    {
        printf("%s   %s   ", couleur_fond, texte);
    }
    printf(REINIT "\n");
}

void afficher_plateau(board game) 
{
    nettoyer_ecran();
    printf("\n");

    int lig_sel = picked_piece_line(game);
    int col_sel = picked_piece_column(game);
    size taille_sel = picked_piece_size(game);

    printf("       " TXT_NORD " ▼ JOUEUR NORD (Descend vers le bas) ▼ " REINIT "\n");

    // but du haut
    afficher_barre_but(FOND_BUT_SUD, "v"); 

    // grille
    for (int lig = DIMENSION - 1; lig >= 0; lig--) 
    {
        printf("      "); 
        for (int col = 0; col < DIMENSION; col++) 
        {
            printf("%s       " REINIT, recuperer_couleur_fond(lig, col, lig_sel, col_sel));
        }
        printf("\n");

        // Ligne avec du contenu
        printf("  %d   ", lig + 1); 
        for (int col = 0; col < DIMENSION; col++) 
        {
            char *fond = recuperer_couleur_fond(lig, col, lig_sel, col_sel);
            size taille = get_piece_size(game, lig, col);

            printf("%s", fond); 

            if (lig == lig_sel && col == col_sel) 
            {
                printf(TXT_NOIR GRAS "   %d   " REINIT, taille_sel);
            } 
            else if (taille == NONE) 
            {
                printf("       ");
            } 
            else 
            {
                printf(TXT_BLANC GRAS "   %d   " REINIT, taille);
            }
        }
        printf(REINIT "\n"); 
    }

    // but du bas
    afficher_barre_but(FOND_BUT_NORD, "^");

    printf("        1      2      3      4      5      6  \n");
    printf("       " TXT_SUD " ▲ JOUEUR SUD (Monte vers le haut) ▲ " REINIT "\n\n");

    //forcer l'affichage

    fflush(stdout); 
}

/* --- SAISIES --- */

void saisir_entier(int *valeur, int min, int max) 
{
    bool saisie_valide = false;
    while (!saisie_valide) 
    {
        int retour = scanf("%d", valeur);
        vider_tpm(); 
        if (retour == 1 && *valeur >= min && *valeur <= max)
        {
            saisie_valide = true;
            
        } 
        else 
        {
            printf(" > Erreur (%d-%d) : ", min, max);
        }
    }
}

bool saisir_direction(direction *dir_choisie) 
{
    char saisie;
    printf(" > Mouvement (z = Nord / q = Ouest /s = Sud / d = Est) ou b = BUT (a = Annuler) : ");
    scanf("%c", &saisie);
    vider_tpm();

    switch (saisie) 
    {
        case 'z': case 'Z': *dir_choisie = NORTH; return true;
        case 's': case 'S': *dir_choisie = SOUTH; return true;
        case 'q': case 'Q': *dir_choisie = WEST;  return true;
        case 'd': case 'D': *dir_choisie = EAST;  return true;
        case 'b': case 'B': *dir_choisie = GOAL;  return true;
        case 'a': case 'A': return false; 
        default: return false;
    }
}

/* --- LOGIQUE --- */

void phase_placement(board game) 
{
    size tailles_disponibles[] = {ONE, TWO, THREE};
    player joueur_actuel = SOUTH_P;

    while (1) 
    {
        bool reste_pieces = false;
        for(int j = 1; j <= 2; j++) 
        {
            for(int t = 0; t < NB_SIZE; t++) 
            {
                if(nb_pieces_available(game, tailles_disponibles[t], (player)j) > 0) 
                {
                    reste_pieces = true;
                    
            
                }
            }
        }
        if (!reste_pieces) break;

        afficher_plateau(game);
        if (joueur_actuel == SOUTH_P) printf(TXT_SUD "JOUEUR SUD - PLACEMENT" REINIT "\n");
        else printf(TXT_NORD "JOUEUR NORD - PLACEMENT" REINIT "\n");

        printf("Taille (1, 2, 3) ? ");
        int t; saisir_entier(&t, 1, 3);
        
        if (nb_pieces_available(game, (size)t, joueur_actuel) == 0) 
        {
            printf("Stock épuisé.\n");
            attendre_erreur();
            continue;
        }

        printf("Colonne (1-6) ? ");
        int c; saisir_entier(&c, 1, 6);

        if (place_piece(game, (size)t, joueur_actuel, c - 1) == OK) 
        {
            afficher_plateau(game);
            jouer_son("placement.wav");
            pause_animation();
            joueur_actuel = next_player(joueur_actuel);
        } 
        else 
        {
            printf("Impossible.\n");
            attendre_erreur();
        }
    }
}

void phase_jeu(board game) 
{
    player joueur_actuel = SOUTH_P;

    while (get_winner(game) == NO_PLAYER) 
    {
        afficher_plateau(game);
        
        int lig_oblig = -1;
        if (joueur_actuel == SOUTH_P) 
        {
            lig_oblig = southmost_occupied_line(game);
            printf(TXT_SUD "TOUR SUD" REINIT);
        } 
        else 
        {
            lig_oblig = northmost_occupied_line(game);
            printf(TXT_NORD "TOUR NORD" REINIT);
        }

        if (lig_oblig != -1) 
        {
            printf(" (Ligne %d obligatoire)\n", lig_oblig + 1);
        }
        else 
        {
            printf("\n");
        }

        int l, c;

        printf("Ligne (1-6) : "); 
        saisir_entier(&l, 1, 6);

        printf("Col   (1-6) : "); 
        saisir_entier(&c, 1, 6);

        if (lig_oblig != -1 && (l - 1) != lig_oblig) 
        {
            printf("Règle : Jouez ligne %d.\n", lig_oblig + 1);
            attendre_erreur();
            continue;
        }

        if (pick_piece(game, joueur_actuel, l - 1, c - 1) != OK) 
        {
            printf("Sélection invalide.\n");
            attendre_erreur();
            continue;
        }

        int dir_prec = -1; 
        bool tour_fini = false;
        bool annule = false;
        
        while (!tour_fini) 
        {
            afficher_plateau(game); 
            
            int mv = movement_left(game);
            
            if (mv == 0) 
            {
                printf("CONTACT ! 1=Rebond, 2=Echange : ");
                int ch; 
                saisir_entier(&ch, 1, 2);
                if (ch == 2) 
                {
                    printf("Cible Échange Ligne : "); 
                    saisir_entier(&l, 1, 6);
                    printf("              Col   : "); 
                    saisir_entier(&c, 1, 6);
                    if (swap_piece(game, l - 1, c - 1) == OK) 
                    {
                        
                        tour_fini = true;
                    }
                    else 
                    { 
                        printf("Impossible.\n"); attendre_erreur(); 
                    }
                }
            }
            
            if (!tour_fini) 
            {
                printf("Pas restants : %d\n", (mv == -1) ? 0 : mv);
                direction d;
                
                if (saisir_direction(&d)) 
                {
                    if (est_demi_tour(d, dir_prec)) 
                    {
                        printf("Demi-tour interdit.\n");
                        attendre_erreur();
                        continue;
                    }
                    if (d == GOAL && mv > 1) 
                    {
                        printf("But possible uniquement au dernier pas !\n");
                        attendre_erreur();
                        continue;
                    }

                    if (move_piece(game, d) == OK) 
                    {
                        dir_prec = (int)d;
                        afficher_plateau(game);
                        pause_animation();
                    } 
                    else 
                    {
                        printf("Mouvement impossible.\n");
                        attendre_erreur();
                    }
                } 
                else 
                {
                    cancel_movement(game);
                    annule = true;
                    tour_fini = true;
                }
            }
            
            if (picked_piece_owner(game) == NO_PLAYER) 
            {
                tour_fini = true;
            }
        }

        if (annule) continue;
        joueur_actuel = next_player(joueur_actuel);
    }
}

int main(void)
{
    nettoyer_ecran();
    printf(GRAS "=== SAE 1.03 — Jeu de plateau ===" REINIT "\n");
    printf("Deux joueurs, NORD et SUD. Amenez une piece dans le but adverse.\n\n");
    printf("Appuyez sur Entree pour commencer...");
    vider_tpm();

    board game = new_game();
    if (game == NULL) {
        fprintf(stderr, "Erreur : impossible d'initialiser le plateau de jeu.\n");
        return EXIT_FAILURE;
    }

    phase_placement(game);
    phase_jeu(game);

    afficher_plateau(game);
    if (get_winner(game) == SOUTH_P) {
        printf(TXT_SUD "\nVICTOIRE SUD !\n" REINIT);
    } else {
        printf(TXT_NORD "\nVICTOIRE NORD !\n" REINIT);
    }
    jouer_son("victoire.wav");

    destroy_game(game);
    return EXIT_SUCCESS;
}