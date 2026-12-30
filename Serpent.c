#include <stdlib.h>
#include <stdio.h>
#include "Serpent.h"

/* Fonction pour créer un serpent avec une section initiale au centre de la grille */
struct Serpent * creer_serpent(int n, int m) {
    /* Allocation de mémoire pour la structure Serpent */
    struct Serpent * serp = malloc(sizeof(struct Serpent));
   
    /* Initialisation des coordonnées du serpent au centre de la grille */
    serp->x = (m / 2); /* x : colonne */
    serp->y = (n / 2); /* y : ligne */
   
    /* Création de la liste de sections du serpent avec une section initiale de taille 1 et couleur 41 (rouge)*/
    serp->chaine = creer_liste();
    ajout_debut_liste(serp->chaine, creer_section(1, 41));
   
    /*Création de la liste de mouvements du serpent*/
    serp->mouvement = creer_liste_mouvement();
   
    return serp; /* Retourne le serpent créé */
}

/* Parcourt le corps depuis la tête, en suivant les virages, et cherche une case égale à la tête */
int serpent_se_mord(struct Serpent * serp, enum Direction sens) {
    int i, x = serp->x, y = serp->y, tete = 1;
    struct Section * s;
    struct Case * c = serp->mouvement->premier;

    for (s = serp->chaine->premier; s != NULL; s = s->suivant) {
        for (i = 0; i < s->taille; i++) {
            if (!tete && x == serp->x && y == serp->y)
                return sens != NEUTRE;
            tete = 0;
            if (c != NULL && x == c->x && y == c->y) {
                sens = c->sens;
                c = c->suivant;
            }
            switch (sens) {
                case HAUT:   y++; break;
                case BAS:    y--; break;
                case GAUCHE: x++; break;
                case DROITE: x--; break;
                case NEUTRE: break;
            }
        }
    }
    return 0;
}

/* Libère les deux listes puis la structure du serpent */
void desalouer_serpent(struct Serpent ** serp) {
    if (*serp != NULL) {
        desalouer_liste(&(*serp)->chaine);
        desalouer_liste_mouvement(&(*serp)->mouvement);
        free(*serp);
        *serp = NULL;
    }
}
