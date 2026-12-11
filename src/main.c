/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"
#include "file.h"

#define NAME_MAX_LENGTH 64
#define PATH_MAX_LENGTH 256

/* Demande un nom et sauvegarde la grille dans saves/<nom>.txt. */
static void saveMenu(Cell **grid)
{
    char name[NAME_MAX_LENGTH];
    char path[PATH_MAX_LENGTH];

    if (askString("Nom de la sauvegarde : ", name, sizeof(name)) != 0) {
        return;
    }
    if (strchr(name, '/') != NULL || strchr(name, '\\') != NULL) {
        printf("Erreur : le nom ne doit pas contenir de '/' ni de '\\'.\n");
        return;
    }

    snprintf(path, sizeof(path), "%s/%s.txt", SAVES_DIR, name);
    if (saveGrid(grid, path) != 0) {
        printf("Erreur : impossible d'écrire dans %s.\n", path);
        return;
    }
    printf("Grille sauvegardée dans %s.\n", path);
}

/*
 * Demande un chemin et charge la grille. En cas d'erreur, la grille courante est conservée.
 * Retourne 1 si une nouvelle grille a été chargée, 0 sinon.
 */
static int loadMenu(Cell ***grid)
{
    char path[PATH_MAX_LENGTH];
    const char *error = NULL;

    if (askString("Chemin du fichier (ex. patterns/glider.txt) : ", path, sizeof(path)) != 0) {
        return 0;
    }

    Cell **loaded = loadGrid(path, &error);
    if (loaded == NULL) {
        printf("Erreur : %s. La grille actuelle est conservée.\n", error);
        return 0;
    }

    freeGrid(*grid);
    *grid = loaded;
    printf("Grille chargée depuis %s.\n", path);
    return 1;
}

int main(void)
{
    srand((unsigned int) time(NULL));

    Cell **grid = createRandomGrid();
    if (grid == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer la grille.\n");
        return EXIT_FAILURE;
    }

    int generation = 0;
    int option = -1;

    printGrid(grid, generation);

    while (option != 0) {
        printMenu();
        option = askInt("Votre choix : ");

        switch (option) {
            case 0:
                printf("Au revoir !\n");
                break;
            case 1:
                if (nextGeneration(grid) != 0) {
                    fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                    option = 0;
                    break;
                }
                generation++;
                printGrid(grid, generation);
                break;
            case 3:
                saveMenu(grid);
               break;
            case 4:
                if (loadMenu(&grid)) {
                    generation = 0;
                    printGrid(grid, generation);
                }
                break;
            default:
                printf("Option inconnue.\n");
                break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}
