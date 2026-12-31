#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "Population.h"

/* Demande un entier et le redemande tant qu'il est hors des bornes */
/* Données : msg est le message à afficher, min et max sont les bornes 
 * Résultat : l'entier lu 
 * Lexique : v est l'entier lu 
 */
static int lireEntier(const char *msg, int min, int max)
{
    int v;

    do {
        printf("%s (%d-%d) : ", msg, min, max);

        if (scanf("%d", &v) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
                /* Vide l'entree invalide */
            }
            printf("Entree invalide. Recommencez.\n");
            v = min - 1;
        }
    } while (v < min || v > max);

    return v;
}

/* Lance une simulation complete */
/* Lexique : taillePop est la taille de la population, tauxSelection est le taux de selection, nGen est le nombre de generations */
static void lancerSimulation(void)
{
    int taillePop;
    int tauxSelection;
    int nGen;
    int tSelect;
    int g;
    double pCroise = 0.5;
    Population pop;
    Individu meilleur;
    int x;
    double X;

    taillePop = lireEntier("Taille de la population", 20, 200);
    tauxSelection = lireEntier("Taux de selection en %", 10, 90);
    nGen = lireEntier("Nombre de generations", 20, 200);

    tSelect = taillePop * tauxSelection / 100;

    /* S'assurer qu'au moins un individu est conserve */
    if (tSelect < 1)
        tSelect = 1;

    printf("\nLancement de la simulation...\n");
    printf("Population : %d individus\n", taillePop);
    printf("Selection  : %d individus\n", tSelect);
    printf("Generations: %d\n\n", nGen);

    pop = initPopulation(taillePop);

    for (g = 0; g < nGen; g++) {
        croiserPopulation(&pop, pCroise);
        trierPopulation(&pop);
        selectionnerPopulation(&pop, tSelect);
    }

    trierPopulation(&pop);
    meilleur = trouverMeilleurInd(pop);

    if (meilleur != NULL) {
        x = decoder(meilleur);
        X = ((double)x / pow(2.0, longIndiv)) * (B - A) + A;

        printf("Meilleur individu :\n");
        printf("Bits    : ");
        afficherIndividu(meilleur);
        printf("Valeur  : %d\n", x);
        printf("X       : %f\n", X);
        printf("Qualite : %f\n", qualite(meilleur));
    }

    libererPopulation(pop);
}

int main(void)
{
    int choix;

    srand((unsigned int)time(NULL));

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Lancer une simulation\n");
        printf("2. Quitter\n");
        printf("===========================\n");

        choix = lireEntier("Votre choix", 1, 2);

        switch (choix) {
            case 1:
                lancerSimulation();
                break;

            case 2:
                printf("Au revoir !\n");
                break;
        }
    } while (choix != 2);

    return 0;
}