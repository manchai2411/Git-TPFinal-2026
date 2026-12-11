/*
 * Game of Life — règles du jeu
 */

#include <stddef.h>
#include "rules.h"
#include "settings.h"

int countNeighboursAlive(Cell **grid, int row, int col)
{
    int count = 0;
    Settings *settings = getSettings();

    for (int i = row - 1; i <= row + 1; i++) {
        for (int j = col - 1; j <= col + 1; j++) {

            if (i == row && j == col) {
                continue;
            }

            int r = i;
            int c = j;

            if (settings->toroidal) {
                r = (i + GRID_SIZE) % GRID_SIZE;
                c = (j + GRID_SIZE) % GRID_SIZE;
            }

            if (r >= 0 && c >= 0 &&
                r < GRID_SIZE && c < GRID_SIZE) {

                if (grid[r][c].status == ALIVE) {
                    count++;
                }
            }
        }
    }

    return count;
}

int nextState(int status, int neighboursAlive)
{
    if (status == DEAD && neighboursAlive == 3) {
        return ALIVE;
    }

    if (status == ALIVE &&
        (neighboursAlive == 2 || neighboursAlive == 3)) {
        return ALIVE;
    }

    return DEAD;
}

int nextGeneration(Cell **grid)
{
    Cell **snapshot = copyGrid(grid);

    if (snapshot == NULL) {
        return -1;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int neighbours =
                countNeighboursAlive(snapshot, i, j);

            grid[i][j].status =
                nextState(snapshot[i][j].status, neighbours);
        }
    }

    freeGrid(snapshot);
    return 0;
}