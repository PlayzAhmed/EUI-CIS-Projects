#ifndef GENERATOR_H
#define GENERATOR_H

/*
- File: src/core/grid_generator.h
- Layer: Core Engine — Stage 1 Full Sudoku Grid Generator Declarations
*/

using namespace std;
const int SIZE = 9;

// Top-left {row, col} starting coordinates for each of the nine 3x3 boxes
extern const int BOX[SIZE][2];

// Generated 9x9 Sudoku grid and bitmasks tracking used digits (bits 1..9)
extern int grid[SIZE][SIZE];
extern int row[SIZE];
extern int col[SIZE];
extern int box[SIZE];

// Orchestrates Stage 1 to produce a complete, valid 9x9 Sudoku solution
void generateFullBoard();

#endif