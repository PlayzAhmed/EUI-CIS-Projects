#include <iostream>
#include <chrono>
#include "generator.h"
#include "solver.h"
using namespace std;

int main() {
    auto start = chrono::steady_clock::now();
    generateFullBoard();
    int dif = 1;
    int cnt = 0;
    bool ans = MRVSolver(dif);

    while (!ans && cnt < 30) {
        generateFullBoard();
        ans = MRVSolver(dif);
        cnt++;
        cout << "Generating new board" << endl;
    }


    auto end = chrono::steady_clock::now();
    auto ms = chrono::duration_cast<chrono::duration<double, milli>>(end - start).count();
    int emptyCells = 0;
    cout << "========= GRID ========" << endl;
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            cout << grid[r][c] << " ";
        }
        cout << endl;
    }
    cout << "========== BOARD =========" << endl;
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            cout << board[r][c] << " ";
            if (board[r][c]) continue;
            emptyCells++;
        }
        cout << endl;
    }

    cout << "Empty Cells: " << emptyCells << endl;

    cout << "Time: " << ms << " ms" << endl;
    return 0;
}