#include <stdio.h>
#include <stdlib.h>

int sont_egales(char str1[], char str2[])
{
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0')
    {
        if (str1[i] != str2[i])
        {
            return 0;
        }
        i++;
    }

    if (str1[i] == '\0' && str2[i] == '\0')
    {
        return 1;
    }
    
    return 0;
}

void lire_premiere_ligne(FILE * f, char chaine[], int *length)
{
    int i = 0;
    char c;

    if (f == NULL) return;

    rewind(f);

    c = fgetc(f);
    while (c != EOF && c != '\n')
    {
        chaine[i] = c;
        i++;
        c = fgetc(f);
    }

    chaine[i] = '\0';
    *length = i;
}

int contient_la_ligne(FILE * f, char chaine[])
{
    char ligne_actuelle[1000];
    int i = 0;
    char c;

    if (f == NULL) return 0;

    rewind(f);

    c = fgetc(f);
    while (c != EOF)
    {
        if (c == '\n')
        {
            ligne_actuelle[i] = '\0';
            if (sont_egales(ligne_actuelle, chaine) == 1)
            {
                return 1;
            }
            i = 0;
        }
        else
        {
            ligne_actuelle[i] = c;
            i++;
        }
        c = fgetc(f);
    }

    if (i > 0)
    {
        ligne_actuelle[i] = '\0';
        if (sont_egales(ligne_actuelle, chaine) == 1)
        {
            return 1;
        }
    }

    return 0;
}

int compare_ligne(FILE *f, char *chaines[], int nb_chaines)
{
    int i;
    for (i = 0; i < nb_chaines; i++)
    {
        if (contient_la_ligne(f, chaines[i]) == 0)
        {
            return 0;
        }
    }
    return 1;
}

int main(void)
{
    FILE *f = fopen("donnees.txt", "w");
    if (f != NULL)
    {
        fprintf(f, "Bonjour\nSalut\nTest");
        fclose(f);
    }

    f = fopen("donnees.txt", "r");
    if (f == NULL) return 1;

    char str1[] = "Bonjour";
    char str2[] = "Bonjour";
    
    if (sont_egales(str1, str2))
    {
        printf("Egalite OK\n");
    }

    char recup[100];
    int taille;
    lire_premiere_ligne(f, recup, &taille);
    printf("Ligne 1: %s (Taille: %d)\n", recup, taille);

    if (contient_la_ligne(f, "Salut"))
    {
        printf("Le fichier contient Salut\n");
    }
    else
    {
        printf("Pas trouve\n");
    }

    fclose(f);
    return 0;
}