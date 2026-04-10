/*
 * Verification de parenthesage et detection de palindromes via une pile.
 * Projet BUT Informatique — IUT de Caen
 * Auteur : Enzo Buchaillat
 *
 * Ce programme utilise la structure de pile (pile.h / pile.c) pour resoudre
 * deux problemes classiques qui illustrent l'interet des piles :
 *   1. Verifier qu'une expression est bien parenthesee
 *      (parentheses, crochets et accolades correctement imbriques).
 *   2. Detecter si une chaine est un palindrome
 *      (se lit de la meme facon dans les deux sens).
 *
 * Compilation : gcc -Wall -Wextra -o parenthesage main.c pile.c
 * Utilisation : ./parenthesage
 */

#include <stdio.h>
#include <string.h>
#include "pile.h"

/* Retourne true si le caractere c est une parenthese ouvrante : (, [ ou { */
static bool est_ouvrante(char c)
{
    return c == '(' || c == '[' || c == '{';
}

/* Retourne true si le caractere c est une parenthese fermante : ), ] ou } */
static bool est_fermante(char c)
{
    return c == ')' || c == ']' || c == '}';
}

/* Retourne true si ouvrante et fermante sont appariees correctement. */
static bool parentheses_apparaiees(char ouvrante, char fermante)
{
    return (ouvrante == '(' && fermante == ')')
        || (ouvrante == '[' && fermante == ']')
        || (ouvrante == '{' && fermante == '}');
}

/*
 * Verifie qu'une expression est correctement parenthesee.
 * Algorithme :
 *   - On parcourt la chaine caractere par caractere.
 *   - Chaque parenthese ouvrante est empilee.
 *   - Chaque parenthese fermante doit correspondre au sommet de la pile
 *     (qui est alors depile).
 *   - A la fin, la pile doit etre vide.
 * Retourne true si le parenthesage est correct, false sinon.
 */
static bool verifier_parenthesage(const char *expression)
{
    pile_s pile;
    init(&pile);

    for (int i = 0; expression[i] != '\0'; i++) {
        char c = expression[i];

        if (est_ouvrante(c)) {
            empile(&pile, c);
        } else if (est_fermante(c)) {
            if (est_vide(pile)) {
                return false;  /* Fermante sans ouvrante correspondante */
            }
            char sommet = depile(&pile);
            if (!parentheses_apparaiees(sommet, c)) {
                return false;  /* Types ne correspondent pas */
            }
        }
        /* Les autres caracteres (lettres, chiffres, espaces) sont ignores. */
    }

    return est_vide(pile);
}

/*
 * Verifie si une chaine est un palindrome en utilisant une pile.
 * Algorithme :
 *   - Empiler la premiere moitie de la chaine.
 *   - Depiler et comparer avec la seconde moitie.
 *   - Si tous les caracteres correspondent, c'est un palindrome.
 * Retourne true si c'est un palindrome, false sinon.
 */
static bool est_palindrome(const char *chaine)
{
    int longueur = (int)strlen(chaine);
    if (longueur <= 1) return true;

    pile_s pile;
    init(&pile);

    int moitie = longueur / 2;

    /* Empile la premiere moitie */
    for (int i = 0; i < moitie; i++) {
        empile(&pile, chaine[i]);
    }

    /* Si la chaine a une longueur impaire, on saute le caractere central */
    int debut_seconde = (longueur % 2 == 0) ? moitie : moitie + 1;

    /* Depile et compare avec la seconde moitie */
    for (int i = debut_seconde; i < longueur; i++) {
        if (est_vide(pile)) return false;
        if (depile(&pile) != chaine[i]) return false;
    }

    return est_vide(pile);
}

/* Affiche le resultat d'un test de parenthesage avec un format lisible. */
static void tester_parenthesage(const char *expression)
{
    printf("  %-30s -> %s\n",
           expression,
           verifier_parenthesage(expression) ? "OK" : "INCORRECT");
}

/* Affiche le resultat d'un test de palindrome avec un format lisible. */
static void tester_palindrome(const char *mot)
{
    printf("  %-30s -> %s\n",
           mot,
           est_palindrome(mot) ? "palindrome" : "pas un palindrome");
}

int main(void)
{
    printf("=== Verification de parenthesage ===\n");
    tester_parenthesage("()");
    tester_parenthesage("()[]{}");
    tester_parenthesage("([{}])");
    tester_parenthesage("(a + b) * [c - d]");
    tester_parenthesage("((a + b)");
    tester_parenthesage("[a + (b * c})]");
    tester_parenthesage("a + b) * (c");

    printf("\n=== Detection de palindromes ===\n");
    tester_palindrome("kayak");
    tester_palindrome("radar");
    tester_palindrome("non");
    tester_palindrome("bonjour");
    tester_palindrome("ressasser");
    tester_palindrome("abcba");
    tester_palindrome("abba");
    tester_palindrome("abcd");

    return 0;
}
