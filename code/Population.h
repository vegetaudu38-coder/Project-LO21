#ifndef POPULATION_H
#define POPULATION_H

#include "individu.h"

/* Liste d'Individus. Une cellule de la liste 
 * indiv est l'individu contenu dans la cellule, 
 * suivant est le pointeur vers la cellule suivante 
 */
typedef struct CellulePop {
    Individu indiv;
    struct CellulePop *suivant;
} CellulePop;

/* le type Population représente le pointeur vers de tete de la liste */
typedef CellulePop *Population;

/* --- Fonctions outils --- */

/* Données : une population pop et un individu ind
 * Résultat : la population avec l'individu ajouté 
 */
Population ajouterIndividuPop(Population pop, Individu ind);

/* Données : une population pop 
 * Résultat : libère la mémoire allouée pour la population 
 */
void libererPopulation(Population pop);

/* Données : une population pop 
 * Résultat : (void) affiche les individus de la population 
 */
void afficherPopulation(Population pop);

/* Données : une population pop 
 * Résultat : le nombre d'individus dans la population 
 */
int taillePopulation(Population pop);

/* --- Opérations sur les populations --- */

/* Données : une taille de population taillePop
 * Résultat : une population initialisée avec la taille donnée
 */
Population initPopulation(int taillePop);
/* Données : une population pop 
 * Résultat : (void) trie les individus de la population 
 */
void trierPopulation(Population *pop);
/* Données : une population pop et un entier tSelect
 * Résultat : (void) sélectionne les tSelect meilleurs individus de la population 
 */
void selectionnerPopulation(Population *pop, int tSelect);
/* Données : une population pop et un double pCroisement
 * Résultat : (void) croise les individus de la population 
 */
void croiserPopulation(Population *pop, double pCroisement);
/* Données : une population pop
 * Résultat : l'individu de meilleure qualité dans la population 
 */
Individu trouverMeilleurInd(Population pop);

#endif
