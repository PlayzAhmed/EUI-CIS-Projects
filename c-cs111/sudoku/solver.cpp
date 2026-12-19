#include "generator.h"
#include "solver.h"
#include "logical_steps.h"
#include <cstring>
#include <algorithm>
#include <random>
#include <iostream>

int board[SIZE][SIZE];
int Brow[SIZE], Bcol[SIZE], Bbox[SIZE];

static random_device digRd;
static mt19937 digRng(digRd());

void setBoard() {
    memcpy(board, grid, sizeof(grid));
    memcpy(Brow, row, sizeof(row));
    memcpy(Bcol, col, sizeof(col));
    memcpy(Bbox, box, sizeof(box));
}

void countSolutions(int& solutions) {
    int minIdx = -1, minMask = 0, minCnt = 10;
    for (int idx = 0; idx < SIZE*SIZE; idx++) {
        int r = idx / 9;
        int c = idx % 9;
        if (board[r][c]) continue;
        int b = (r / 3) * 3 + (c / 3);
        int free = ~(Brow[r] | Bcol[c] | Bbox[b]) & 0x3FE;
        int cnt = __builtin_popcount(free);
        if (cnt == 0) return;
        if (cnt < minCnt) {
            minCnt = cnt;
            minIdx = idx;
            minMask = free;
            if (cnt == 1) break;
        }
    }

    if (minIdx == -1) {
        solutions++;
        return;
    }

    while (minMask && solutions < 2)
    {
        int bit =  minMask & -minMask;
        int num = __builtin_ctz(bit);
        int r = minIdx / 9, c = minIdx % 9, b = (r / 3) * 3 + (c / 3);

        board[r][c] = num;
        Brow[r] |= bit;
        Bcol[c] |= bit;
        Bbox[b] |= bit;
        countSolutions(solutions);
        board[r][c] = 0;
        Brow[r] ^= bit;
        Bcol[c] ^= bit;
        Bbox[b] ^= bit;
        
        minMask ^= bit;
    }
    return;
}

bool randomCellRemoval(int dif) {
    int cells[81];
    for (int i = 0; i < 81; i++) cells[i] = i;
    shuffle(cells, cells+81, digRng);
    int i = 0, cnt = 0;
    int x = (dif == 0? 48 : dif == 1? 56 : 64);
    cout << "Random Cell" << endl;
    while (i < 81 && cnt < x)
    {
        int r = cells[i] / 9;
        int c = cells[i] % 9;
        int b = (r / 3) * 3 + (c / 3);

        int num = board[r][c];
        int bit = 1 << num;
        if (num == 0) {
            i++;
            continue;
        }
        board[r][c] = 0;
        Brow[r] ^= bit;
        Bcol[c] ^= bit;
        Bbox[b] ^= bit;

        int solutions = 0;
        countSolutions(solutions);
        if (solutions != 1 || !checkHumanLogic(board, Brow, Bcol, Bbox, dif, cnt+1)) {
            board[r][c] = num;
            Brow[r] |= bit;
            Bcol[c] |= bit;
            Bbox[b] |= bit;
        } else {
            cnt++;
        } 

        i++;
    }

    

    return checkHumanLogic(board, Brow, Bcol, Bbox, dif, cnt);
    
}


bool MRVSolver(int dif) {
    setBoard();
    bool ans = randomCellRemoval(dif);
    int cnt = 0;
    while (!ans && cnt < 10) {
        ans = randomCellRemoval(dif);
        cnt++;
    }
    return ans;
}