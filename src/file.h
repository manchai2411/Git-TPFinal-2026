#ifndef FILE_H
#define FILE_H

#include "grid.h"

/* Le format de fichier utilise toujours ces symboles, quels que soient les réglages d'affichage. */
#define FILE_ALIVE 'X'
#define FILE_DEAD  '.'

#define SAVES_DIR "saves"

/* Sauvegarde la grille dans le fichier path. Retourne 0 si OK, -1 si erreur. */
int saveGrid(Cell **grid, const char *path);

#endif
