#ifndef INDIVIDU_H
#define INDIVIDU_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

/* Par défaut : fonction f1 (longIndiv = 8, A = -1, B = 1).
   Compilé avec -DFONCTION_F2 : fonction f2 (longIndiv = 16, A = 0.1, B = 5). */
#ifdef FONCTION_F2
#define longIndiv 16
#define A 0.1
#define B 5.0
#else
#define longIndiv 8
#define A (-1.0)
#define B (1.0)
#endif

/* Un bit est un caractère non signé */
typedef unsigned char Bit;

/* Un individu est une liste chaînée de bits */
typedef struct Cellule {
    Bit bit;
    struct Cellule *suivant;
} Cellule;

/* Un individu est un pointeur vers la première cellule de la liste */
typedef Cellule *Individu;

/* --- Outils --- */

/* Données : un individu ind et un bit b
 * Résultat : l'individu avec le bit ajouté en tête
 */
Individu ajouterEnTete(Individu ind, Bit b);

/* Données : un individu ind
 * Résultat : (void) libère la mémoire allouée pour l'individu
 */
void libererIndividu(Individu ind);

/* Données : un individu ind
 * Résultat : (void) affiche les bits de l'individu
 */
void afficherIndividu(Individu ind);

/* --- Initialisation aléatoire --- */

/* Données : un entier n
 * Résultat : un individu initialisé avec n bits aléatoires
 */
Individu initIter(int n);

/* Version récursive de initIter */
Individu initRec(int n);

/* --- Décodage, croisement, qualité --- */

/* Données : un individu ind
 * Résultat : la valeur décimale de l'individu à partir de ses bits
 */
int decoder(Individu ind);

/* Données : deux individus ind1 et ind2, une probabilité de croisement pCroise
 * Résultat : (void) croise les deux individus
 */
void croiser(Individu ind1, Individu ind2, double pCroise);

/* Données : un individu ind
 * Résultat : la qualité de l'individu
 */
double qualite(Individu ind);

#endif
