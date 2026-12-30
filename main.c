#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "Grille.h"
#include "Serpent.h"
#include "liste_Section.h"
#include "Fonction_Jeu.h"

int main(int argc, char ** argv) {
    int n, m; /* Dimensions de la grille (lignes, colonnes)*/
    int delai; /* Délai entre les mouvements du serpent, en dixièmes de seconde*/
    struct Grille * g; /*Déclaration d'un pointeur vers une grille*/
    struct Serpent * serp; /*Déclaration d'un pointeur vers un serpent*/

    /* Vérification du nombre d'arguments passés en ligne de commande*/
    if (argc != 4) {
        fprintf(stderr, "Utilisation : %s lignes colonnes delai\nExemple : %s 15 20 2\n", argv[0], argv[0]);
        exit(1); /* Sortie du programme avec un code d'erreur*/
    }
   
    n = atoi(argv[1]);
    m = atoi(argv[2]);
    delai = atoi(argv[3]);

    /* Vérification des arguments avant toute allocation (atoi renvoie 0 si ce n'est pas un nombre)*/
    if (n < 2 || m < 2 || n > 200 || m > 200 || delai < 1 || delai > 255) {
        fprintf(stderr, "Arguments invalides : lignes et colonnes entre 2 et 200, delai entre 1 et 255\n");
        exit(1); /* Sortie du programme avec un code d'erreur*/
    }

    srand(time(NULL)); /* Initialisation du générateur aléatoire, une seule fois*/

    /* Allocation d'une grille avec les dimensions spécifiées en argument*/
    g = Grille_allouer(n, m);

    /* Création d'un serpent avec les dimensions de la grille*/
    serp = creer_serpent(g->n, g->m);

    /* Lancement du jeu avec la grille, le serpent et le délai spécifiés*/
    Jouer_Serpent(g, serp, delai);

    /* Désallocation de la mémoire allouée pour le serpent et la grille*/
    desalouer_serpent(&serp);
    Grille_desallouer(&g);

    printf("\n\nbye bye !\n");

    return EXIT_SUCCESS; /* Fin du programme avec un code de succès*/
}
