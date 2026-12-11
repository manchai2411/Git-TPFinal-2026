#ifndef DISPLAY_H
#define DISPLAY_H

#include "grid.h"

#define SYMBOL_ALIVE 'X'
#define SYMBOL_DEAD  '.'

/* Affiche le numéro de génération puis la grille. */
void printGrid(Cell **grid, int generation);

/* Affiche le menu principal. */
void printMenu(void);

/* Pose une question et lit un entier au clavier (redemande tant que la saisie est invalide). */
int askInt(const char *question);

/* Pose une question et lit une chaîne non vide (sans le '\n') dans buffer. Retourne 0 si OK, -1 si fin d'entrée. */
int askString(const char *question, char *buffer, int size);

#endif
