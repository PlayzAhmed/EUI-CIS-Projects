/*
Stage 1: Full Grid Generation — Seed the 3 diagonal 3x3 boxes randomly, then fill the remaining 54 cells using bitmask randomized backtracking.
Stage 1 Explanation: I created an array with full numbers (1-9), shuffled them, and filled the 3 independent diagonal boxes. After that, I used bitmasking to get all available options for each remaining cell, randomized them, and filled the board using backtracking until a valid Sudoku board was completed.

Stage 2: Iterative Digging — Remove cells in random order, running an MRV bitmask solver after each removal to ensure only 1 unique solution exists.

Stage 3: Difficulty Grading — Run a human-logic solver (Singles --> Pairs/Locked Candidates --> X-Wing) to verify the puzzle stays within your target difficulty tier.
*/

#include <iostream>
#include <algorithm>
#include <random>
#include <cstring>
using namespace std;

const int SIZE = 9;

// Top-left {row, col} starting coordinates for each of the nine 3x3 boxes
const int BOX[][2] = {
    {0, 0}, {0, 3}, {0, 6}, // Boxes 0, 1, 2 (Top band)
    {3, 0}, {3, 3}, {3, 6}, // Boxes 3, 4, 5 (Middle band)
    {6, 0}, {6, 3}, {6, 6}  // Boxes 6, 7, 8 (Bottom band)
};

static random_device rd;
static mt19937 rng(rd());

int grid[SIZE][SIZE];

// Bitmasks tracking used digits (bits 1..9) for each row, column, and 3x3 box
// Example: if digit 4 is present, bit 4 (1 << 4 = 16) is set to 1
int row[SIZE], col[SIZE], box[SIZE];

// Clears the grid and all bitmasks back to 0 before generating a fresh board
void resetBoard() {
    memset(grid, 0, sizeof(grid));
    memset(row, 0, sizeof(row));
    memset(col, 0, sizeof(col));
    memset(box, 0, sizeof(box));
}

// Step 1: Fill diagonal boxes (0, 4, 8) with random permutations of 1..9
// These 3 boxes share zero rows or columns, so they never conflict with each other
void seedDiagonalBoxes() {
    int nums[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    
    for (int b = 0; b <= 8; b += 4) { // b = 0 (top-left), 4 (center), 8 (bottom-right)
        int rw = BOX[b][0];
        int cl = BOX[b][1];
        int i = 0;

        shuffle(nums, nums + SIZE, rng);

        // Traverse the 3x3 box (3 steps down, 3 steps right)
        for (int r = rw; r < rw + 3; r++) {
            for (int c = cl; c < cl + 3; c++) {
                grid[r][c] = nums[i];
                int bit = (1 << nums[i]); // Create bitmask for digit nums[i]

                // Mark digit as used in its row, column, and box
                row[r] |= bit; 
                col[c] |= bit;
                box[b] |= bit;
                i++;
            }
        }
    }
}

// Step 2: Fill the remaining 54 empty cells using randomized bitmask backtracking
// Starts at idx = 3 because cells 0, 1, 2 are already filled by Box 0
bool fillRemainingCells(int idx = 3) {
    if (idx == 81) return true; // Base case: all 81 cells are filled

    int r = idx / 9;                  // Current row (0..8)
    int c = idx % 9;                  // Current col (0..8)
    int b = (r / 3) * 3 + (c / 3);    // Current 3x3 box index (0..8)

    // Skip cells already filled by the diagonal boxes
    if (grid[r][c] != 0) return fillRemainingCells(idx + 1);

    // Combine used digits across row, col, and box; invert (~) to get free digits;
    // Mask with 0x3FE (binary 1111111110) to keep only bits 1 through 9
    int free = ~(row[r] | col[c] | box[b]) & 0x3FE;
    if (!free) return false; // Dead end: no valid digits available for this cell

    // Extract all set bits from `free` into a stack array of valid candidates
    int cand[9], cnt = 0;
    while (free) {
        int bit = free & -free;          // Isolate the lowest set bit
        cand[cnt] = __builtin_ctz(bit);  // Convert bit position to digit (1..9)
        cnt++;
        free ^= bit;                     // Clear the extracted bit
    }
    
    // Randomize valid candidates so every run generates a unique board
    shuffle(cand, cand + cnt, rng);

    // Try each valid candidate recursively
    for (int i = 0; i < cnt; i++) {
        grid[r][c] = cand[i];
        int bit = 1 << cand[i];

        // Place digit: turn ON its bit in row, col, and box masks
        row[r] |= bit;
        col[c] |= bit;
        box[b] |= bit;

        if (fillRemainingCells(idx + 1)) return true;

        // Backtrack: reset cell and turn OFF its bit using XOR (^=)
        grid[r][c] = 0;
        row[r] ^= bit;
        col[c] ^= bit;
        box[b] ^= bit;
    }

    return false; // Trigger backtracking to previous cell
}

// Orchestrates Stage 1 to produce a complete, valid 9x9 Sudoku solution
void generateFullBoard() {
    resetBoard();
    seedDiagonalBoxes();
    fillRemainingCells();
}

int main() {
    generateFullBoard();

    // Print the generated 9x9 Sudoku grid
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cout << grid[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;

    // Verification: print binary bitmasks for each row (should all be 111111111)
    for (int i = 0; i < 9; i++) {
        cout << "Row " << i + 1 << ": ";
        for (int j = 9; j >= 1; j--) {
            bool num = (row[i] & (1 << j));
            cout << num;
        }
        cout << endl;
    }
    cout << endl;

    // Verification: print decimal masks for cols and boxes (should all equal 1022 / 0x3FE)
    for (int i = 0; i < 9; i++) {
        cout << col[i] << " ";
    }
    cout << endl;

    for (int i = 0; i < 9; i++) {
        cout << box[i] << " ";
    }
    cout << endl;

    return 0;
}