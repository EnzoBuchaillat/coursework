/*
 * Traitement d'images PPM — filtres et effets
 * Projet BUT Informatique — IUT de Caen
 * Auteur : Enzo Buchaillat
 *
 * Ce programme applique plusieurs filtres à une image au format PPM (ASCII P3) :
 *   - conversion en niveaux de gris
 *   - négatif
 *   - isolation du canal rouge
 *   - dessin d'un rectangle gris au centre (illusion d'optique)
 *
 * La bibliothèque ppm.h / ppm.c fournit les fonctions de lecture/écriture PPM.
 *
 * Compilation : gcc -Wall -o filtres ex.c ppm.c
 * Utilisation : ./filtres image_entree.ppm
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ppm.h"

/* Borne une valeur entre 0 et nb_niv (utile pour les filtres qui peuvent déborder). */
static int borner(int valeur, int nb_niv)
{
    if (valeur < 0) return 0;
    if (valeur > nb_niv) return nb_niv;
    return valeur;
}

/* Convertit l'image en niveaux de gris avec la formule de luminance standard :
 * gris = 0.299*R + 0.587*G + 0.114*B (approximation ITU-R BT.601). */
static void filtre_niveaux_gris(struct image *p_img)
{
    for (int i = 0; i < p_img->nb_lig * p_img->nb_col; i++) {
        struct pixel *px = &p_img->contenu[i];
        int gris = (299 * px->rouge + 587 * px->vert + 114 * px->bleu) / 1000;
        px->rouge = gris;
        px->vert = gris;
        px->bleu = gris;
    }
}

/* Inverse chaque composante couleur pour produire un négatif photographique. */
static void filtre_negatif(struct image *p_img)
{
    int max = p_img->nb_niv;
    for (int i = 0; i < p_img->nb_lig * p_img->nb_col; i++) {
        struct pixel *px = &p_img->contenu[i];
        px->rouge = max - px->rouge;
        px->vert = max - px->vert;
        px->bleu = max - px->bleu;
    }
}

/* Ne conserve que le canal rouge, met vert et bleu à zéro. */
static void filtre_rouge(struct image *p_img)
{
    for (int i = 0; i < p_img->nb_lig * p_img->nb_col; i++) {
        p_img->contenu[i].vert = 0;
        p_img->contenu[i].bleu = 0;
    }
}

/* Augmente la luminosité de chaque pixel d'un delta, en respectant la borne max. */
static void filtre_luminosite(struct image *p_img, int delta)
{
    int max = p_img->nb_niv;
    for (int i = 0; i < p_img->nb_lig * p_img->nb_col; i++) {
        struct pixel *px = &p_img->contenu[i];
        px->rouge = borner(px->rouge + delta, max);
        px->vert = borner(px->vert + delta, max);
        px->bleu = borner(px->bleu + delta, max);
    }
}

/* Dessine un rectangle gris au centre de l'image — base de l'illusion d'optique
 * du TP (le gris paraît différent selon le fond qui l'entoure). */
static void dessiner_rectangle_gris(struct image *p_img)
{
    int x_debut = p_img->nb_col / 6;
    int x_fin = (p_img->nb_col * 5) / 6;
    int y_centre = p_img->nb_lig / 2;
    int y_debut = y_centre - 15;
    int y_fin = y_centre + 15;

    if (y_debut < 0) y_debut = 0;
    if (y_fin > p_img->nb_lig) y_fin = p_img->nb_lig;

    struct pixel gris = { 127, 127, 127 };

    for (int y = y_debut; y < y_fin; y++) {
        for (int x = x_debut; x < x_fin; x++) {
            put_pixel(p_img, gris, y, x);
        }
    }
}

/* Charge une image depuis le disque, applique une fonction de filtre, sauve le résultat
 * et libère la mémoire. Factorise la duplication entre les 5 filtres du main. */
static void appliquer_filtre(const char *source,
                             const char *destination,
                             void (*filtre)(struct image *))
{
    char nom_source[256];
    char nom_dest[256];
    snprintf(nom_source, sizeof(nom_source), "%s", source);
    snprintf(nom_dest, sizeof(nom_dest), "%s", destination);

    struct image img = lire_image(nom_source);
    filtre(&img);
    ecrire_image(img, nom_dest);
    detruire_image(&img);
}

/* Variante pour les filtres paramétrés (comme filtre_luminosite). */
static void appliquer_luminosite(const char *source, const char *destination, int delta)
{
    char nom_source[256];
    char nom_dest[256];
    snprintf(nom_source, sizeof(nom_source), "%s", source);
    snprintf(nom_dest, sizeof(nom_dest), "%s", destination);

    struct image img = lire_image(nom_source);
    filtre_luminosite(&img, delta);
    ecrire_image(img, nom_dest);
    detruire_image(&img);
}

int main(int argc, char *argv[])
{
    const char *entree = (argc >= 2) ? argv[1] : "fantome.ppm";

    printf("=== Traitement d'images PPM ===\n");
    printf("Image d'entree : %s\n\n", entree);

    appliquer_filtre(entree, "sortie_gris.ppm", filtre_niveaux_gris);
    appliquer_filtre(entree, "sortie_negatif.ppm", filtre_negatif);
    appliquer_filtre(entree, "sortie_rouge.ppm", filtre_rouge);
    appliquer_filtre(entree, "sortie_rectangle.ppm", dessiner_rectangle_gris);
    appliquer_luminosite(entree, "sortie_lumiere.ppm", 40);

    printf("\nTous les filtres ont ete appliques.\n");
    return EXIT_SUCCESS;
}
