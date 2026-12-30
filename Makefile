CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99
OBJ = main.o Fonction_Jeu.o Grille.o Serpent.o liste_Section.o liste_Mouvement.o

all: snake

# lier l'exécutable
snake: $(OBJ)
	$(CC) -o $@ $(OBJ) -lncurses

# compiler chaque module (tout est recompilé si un .h change)
%.o: %.c $(wildcard *.h)
	$(CC) $(CFLAGS) -c $< -o $@

# nettoyer les fichiers générés
clean:
	rm -f *.o snake

.PHONY: all clean
