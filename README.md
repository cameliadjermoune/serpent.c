# Snake en C

Jeu du serpent dans le terminal, écrit en C. Le serpent est représenté par des listes chaînées et l'affichage utilise ncurses et les couleurs du terminal.

## Aperçu

`##` représente le serpent et `@@` le fruit. Dans le jeu, ce sont des cases de couleur.

```text
 . . . . . . . . . .
 . . . . . . . . . .
 . . . . . . . .@@ .
 . . . . . . . . . .
 . . . . . . .## . .
 . . . . . . .## . .
 . . .########## . .
 . . . . . . . . . .
```

## Fonctionnalités

- Taille de la grille et vitesse choisies au lancement
- Le serpent s'allonge d'une ou deux cases à chaque fruit, avec une couleur aléatoire
- Le corps suit les virages de la tête
- La partie s'arrête si le serpent touche un mur ou se mord

## Lancer le jeu

Il faut `gcc`, `make` et ncurses (Linux, ou WSL sous Windows). Sous Debian ou Ubuntu :

```bash
sudo apt install build-essential libncurses-dev
```

Puis :

```bash
make
./snake 15 20 2
```

Les trois arguments sont le nombre de lignes, le nombre de colonnes et le délai entre deux mouvements, en dixièmes de seconde (plus il est petit, plus le jeu est rapide). La grille doit tenir dans la fenêtre du terminal.

| Touche | Action |
| --- | --- |
| Flèches | Diriger le serpent |
| `a` | Quitter |

## Organisation du code

| Fichier | Rôle |
| --- | --- |
| `main.c` | Lecture des arguments et lancement |
| `Fonction_Jeu.c` | Boucle de jeu : clavier, déplacements, collisions |
| `Grille.c` | Grille, fruit et affichage |
| `Serpent.c` | Création du serpent, détection de la morsure |
| `liste_Section.c` | Liste chaînée des sections du corps |
| `liste_Mouvement.c` | Liste chaînée des virages |

## Comment le corps suit la tête

Le programme n'enregistre pas la position de chaque case du corps. Il garde la position de la tête et la liste des virages. À chaque virage, il ajoute en début de liste la case et la direction que suivait le serpent juste avant. Pour dessiner le corps, il part de la tête, remonte en sens inverse et change de direction à chaque virage rencontré.

## Pistes d'amélioration

- Afficher un score
- Supprimer les virages que la queue a déjà dépassés
- Accélérer le jeu au fil de la partie
