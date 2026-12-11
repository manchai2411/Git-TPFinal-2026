/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"
#include "settings.h"

static void settingsMenu(Cell ***grid, int *generation)
{
    Settings *settings = getSettings();
    int choice;
    char buffer[64];

    do {
        printf("\n=== Paramètres ===\n");
        printf("1 - Changer les symboles\n");
        printf("2 - Nouvelle grille aléatoire (densité au choix)\n");
        printf("3 - Activer / désactiver les bords toriques\n");
        printf("0 - Retour\n");

        choice = askInt("Votre choix : ");

        switch (choice) {
            case 1:
                printf("Symbole vivant : ");

                if (fgets(buffer, sizeof(buffer), stdin)
                    && buffer[0] != '\n') {
                    settings->symbolAlive = buffer[0];
                }

                printf("Symbole mort : ");

                if (fgets(buffer, sizeof(buffer), stdin)
                    && buffer[0] != '\n') {
                    settings->symbolDead = buffer[0];
                }

                printf("Symboles modifiés.\n");
                break;

            case 2: {
                int density;

                do {
                    density = askInt("Densité (0 à 100) : ");

                    if (density < 0 || density > 100) {
                        printf("Pourcentage invalide.\n");
                    }

                } while (density < 0 || density > 100);

                int oldDensity = settings->density;
                settings->density = density;

                Cell **newGrid = createRandomGrid();

                if (newGrid == NULL) {
                    settings->density = oldDensity;
                    printf("Erreur : mémoire insuffisante.\n");
                    break;
                }

                freeGrid(*grid);
                *grid = newGrid;
                *generation = 0;

                printf("Nouvelle grille créée avec une densité de %d %%.\n",
                       density);

                printGrid(*grid, *generation);
                break;
            }

            case 3:
                settings->toroidal = !settings->toroidal;

                printf("Bords toriques : %s.\n",
                       settings->toroidal
                       ? "activés"
                       : "désactivés");
                break;

            case 0:
                break;

            default:
                printf("Option inconnue.\n");
                break;
        }

    } while (choice != 0);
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

            case 5:
                settingsMenu(&grid, &generation);
                printGrid(grid, generation);
                break;

            default:
                printf("Option inconnue.\n");
                break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}