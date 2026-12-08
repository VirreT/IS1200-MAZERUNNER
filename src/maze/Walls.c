//----------------------------
//--------- walls.c ----------
//----------------------------

/* Walls are created as horizontal or vertical segments with random positions and lengths.
   Segments of five cells or more contain a gap, and start and destination cells are preserved. */

#include "maze/walls.h"

void buildWalls(node **matrix, int dim, unsigned int (*randomValue)(void))
{
    if (!matrix || !randomValue || dim <= 0) //stop if either pointer is null or the maze dimension is invalid
        return;

    int segments = dim * dim / 25; //create one wall segment per 25 maze cells. I.E. bigger mazes gets additional wall segements

    if (segments < 5)
        segments = 5; //ensure that at least 5 wall segments are attempted.

        /* wall generation */
    for (int segment = 0; segment < segments; segment++) { //attempt to create one wall segment per iteration of the loop
        int row = (int)(randomValue() % (unsigned int)dim); //choose a random starting row within the maze
        int column = (int)(randomValue() % (unsigned int)dim); //choose a random starting column within the maze.
        int vertical = (int)(randomValue() % 2u); //randomly choose the wall direction using % 2u (gives us either 0 or 1): 0=horizontal and 1=vertical

        int length = 2 + (int)(randomValue() % (unsigned int)(dim / 8 + 2)); //choose a random wall length between 2 and dim / 8 + 3 cells.

        int gap = -1;

        if (length >= 5)
            gap = 1 + (int)(randomValue() % (unsigned int)(length - 2));

        for (int k = 0; k < length; k++) {
            int r = row + (vertical ? k : 0);
            int c = column + (vertical ? 0 : k);

            if (r >= dim || c >= dim)
                break;

            if (k == gap)
                continue;

            if (matrix[r][c].weight != 'S' &&
                matrix[r][c].weight != 'D')
                matrix[r][c].weight = '#';
        }
    }
}