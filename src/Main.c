#include "graphics/graphics.h"
#include "IO/input.h"
#include "pathfinder/pathfinder.h"
#include "graphics/ui.h"
#include "maze/MatrixGenerator.h"

#define MAZE_PIXELS 192

static node **matrix;
static int savedLength;
static int savedCost;
static int resultStatus[3];
static int resultSteps[3];
static int resultCost[3];

/* algorithm names indexed by the algorithm selection */
static const char *algorithmNames[4] = {
    "BFS", "DFS", "DIJKSTRA", "ALL"
};

/* A function that is called when the processor has a hardware interrupt */
void handle_interrupt(unsigned cause){ //cause identifies the source of the interrupt.
    (void)cause; //mark the parameter as intentionally used
}

/* shows the first maze when program is run */
static void showTestMaze(int dim, int wallsOn){
    matrix = generateMaze(dim, wallsOn); //create maze with the selected size(dim) and wall setting, and store its pointer in matrix.

    if (matrix == 0) // matrix == 0 (pointer is null, no valid matrix returned)
        return; //stop showTestMaze() if maze generation somehow failed
 
    int cellSize = MAZE_PIXELS / dim; //labyrinths width is 192 pixels, if dim is 8 then each box is 24x24 pixels

    clearScreen(); //sets all pixels in the screen to black
    drawMaze(matrix, dim, 8, 24, cellSize); //draw the maze at (8, 24) using cellSize pixels per cell 

    drawText(8, 4, "MAZERUNNER", COLOR_WHITE); //draw the title of the program in white at positon (8, 4) (TOP LEFT)
    drawNumber(80, 4, dim, COLOR_GREEN); //display the maze dimension(dim) in green at position (80, 4) (next to title)

    drawInstructions(); //display the instructions for the switches and button (inside graphics.c).
}

/* if path found in algorithm, algorithm calls pathFound */
void pathFound(node **maze, int dim, const int *reversePath, int length){
    savedLength = length; //length is numbOf nodes and copies it into savedLength
    savedCost = 0; //resets the savedCost before counting the cost.

    /* Sums the total cost of each node for the path found (all nodes weight) */
    for (int i = 1; i < length - 1; i++) { // index 0 is goalNode and length - 1 is the end note (skip start and end node) 
        int id = reversePath[i]; //get the current nodes ID
        int row = id / dim;      //convert ID to a row index (Row1: index=0-7, row2: index=7-15 ...) gives us row number
        int column = id % dim;   //convert the ID into a column index 19%8=3 <- the rest gives us column

        savedCost += maze[row][column].weight; //add the nodes weight to the total cost and repeat for each node between goal and start.
    }

    drawSolution(maze, dim, reversePath, length, MAZE_PIXELS / dim); // reversePath is an array of node IDs representing the path from goal to start.
}

static int runAlgorithm(int algorithm, int dim){
    savedLength = 0; //Resets the saved path length and cost before running the algorithm
    savedCost = 0;

    //matrix(labyrinth, walls and start/finish), dim(numbOf boxes row and column), 8 pixels from the left, 24 pixels from the top, MAZE_PIXELS(each box size in pixles)
    drawMaze(matrix, dim, 8, 24, MAZE_PIXELS / dim); //Redraw the maze to remove the previous highlighted path. MAZE_PIXELS=192

    int result = -2; //defaults to a error until an algortihm returns a result. Could be int "result;" idk what is standard.

    switch (algorithm) { //switch chooses what algorithm to run, or return an error if selection is invalid. algorithm is set in input.c.
        case 0:
            result = bfs(matrix, dim);
            break;
        case 1:
            result = dfs(matrix, dim);
            break;
        case 2:
            result = dijkstra(matrix, dim);
            break;
        default:
            return -2;
    }

    //result >=0 means success, savedLength is numbOf nodes in path. 
    if (result >= 0 && savedLength > 0) {// result is numbOf steps for BFS and DFS but cost for Dijkstra
        resultStatus[algorithm] = 0; //success
        resultSteps[algorithm]  = savedLength - 1; //moves between nodes
        resultCost[algorithm]   = savedCost; //total path cost
    } else {
        resultStatus[algorithm] = result == -1 ? -1 : -2; // if result == -1 -> save -1 else -2
    }
    return result; //return the algorithms result
}

int main(void){
    InputState input; //get settings, algorithm, size and if walls are on

    input_init(); 
    input_update(&input);

    showTestMaze(8 << input.sizeChoice, input.wallsOn); //first maze that shows (8 << input.sizeChoice means 8x1,2,3=8x8,16x16.....)input.wallsOn either 1 or 0

    int previousSizeChoice = input.sizeChoice;
    int previousWallsOn = input.wallsOn;

    while (1) { //goes on forever (continue), if button pressed and settings changed (next if) then generate new maze
        input_update(&input);

        if (!input.startPressed)
            continue;

        int mazeSize = 8 << input.sizeChoice;

        if (input.sizeChoice != previousSizeChoice || input.wallsOn != previousWallsOn || input.newMaze) { //At least one statement has to be true to generate a new maze. No settings changed=no new maze

            showTestMaze(mazeSize, input.wallsOn);

            previousSizeChoice = input.sizeChoice;
            previousWallsOn = input.wallsOn;
        } else {
            drawMaze(matrix, mazeSize, 8, 24, MAZE_PIXELS / mazeSize); //else the previous maze is reused so that you can run different alogrithms on same maze
        }

    //x, y, width, height and color. Origin (0, 0) is left top left. (208, 0) is top right. (Change pixelcolor to black)
        drawRectangle(208, 0, 112, 24, COLOR_BLACK); //Clear the algorithm name and status in the upper right area.
        drawRectangle(8, 226, 192, 10, COLOR_BLACK); //Clear the previous results (STEPS and COST) below the maze.
        drawRectangle(208, 24, 112, 64, COLOR_BLACK); //Clear any previous comparsion table and redraw the instructions
        drawInstructions();

        if (input.algorithm == 3) { //if ALL is chosen 11=ALL. 2 is djikstra etc.
            for (int i = 0; i < 3; i++)
                runAlgorithm(i, mazeSize);

            drawComparison(algorithmNames, resultStatus, resultSteps, resultCost); //draws the comparisontable
            continue;
        }

        int result = runAlgorithm(input.algorithm, mazeSize); //runs chosen algortihm and saves the result. result >= path found, == -1 no path, == -2 error found 

        drawResult(algorithmNames[input.algorithm], result, savedLength, savedCost); // draws result on screen. array name, result, numbOfnodes, sum of cost for the way found.
    }
}
