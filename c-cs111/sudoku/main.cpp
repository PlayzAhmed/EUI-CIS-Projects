#include <iostream>
using namespace std;

const int SIZE = 9;

// Stores the top-left starting coordinates {row, col} for each of the nine 3x3 boxes.
// To traverse a specific box, start at its {row, col} and move 3 steps right and 3 steps down.
const int BOX[][2] = {
    {0, 0}, {0, 3}, {0, 6}, // Top row of boxes (0, 1, 2)
    {3, 0}, {3, 3}, {3, 6}, // Middle row of boxes (3, 4, 5)
    {6, 0}, {6, 3}, {6, 6}  // Bottom row of boxes (6, 7, 8)
};

// A complete, valid Sudoku board ready for testing.
// You can zero out specific cells (set to 0) to test your solver or digging algorithms.
int grid[SIZE][SIZE] = {
    {5, 3, 4, 6, 7, 8, 9, 1, 2},
    {6, 7, 2, 1, 9, 5, 3, 4, 8},
    {1, 9, 8, 3, 4, 2, 5, 6, 7},
    {8, 5, 9, 7, 6, 1, 4, 2, 3},
    {4, 2, 6, 8, 5, 3, 7, 9, 1},
    {7, 1, 3, 9, 2, 4, 8, 5, 6},
    {9, 6, 1, 5, 3, 7, 2, 8, 4},
    {2, 8, 7, 4, 1, 9, 6, 3, 5},
    {3, 4, 5, 2, 8, 6, 1, 7, 9}
};

int main() {
    // Print the entire 9x9 Sudoku grid
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cout << grid[i][j] << " ";
        }
        cout << endl;
    }

    cout << "\n--- Example: Traversing Box 0 ---" << endl;
    // How to iterate through all 9 cells of a specific box `b` (0 to 8):
    int b = 0;
    int startRow = BOX[b][0];
    int startCol = BOX[b][1];

    for (int r = startRow; r < startRow + 3; r++) {       // Move 3 steps down
        for (int c = startCol; c < startCol + 3; c++) {   // Move 3 steps right
            cout << grid[r][c] << " ";
        }
        cout << endl;
    }
    
    return 0;
}