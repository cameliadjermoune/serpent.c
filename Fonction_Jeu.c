#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include "Fonction_Jeu.h"
#include "Grille.h"
#include "Serpent.h"
#include "liste_Section.h"
#include "liste_Mouvement.h"

/* Enregistre un virage et renvoie la nouvelle direction.
   On garde l'ancienne direction : c'est elle que suit encore le corps derrière cette case.
   Le virage le plus récent est en tête de liste, car le corps est parcouru depuis la tête. */
static enum Direction tourner(struct Serpent *serp, enum Direction ancien, enum Direction nouveau) {
    if (nouveau != ancien)
        ajout_debut_liste_mouvement(serp->mouvement, creer_case(serp->x, serp->y, ancien));
    return nouveau;
}

/* Fonction principale pour jouer au jeu du serpent */
void Jouer_Serpent(struct Grille *g, struct Serpent *serp, int delai) {
    int ch; /* Variable pour stocker les entrées clavier */
    enum Direction sens = NEUTRE; /* Direction initiale du serpent */
    int mange; /* Vaut 1 si le serpent vient de manger le fruit */
    int couleur, longueur; /* Variables pour la couleur et la longueur des sections */

    /*Initialisation de ncurses et du clavier */
    initscr();
    raw();
    keypad(stdscr, TRUE);
    noecho();
    halfdelay(delai);

    /* Initialisation de la grille */
    Grille_vider(g); /* Vide la grille */
    Grille_remplir_serp(g, serp, sens); /*Affiche le serpent dans la grille*/
    Grille_tirage_fruit(g); /*Place un fruit sur une case libre */
    Grille_remplir_rouge(g, g->x, g->y); /* Affiche le fruit dans la grille*/
    Grille_redessiner(g); /*Redessine la grille*/
    refresh(); /* Rafraîchit l'affichage */

    /*Boucle principale du jeu */
    while ((ch = getch()) != 'a') { /* Continue jusqu'à ce que 'a' soit pressé*/
        /* Gestion des entrées clavier pour changer la direction du serpent */
        switch (ch) {
            case KEY_UP:
                if (sens != BAS)
                    sens = tourner(serp, sens, HAUT);
                break;
            case KEY_DOWN:
                if (sens != HAUT)
                    sens = tourner(serp, sens, BAS);
                break;
            case KEY_LEFT:
                if (sens != DROITE)
                    sens = tourner(serp, sens, GAUCHE);
                break;
            case KEY_RIGHT:
                if (sens != GAUCHE)
                    sens = tourner(serp, sens, DROITE);
                break;
        }

        /* Mise à jour des coordonnées du serpent en fonction de la direction */
        switch (sens) {
            case HAUT:
                serp->y--;
                break;
            case BAS:
                serp->y++;
                break;
            case DROITE:
                serp->x++;
                break;
            case GAUCHE:
                serp->x--;
                break;
            case NEUTRE:
                break; /* Le serpent attend la première touche */
        }

        /* Vérification de la collision avec le bord */
        if (serp->x < 0 || serp->x >= g->m || serp->y < 0 || serp->y >= g->n) {
            break;
        }

        /* Vérification de la collision du serpent avec lui-même */
        if (serpent_se_mord(serp, sens)) {
            break;
        }

        /* Vérification de la collision avec le fruit */
        mange = (serp->x == g->x && serp->y == g->y);
        if (mange) {
            longueur = (rand() % 2) + 1; /* Détermination de la longueur de la nouvelle section */
            couleur = (rand() % 6) + 41; /* Détermination de la couleur de la nouvelle section */
            ajout_fin_liste(serp->chaine, creer_section(longueur, couleur)); /* Ajout de la nouvelle section au serpent */
        }

        /* Mise à jour de la grille */
        Grille_vider(g); /*Vide la grillez*/
        Grille_remplir_serp(g, serp, sens); /* Affiche le serpent dans la grille */
        if (mange)
            Grille_tirage_fruit(g); /*Placement d'un nouveau fruit*/
        Grille_remplir_rouge(g, g->x, g->y); /* Affiche le fruit dans la grille */
        Grille_redessiner(g); /*Redessine la grille*/
        refresh(); /* Rafraîchit l'affichage */
    }

    /* Terminer la session ncurses */
    endwin();

    printf("Partie terminée !\n"); /* Message de fin de jeu */
}
