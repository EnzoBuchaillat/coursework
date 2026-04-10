/*
 * Structures et tri de personnes
 * Projet BUT Informatique — IUT de Caen
 * Auteur : Enzo Buchaillat
 *
 * Génère un tableau aléatoire de personnes (nom, prénom, date de naissance)
 * puis les trie de deux façons différentes : alphabétiquement (nom puis prénom)
 * et chronologiquement (par date de naissance).
 *
 * Compilation : gcc -Wall -Wextra -o tri Ex.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NOM 30
#define NB_PERSONNES 20

struct date {
    int jour;
    int mois;
    int annee;
};

struct personne {
    char nom[MAX_NOM];
    char prenom[MAX_NOM];
    struct date naissance;
};

/* --- GÉNÉRATION ALÉATOIRE --- */

/* Génère un pseudo-nom en alternant consonnes et voyelles.
 * La première lettre est mise en majuscule pour ressembler à un vrai nom propre. */
static void generer_nom(char tab[])
{
    const char voyelles[] = "aeiouy";
    const char consonnes[] = "bcdfgjklmnprstv";
    int nb_voyelles = (int)strlen(voyelles);
    int nb_consonnes = (int)strlen(consonnes);

    /* Longueur aléatoire entre 4 et 6 caractères */
    int longueur = 2 * (rand() % 2) + 4;

    for (int i = 0; i < longueur; i++) {
        if (i % 2 == 0) {
            tab[i] = consonnes[rand() % nb_consonnes];
        } else {
            tab[i] = voyelles[rand() % nb_voyelles];
        }
    }
    tab[longueur] = '\0';

    /* Mettre la première lettre en majuscule */
    if (tab[0] >= 'a' && tab[0] <= 'z') {
        tab[0] -= 32;
    }
}

/* Génère une date de naissance valide entre 1950 et 2005 en tenant compte
 * du nombre de jours par mois (28 pour février, 30 ou 31 selon le mois). */
static struct date generer_date(void)
{
    struct date d;
    d.annee = (rand() % 56) + 1950;   /* [1950, 2005] */
    d.mois = (rand() % 12) + 1;        /* [1, 12] */

    int jours_max;
    if (d.mois == 2) {
        jours_max = 28;
    } else if (d.mois == 4 || d.mois == 6 || d.mois == 9 || d.mois == 11) {
        jours_max = 30;
    } else {
        jours_max = 31;
    }
    d.jour = (rand() % jours_max) + 1;

    return d;
}

static struct personne generer_personne(void)
{
    struct personne p;
    generer_nom(p.nom);
    generer_nom(p.prenom);
    p.naissance = generer_date();
    return p;
}

static void remplir_tableau(struct personne tab[], int n)
{
    for (int i = 0; i < n; i++) {
        tab[i] = generer_personne();
    }
}

/* --- AFFICHAGE --- */

static void afficher_personne(struct personne p)
{
    printf("  %-10s %-10s  %02d/%02d/%d\n",
           p.nom, p.prenom,
           p.naissance.jour, p.naissance.mois, p.naissance.annee);
}

static void afficher_tableau(const char *titre, struct personne tab[], int n)
{
    printf("\n--- %s ---\n", titre);
    for (int i = 0; i < n; i++) {
        afficher_personne(tab[i]);
    }
}

/* --- COMPARATEURS --- */

/* Retourne une valeur négative si p1 < p2, zéro si égaux, positive sinon.
 * L'ordre utilise d'abord le nom, puis le prénom en cas d'égalité. */
static int comparer_nom(const struct personne *p1, const struct personne *p2)
{
    int cmp = strcmp(p1->nom, p2->nom);
    if (cmp != 0) return cmp;
    return strcmp(p1->prenom, p2->prenom);
}

/* Retourne une valeur négative si p1 est née avant p2, zéro si même date,
 * positive sinon. Compare année, puis mois, puis jour. */
static int comparer_date(const struct personne *p1, const struct personne *p2)
{
    if (p1->naissance.annee != p2->naissance.annee) {
        return p1->naissance.annee - p2->naissance.annee;
    }
    if (p1->naissance.mois != p2->naissance.mois) {
        return p1->naissance.mois - p2->naissance.mois;
    }
    return p1->naissance.jour - p2->naissance.jour;
}

/* --- TRIS --- */

/* Tri par sélection générique : pour chaque position, cherche le minimum
 * parmi les éléments restants et l'échange avec l'élément courant.
 * Le comparateur est passé en paramètre pour pouvoir trier selon différents critères. */
static void tri_selection(struct personne tab[], int n,
                          int (*comparateur)(const struct personne *, const struct personne *))
{
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if (comparateur(&tab[j], &tab[min]) < 0) {
                min = j;
            }
        }
        if (min != i) {
            struct personne temp = tab[i];
            tab[i] = tab[min];
            tab[min] = temp;
        }
    }
}

int main(void)
{
    srand((unsigned int)time(NULL));

    struct personne personnes[NB_PERSONNES];
    remplir_tableau(personnes, NB_PERSONNES);

    afficher_tableau("Personnes generees", personnes, NB_PERSONNES);

    tri_selection(personnes, NB_PERSONNES, comparer_nom);
    afficher_tableau("Triees par nom (alphabetique)", personnes, NB_PERSONNES);

    tri_selection(personnes, NB_PERSONNES, comparer_date);
    afficher_tableau("Triees par date de naissance (chronologique)", personnes, NB_PERSONNES);

    return EXIT_SUCCESS;
}
