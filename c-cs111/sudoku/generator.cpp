#include "generator.h"
#include <cstring>
#include <algorithm>
#include <random>

const int BOX[SIZE][2] = {
    {0, 0}, {0, 3}, {0, 6}, // Boxes 0, 1, 2 (Top band)
    {3, 0}, {3, 3}, {3, 6}, // Boxes 3, 4, 5 (Middle band)
    {6, 0}, {6, 3}, {6, 6}  // Boxes 6, 7, 8 (Bottom band)
};

int grid[SIZE][SIZE];
int row[SIZE], col[SIZE], box[SIZE];

void resetBoard() {
    memset(grid, 0, sizeof(grid));
    memset(row, 0, sizeof(row));
    memset(col, 0, sizeof(col));
    memset(box, 0, sizeof(box));
}

void seedDiagonalBoxes(mt19937& rng) {
    int nums[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};

    for (int b = 0; b <= 8; b += 4) {
        int rw = BOX[b][0];
        int cl = BOX[b][1];
        int i = 0;

        shuffle(nums, nums + SIZE, rng);

        for (int r = rw; r < rw + 3; r++) {
            for (int c = cl; c < cl + 3; c++) {
                grid[r][c] = nums[i];
                int bit = (1 << nums[i]);

                row[r] |= bit;
                col[c] |= bit;
                box[b] |= bit;
                i++;
            }
        }
    }
}

bool fillRemainingCells(mt19937& rng, int idx=3) {
    if (idx == 81) return true;

    int r = idx / 9;
    int c = idx % 9;
    int b = (r / 3) * 3 + (c / 3);

    if (grid[r][c] != 0) return fillRemainingCells(rng, idx + 1);

    int free = ~(row[r] | col[c] | box[b]) & 0x3FE;
    if (!free) return false;

    int cand[9], cnt = 0;
    while (free) {
        int bit = free & -free;
        cand[cnt] = __builtin_ctz(bit);
        cnt++;
        free ^= bit;
    }

    shuffle(cand, cand + cnt, rng);

    for (int i = 0; i < cnt; i++) {
        grid[r][c] = cand[i];
        int bit = 1 << cand[i];

        row[r] |= bit;
        col[c] |= bit;
        box[b] |= bit;

        if (fillRemainingCells(rng, idx + 1)) return true;

        grid[r][c] = 0;
        row[r] ^= bit;
        col[c] ^= bit;
        box[b] ^= bit;
    }

    return false;
}

void generateFullBoard() {
    random_device rd;
    mt19937 rng(rd());

    resetBoard();
    seedDiagonalBoxes(rng);
    fillRemainingCells(rng);
}