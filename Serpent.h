#ifndef SERPENT_H
#define SERPENT_H

#include "liste_Section.h"
#include "liste_Mouvement.h"


struct Serpent {
	
	int x;
	int y;
	
	struct Liste * chaine;	
	
	struct Liste_Mouvement * mouvement;
	
};

/* Fonction permertant d'alouer un espace pour le serpent et qui prend en entrée les dimensions de la grille */
struct Serpent * creer_serpent(int n, int m);

/* Renvoie 1 si la tête du serpent touche son propre corps, 0 sinon */
int serpent_se_mord(struct Serpent * serp, enum Direction sens);

/* Libère toute la mémoire du serpent et met le pointeur à NULL */
void desalouer_serpent(struct Serpent ** serp);

#endif
