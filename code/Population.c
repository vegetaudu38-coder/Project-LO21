#include <stdio.h>
#include <stdlib.h>
#include "Population.h"

/* Ajoute un individu au début de la liste et renvoie la nouvelle tête. */
Population ajouterIndividuPop(Population pop, Individu ind)
{
    CellulePop *c = malloc(sizeof(CellulePop));
    if (c == NULL) {
        fprintf(stderr, "Erreur allocation mémoire\n");
        exit(EXIT_FAILURE);
    }
    c->indiv = ind;
    c->suivant = pop;
    return c;
}

/* Libère la mémoire de chaque individu et de chaque cellule de la liste. */
void libererPopulation(Population pop)
{
    CellulePop *temp;
    while (pop != NULL) {
        temp = pop;
        pop = pop->suivant;
        libererIndividu(temp->indiv);
        free(temp);
    }
}

/* Affiche la valeur, la qualité et les bits de chaque individu. */
void afficherPopulation(Population pop)
{
    int i = 1;
    while (pop != NULL) {
        printf("Individu %d | Valeur: %d | Qualite: %f | Bits : ",
               i++, decoder(pop->indiv), qualite(pop->indiv));
        afficherIndividu(pop->indiv);
        pop = pop->suivant;
    }
}

/* Compte les individus en parcourant la liste. */
int taillePopulation(Population pop)
{
    int t = 0;
    while (pop != NULL) {
        t++;
        pop = pop->suivant;
    }
    return t;
}

/* Copie les bits d'un individu dans de nouvelles cellules. */
static Individu copierIndividu(Individu src)
{
    Individu copie = NULL;
    Individu *fin = &copie;
    Individu courant = src;

    while (courant != NULL) {
        Individu cellule = malloc(sizeof(Cellule));
        if (cellule == NULL) {
            fprintf(stderr, "Erreur allocation mémoire\n");
            exit(EXIT_FAILURE);
        }
        cellule->bit = courant->bit;
        cellule->suivant = NULL;
        *fin = cellule;
        fin = &(cellule->suivant);
        courant = courant->suivant;
    }
    return copie;
}

/* Crée une population de taillePop individus aléatoires de longIndiv bits. */
Population initPopulation(int taillePop)
{
    Population pop = NULL;
    int i;
    for (i = 0; i < taillePop; i++)
        pop = ajouterIndividuPop(pop, initIter(longIndiv));
    return pop;
}

/* Sépare les individus selon leur qualité : au moins celle du pivot, ou moins. */
static void partitionner(Population reste, double qPivot,
                         Population *inf, Population *sup)
{
    *inf = NULL;
    *sup = NULL;

    while (reste != NULL) {
        Population suivant = reste->suivant;
        if (qualite(reste->indiv) >= qPivot) {
            reste->suivant = *sup;
            *sup = reste;
        } else {
            reste->suivant = *inf;
            *inf = reste;
        }
        reste = suivant;
    }
}

/* Trie les individus de la meilleure à la moins bonne qualité. */
static Population quicksortPop(Population pop)
{
    if (pop == NULL || pop->suivant == NULL)
        return pop;

    /* Le premier individu sert de point de comparaison : c'est le pivot. */
    Population pivot = pop;
    double qPivot = qualite(pivot->indiv);
    Population inf, sup;

    partitionner(pop->suivant, qPivot, &inf, &sup);
    pivot->suivant = NULL;

    /* Trie les deux groupes de la même façon. */
    sup = quicksortPop(sup);
    inf = quicksortPop(inf);

    /* Assemble la liste : groupe supérieur, pivot, groupe inférieur. */
    pivot->suivant = inf;
    if (sup == NULL)
        return pivot;

    Population courant = sup;
    while (courant->suivant != NULL)
        courant = courant->suivant;
    courant->suivant = pivot;
    return sup;
}

/* Trie la population et met à jour le début de la liste. */
void trierPopulation(Population *pop)
{
    if (pop != NULL)
        *pop = quicksortPop(*pop);
}

/* Forme des paires au hasard et croise des copies, sans changer la taille. */
void croiserPopulation(Population *pop, double pCroisement)
{
    int n, i, j, k;
    Population courant, nouvelle = NULL;
    CellulePop **tab;
    int *ordre;

    if (pop == NULL || *pop == NULL)
        return;

    n = taillePopulation(*pop);
    if (n < 2)
        return;

    tab = malloc(n * sizeof(CellulePop *));
    ordre = malloc(n * sizeof(int));
    if (tab == NULL || ordre == NULL) {
        fprintf(stderr, "Erreur allocation mémoire\n");
        exit(EXIT_FAILURE);
    }

    /* Range les cellules dans un tableau pour y accéder par leur numéro. */
    courant = *pop;
    for (i = 0; i < n; i++) {
        tab[i] = courant;
        ordre[i] = i;
        courant = courant->suivant;
    }

    /* Mélange les numéros pour former les paires au hasard. */
    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        k = ordre[i];
        ordre[i] = ordre[j];
        ordre[j] = k;
    }

    /* Copie les deux individus, croise les copies et les ajoute à la nouvelle liste. */
    for (i = 0; i + 1 < n; i += 2) {
        Individu a = copierIndividu(tab[ordre[i]]->indiv);
        Individu b = copierIndividu(tab[ordre[i + 1]]->indiv);
        croiser(a, b, pCroisement);
        nouvelle = ajouterIndividuPop(nouvelle, a);
        nouvelle = ajouterIndividuPop(nouvelle, b);
    }

    /* S'il reste un individu sans partenaire, le copie sans le croiser. */
    if (n % 2 == 1)
        nouvelle = ajouterIndividuPop(nouvelle, copierIndividu(tab[ordre[n - 1]]->indiv));

    /* Remplace l'ancienne population et libère les tableaux temporaires. */
    libererPopulation(*pop);
    *pop = nouvelle;

    free(tab);
    free(ordre);
}

/* Garde les tSelect premiers individus, puis les recopie pour retrouver la taille initiale.
   La liste doit déjà être triée pour que les premiers soient les meilleurs. */
void selectionnerPopulation(Population *pop, int tSelect)
{
    Population garde, aSupprimer, queue, source;
    int taille, k, i;

    if (pop == NULL || *pop == NULL || tSelect <= 0)
        return;

    taille = taillePopulation(*pop);
    if (tSelect >= taille)
        return;

    /* Trouve le dernier individu à garder. */
    garde = *pop;
    for (i = 1; i < tSelect; i++)
        garde = garde->suivant;

    /* Coupe la liste et libère les individus non retenus. */
    aSupprimer = garde->suivant;
    garde->suivant = NULL;
    libererPopulation(aSupprimer);

    /* Ajoute des copies des individus retenus à la fin de la liste. */
    queue = garde;
    source = *pop;
    k = 0;
    for (i = tSelect; i < taille; i++) {
        Population cellule = malloc(sizeof(CellulePop));
        Individu copie = copierIndividu(source->indiv);
        if (cellule == NULL) {
            fprintf(stderr, "Erreur allocation mémoire\n");
            exit(EXIT_FAILURE);
        }
        cellule->indiv = copie;
        cellule->suivant = NULL;
        queue->suivant = cellule;
        queue = cellule;

        source = source->suivant;
        k++;
        if (k == tSelect) { /* Repart du premier individu retenu. */
            source = *pop;
            k = 0;
        }
    }
}

/* Cherche l'individu de meilleure qualité et le renvoie sans le copier.
   Renvoie NULL si la population est vide. */
Individu trouverMeilleurInd(Population pop)
{
    Population best;
    if (pop == NULL)
        return NULL;

    best = pop;
    for (pop = pop->suivant; pop != NULL; pop = pop->suivant) {
        if (qualite(pop->indiv) > qualite(best->indiv))
            best = pop;
    }
    return best->indiv;
}
