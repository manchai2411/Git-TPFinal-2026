/*
 * Game of Life — sauvegarde et chargement de grilles
 *
 * Format : GRID_SIZE lignes de GRID_SIZE caractères,
 * 'X' pour une cellule vivante, '.' pour une cellule morte, sans espace.
 */

#include <stdio.h>
#include <string.h>
#include "file.h"

int saveGrid(Cell **grid, const char *path)
{
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return -1;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            fputc(grid[i][j].status == ALIVE ? FILE_ALIVE : FILE_DEAD, file);
        }
        fputc('\n', file);
    }

    if (fclose(file) != 0) {
        return -1;
    }
    return 0;
}
