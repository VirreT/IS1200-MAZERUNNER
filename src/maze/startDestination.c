//----------------------------
//---- StartDestination.c ----
//----------------------------

#include "maze/startDestination.h"

/* place the start by setting the selected cells weight to "S" */
void setStart(node **matrix, int dim)
{
    matrix[dim / 2 - 1][0].weight = 'S'; //Left edge, just above the middle. dim = 8 gives us matrix[3][0] row 3, column 0.
}

/* place the start by setting the selected cells weight to "D" */
void setDestination(node **matrix, int dim)
{
    matrix[dim / 2 + 1][dim - 1].weight = 'D'; //Right edge, just above the middle. dim = 8 gives us matrix[5][7] row 5, column 7.
}