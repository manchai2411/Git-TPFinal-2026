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

/* Lit une ligne de la grille dans row. Retourne 0 si OK, -1 si la ligne est invalide. */
static int readRow(FILE *file, Cell *row)
{
    /* GRID_SIZE caractères + "\r\n" éventuel + '\0' */
    char buffer[GRID_SIZE + 3];

    if (fgets(buffer, sizeof(buffer), file) == NULL) {
        return -1; /* pas assez de lignes */
    }
    buffer[strcspn(buffer, "\r\n")] = '\0';

    if (strlen(buffer) != GRID_SIZE) {
        return -1; /* ligne trop courte ou trop longue */
    }
    for (int j = 0; j < GRID_SIZE; j++) {
        if (buffer[j] == FILE_ALIVE) {
            row[j].status = ALIVE;
        } else if (buffer[j] == FILE_DEAD) {
            row[j].status = DEAD;
        } else {
            return -1; /* caractère inconnu */
        }
    }
    return 0;
}

/* Vérifie qu'il ne reste que des lignes vides après la grille. */
static int onlyBlankLeft(FILE *file)
{
    int c;

    while ((c = fgetc(file)) != EOF) {
        if (c != '\n' && c != '\r') {
            return 0;
        }
    }
    return 1;
}

Cell **loadGrid(const char *path, const char **error)
{
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        *error = "fichier introuvable ou illisible";
        return NULL;
    }

    Cell **grid = createEmptyGrid();
    if (grid == NULL) {
        fclose(file);
        *error = "mémoire insuffisante";
        return NULL;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        if (readRow(file, grid[i]) != 0) {
            freeGrid(grid);
            fclose(file);
            *error = "format invalide (taille incorrecte ou caractère inconnu)";
            return NULL;
        }
    }

    if (!onlyBlankLeft(file)) {
        freeGrid(grid);
        fclose(file);
        *error = "format invalide (trop de lignes)";
        return NULL;
    }

    fclose(file);
    return grid;
}
