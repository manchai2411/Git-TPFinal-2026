#ifndef FILE_H
#define FILE_H

#include "grid.h"

/* Le format de fichier utilise toujours ces symboles, quels que soient les réglages d'affichage. */
#define FILE_ALIVE 'X'
#define FILE_DEAD  '.'

#define SAVES_DIR "saves"

/* Sauvegarde la grille dans le fichier path. Retourne 0 si OK, -1 si erreur. */
int saveGrid(Cell **grid, const char *path);

/*
 * Charge une grille depuis le fichier path.
 * Retourne la nouvelle grille, ou NULL si le fichier n'existe pas, est invalide
 * ou si l'allocation échoue (le message d'erreur est alors placé dans *error).
 */
Cell **loadGrid(const char *path, const char **error);

#endif
