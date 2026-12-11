/*
Stage 1: Full Grid Generation — Seed the 3 diagonal 3x3 boxes randomly, then fill the remaining 54 cells using bitmask randomized backtracking.

Stage 2: Iterative Digging — Remove cells in random order, running an MRV bitmask solver after each removal to ensure only 1 unique solution exists.

Stage 3: Difficulty Grading — Run a human-logic solver (Singles --> Pairs/Locked Candidates --> X-Wing) to verify the puzzle stays within your target difficulty tier.
*/

#include <iostream>
#include <algorithm>
#include <random>
#include <vector>
using namespace std;

const int SIZE = 9;
const int BOX[][2] = {
    {0, 0}, {0, 3}, {0, 6}, // 0, 1, 2
    {3, 0}, {3, 3}, {3, 6}, // 3, 4, 5
    {6, 0}, {6, 3}, {6, 6}  // 6, 7, 8 
};
static random_device rd;
static mt19937 rng(rd());
int grid[SIZE][SIZE];
int row[SIZE], col[SIZE], box[SIZE];

void diagonalSeeding() {
    int nums[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    
    for (int b = 0; b <= 8; b += 4) {
        int rw = BOX[b][0];
        int cl = BOX[b][1];
        int i = 0;
        shuffle(nums, nums+SIZE, rng);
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

bool backtracking(int r = 0, int c = 3) {
    if (r == 9 || c == 9) return true;
    int b = (r / 3) * 3 + (c / 3);
    int num = row[r] | col[c] | box[b];
    vector<int> cand;
    for (int i = 1; i <= SIZE; i++) {
        if (!((1 << i) & num)) {
            cand.push_back(i);
        }
    }
    if (cand.size() == 0) return false;
    shuffle(cand.begin(), cand.end(), rng);
    int nextR = 9, nextC = 9;

    for (int i = r; i < SIZE; i++) {
        bool f = false;
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0 && !(r == i && c == j)) {
                nextR = i;
                nextC = j;
                f = true;
                break;
            }
        }
        if (f) break;
    }

    for (int i = 0; i < cand.size(); i++) {
        grid[r][c] = cand[i];
        int bit = (1 << cand[i]);
        row[r] |= bit;
        col[c] |= bit;
        box[b] |= bit;

        if (backtracking(nextR, nextC)) return true;

        grid[r][c] = 0;
        row[r] ^= bit;
        col[c] ^= bit;
        box[b] ^= bit;
    }

    return false;
}

int main() {
    diagonalSeeding();
    backtracking();
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cout << grid[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
    for (int i = 0; i < 9; i++) {
        cout << "Row " << i+1 << ": ";
        for (int j = 9; j >= 1; j--) {
            bool num = (row[i] & (1 << j));
            cout << num;
        }
        cout << endl;
    }
    cout << endl;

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