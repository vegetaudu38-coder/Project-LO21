#include "individu.h"

/* ---------- Outils ---------- */

/* Ajoute un bit en tête de liste et renvoie la nouvelle tête */
Individu ajouterEnTete(Individu ind, Bit b)
{
    Cellule *c = (Cellule *)malloc(sizeof(Cellule));
    if (c == NULL) {
        fprintf(stderr, "Erreur d'allocation\n");
        exit(EXIT_FAILURE);
    }
    c->bit = b;
    c->suivant = ind;
    return c;
}

/* Libère toutes les cellules de l'individu */
void libererIndividu(Individu ind)
{
    Cellule *tmp; 
    while (ind != NULL) {
        tmp = ind;  /* retient l'adresse de la cellule à libérer */
        ind = ind->suivant;
        free(tmp);
    }
}

/* Affiche les bits de gauche à droite */
void afficherIndividu(Individu ind)
{
    Individu courant;
    courant = ind;                   
    while (courant != NULL)  {
        printf("%d", courant->bit); 
        courant = courant->suivant;  
    }                                
    printf("\n");                    
}


/* ---------- Initialisation aléatoire ---------- */

/* Version itérative */
Individu initIter(int n)
{
    Individu ind = NULL;
    int i=0;
    while (i < n) {
        ind = ajouterEnTete(ind, (Bit)(rand() % 2));  
        i++;
    }
    return ind;
}

/* Version récursive */
Individu initRec(int n)
{
    if (n == 0)
        return NULL;
    return ajouterEnTete(initRec(n - 1), (Bit)(rand() % 2)); /* %2 pour obtenir 0 ou 1 */
}

/* ---------- Décodage ---------- */

/* Convertit la liste de bits (bit de poids fort en tête) en entier */
/* Lexique : valeur est la valeur décimale de l'individu, courant est un pointeur vers la cellule courante de l'individu 
 */
int decoder(Individu ind)
{
    int valeur = 0;
    Individu courant = ind;

    while (courant != NULL)
    {
        valeur = 2 * valeur + courant->bit;
        courant = courant->suivant;
    }

    return valeur;
}


/* ---------- Croisement ---------- */

/* Pour chaque position, échange les bits des deux individus avec la probabilité pCroise */
/* Lexique : tmp est un bit temporaire, tirage est un nombre aléatoire dans [0,1] */
void croiser(Individu ind1, Individu ind2, double pCroise)
{
    Bit tmp;
    double tirage;
    while (ind1 != NULL && ind2 != NULL) {
        tirage = (double)rand() / RAND_MAX;   /* réel dans [0,1] */
        if (tirage < pCroise) {   /* si le tirage est inférieur à la probabilité de croisement, on effectue le croisement */
            tmp = ind1->bit;   /* retient la valeur du bit de ind1 */
            ind1->bit = ind2->bit;
            ind2->bit = tmp;
        }
        ind1 = ind1->suivant;
        ind2 = ind2->suivant;
    }
}

/* ---------- Qualité ---------- */

/* Mise à l'échelle de x dans [A, B], puis calcul de la qualité */
/* Lexique : x est la valeur décimale de l'individu, X est la valeur mise à l'échelle dans [A, B] */
double qualite(Individu ind)
{
    int x = decoder(ind);
    double X = ((double)x / pow(2.0, longIndiv)) * (B - A) + A;   /* mise à l'échelle dans [A, B] */
#ifdef FONCTION_F2  /* Si la fonction f2 est utilisée */
    return -log(X);     /* f2(x) = -ln(X) */
#else
    return -X * X;      /* f1(x) = -X^2 */
#endif
}
