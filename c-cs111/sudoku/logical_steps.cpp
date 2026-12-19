#include "generator.h"
#include "logical_steps.h"
#include <iostream>

int cand[SIZE][SIZE];

void createCandidates(int board[SIZE][SIZE], int row[SIZE], int col[SIZE], int box[SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] == 0) {
                int b = (r / 3) * 3 + (c / 3);
                int free = ~(row[r] | col[c] | box[b]) & 0x3FE;
                cand[r][c] = free;
            } else {
                cand[r][c] = 0;
            }
        }
    }
}


bool updateCandRow(int invBit, int row1, int row2 = -1) {
    bool changes = false;
    for (int c = 0; c < SIZE; c++) {
        int before = cand[row1][c];
        cand[row1][c] &= invBit;
        if (cand[row1][c] != before) changes = true;

        if (row2 != -1) {
            before = cand[row2][c];
            cand[row2][c] &= invBit;
            if (cand[row2][c] != before) changes = true;
        }
    }
    return changes;
}

bool updateCandCol(int invBit, int col1, int col2 = -1) {
    bool changes = false;
    for (int r = 0; r < SIZE; r++) {
        int before = cand[r][col1];
        cand[r][col1] &= invBit;
        if (cand[r][col1] != before) changes = true;
        if (col2 != -1) {
            before = cand[r][col2];
            cand[r][col2] &= invBit; 
            if (cand[r][col2] != before) changes = true;
        }
    }
    return changes;
}

bool updateCandBox(int invBit, int box) {
    bool changes = false;
    for (int r = BOX[box][0]; r < BOX[box][0]+3; r++) {
        for (int c = BOX[box][1]; c < BOX[box][1]+3; c++) {
            int before = cand[r][c];
            cand[r][c] &= invBit;
            if (cand[r][c] != before) changes = true;
        }
    }
    return changes;
}

bool nakedSingle(int& emptyCells) {
    bool changes = false;
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (__builtin_popcount(cand[r][c]) == 1) {
                int bit = cand[r][c];
                int b = (r / 3) * 3 + (c / 3);
                bit = ~bit;
                updateCandRow(bit, r);
                updateCandCol(bit, c);
                updateCandBox(bit, b);
                emptyCells--;
                changes = true;
            }
        }
    }
    return changes;
}

bool hiddenSingle(int& emptyCells) {
    bool changes = false;
    // Check row
    for (int r = 0; r < SIZE; r++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0;
            int lastC = -1;
            for (int c = 0; c < SIZE; c++) {
                if (bit & cand[r][c]) {
                    cnt++;
                    lastC = c;
                }
                if (cnt > 1) break;
            }
            if (cnt == 1) {
                bit = ~bit;
                int b = (r / 3) * 3 + (lastC / 3);
                updateCandRow(bit, r);
                updateCandCol(bit, lastC);
                updateCandBox(bit, b);
                cand[r][lastC] = 0;
                emptyCells--;
                changes = true;
            }
        }
    }

    // Check col
    for (int c = 0; c < SIZE; c++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0 ;
            int lastR = -1;
            for (int r = 0; r < SIZE; r++) {
                if (bit & cand[r][c]) {
                    cnt++;
                    lastR = r;
                }
                if (cnt > 1) break;
            }
            if (cnt == 1) {
                bit = ~bit;
                int b = (lastR / 3) * 3 + (c / 3);
                updateCandRow(bit, lastR);
                updateCandCol(bit, c);
                updateCandBox(bit, b);
                cand[lastR][c] = 0;
                emptyCells--;
                changes = true;
            }
        }
    }

    // check box
    for (int b = 0; b < SIZE; b++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0;
            int lastR = -1, lastC = -1;
            for (int r = BOX[b][0]; r < BOX[b][0] + 3; r++) {
                for (int c = BOX[b][1]; c < BOX[b][1] + 3; c++) {
                    if (bit & cand[r][c]) {
                        cnt++;
                        lastR = r;
                        lastC = c;
                    }
                    if (cnt > 1) break;
                }
                if (cnt > 1) break;
            }
            if (cnt == 1) {
                bit = ~bit;
                updateCandRow(bit, lastR);
                updateCandCol(bit, lastC);
                updateCandBox(bit, b);
                cand[lastR][lastC] = 0;
                emptyCells--;
                changes = true;
            }
        }
    }

    return changes;
}

bool hasPair(int masks[SIZE], int n, int& idx1, int& idx2) {
    for (int i = 0; i < n; i++) {
        for (int j = i+1; j < n; j++) {
            if (masks[i] == masks[j]) {
                idx1 = i;
                idx2 = j;
                return true;
            }
        }
    }
    return false;
}

bool nakedPair() {
    int masks[SIZE], lastRows[SIZE], lastCols[SIZE], n;
    bool changes = false;
    for (int r = 0; r < SIZE; r++) {
        n = 0;
        int c1, c2;
        for (int c = 0; c < SIZE; c++) {
            if (__builtin_popcount(cand[r][c]) == 2) {
                masks[n] = cand[r][c];
                lastCols[n] = c;
                n++;
            }
        }

        if (hasPair(masks, n, c1, c2)){
            int invMask = ~masks[c1];
            for (int c = 0; c < SIZE; c++) {
                if (c == lastCols[c1] || c == lastCols[c2]) continue;
                int before = cand[r][c];
                cand[r][c] &= invMask;
                if (cand[r][c] != before) changes = true;
            }
        }
    }

    for (int c = 0; c < SIZE; c++) {
        n = 0;
        int r1, r2;
        for (int r = 0; r < SIZE; r++) {
            if (__builtin_popcount(cand[r][c]) == 2) {
                masks[n] = cand[r][c];
                lastRows[n] = r;
                n++;
            }
        }
        if (hasPair(masks, n, r1, r2)){
            int invMask = ~masks[r1];
            for (int r = 0; r < SIZE; r++) {
                if (r == lastRows[r1] || r == lastRows[r2]) continue;
                int before = cand[r][c];
                cand[r][c] &= invMask;
                if (cand[r][c] != before) changes = true;
            }
        }
    }

    for (int b = 0; b < SIZE; b++) {
        n = 0;
        int i1, i2;
        for (int r = BOX[b][0]; r < BOX[b][0]+3; r++) {
            for (int c = BOX[b][1]; c < BOX[b][1] + 3; c++) {
                if (__builtin_popcount(cand[r][c]) == 2) {
                    masks[n] = cand[r][c];
                    lastRows[n] = r;
                    lastCols[n] = c;
                    n++;
                }
            }
        }
        if (hasPair(masks, n, i1, i2)){
            int invMask = ~masks[i1];
            for (int r = BOX[b][0]; r < BOX[b][0] + 3; r++) {
                for (int c = BOX[b][1]; c < BOX[b][1] + 3; c++) {
                    if ((r == lastRows[i1] && c == lastCols[i1]) || (r == lastRows[i2] && c == lastCols[i2])) continue;
                    int before = cand[r][c];
                    cand[r][c] &= invMask;
                    if (cand[r][c] != before) changes = true;
                }
            }
        }
    }
    return changes;
}

int hasParallelRow(int bit, int r, int c1, int c2) {
    for (int i = r+1; i < SIZE; i++) {
        int cnt = 0;
        for (int c = 0; c < SIZE; c++) {
            if (cand[i][c] & bit) {
                cnt++;
            }
            if (cnt > 2) break;
        }

        if (cnt == 2 && (cand[i][c1] & bit) && (cand[i][c2] & bit)) {
            for (int tr = 0; tr < SIZE; tr++) {
                if (tr == r || tr == i) continue;
                if ((cand[tr][c1] & bit) || (cand[tr][c2] & bit)) return i;

            }
        }
    }
    return -1;
}

int hasParallelCol(int bit, int c, int r1, int r2) {
    for (int i = c+1; i < SIZE; i++) {
        int cnt = 0;
        for (int r = 0; r < SIZE; r++) {
            if (cand[r][i] & bit) {
                cnt++;
            }
            if (cnt > 2) break;
        }

        if (cnt == 2 && (cand[r1][i] & bit) && (cand[r2][i] & bit)) {
            for (int tc = 0; tc < SIZE; tc++) {
                if (tc == c || tc == i) continue;
                if ((cand[r1][tc] & bit) || (cand[r2][tc] & bit)) return i;
            }
        }
    }
    return -1;
}

bool xWing() {
    // check parallel row
    bool changes = false;
    for (int r = 0; r < SIZE; r++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0;
            int c1 = -1, c2 = -1;

            for (int c = 0; c < SIZE; c++) {
                if (cand[r][c] & bit) {
                    cnt++;
                    if (cnt == 1) {
                        c1 = c;
                    } else {
                        c2 = c;
                    }
                }
                if (cnt > 2) break;
            }
            
            if (cnt == 2) {
                int r2 = hasParallelRow(bit, r, c1, c2);
                if (r2 == -1) continue;
                int invBit = ~bit;
                changes |= updateCandCol(invBit, c1, c2);
                cand[r][c1] |= bit;
                cand[r2][c1] |= bit;
                cand[r][c2] |= bit;
                cand[r2][c2] |= bit;
            }
            
        }
    }
    
    // check parallel column
    for (int c = 0; c < SIZE; c++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0;
            int r1 = -1, r2 = -1;

            for (int r = 0; r < SIZE; r++) {
                if (cand[r][c] & bit) {
                    cnt++;
                    if (cnt == 1) {
                        r1 = r;
                    } else {
                        r2 = r;
                    }
                }
                if (cnt > 2) break;
            }

            
            if (cnt == 2) {
                int c2 = hasParallelCol(bit, c, r1, r2);
                if (c2 == -1) continue;
                int invBit = ~bit;
                changes |= updateCandRow(invBit, r1, r2);
                cand[r1][c] |= bit;
                cand[r2][c] |= bit;
                cand[r1][c2] |= bit;
                cand[r2][c2] |= bit;
            }
            
        }
    }

    return changes;
}

bool checkHumanLogic(int board[SIZE][SIZE], int row[SIZE], int col[SIZE], int box[SIZE], int dif, int emptyCells) {
    createCandidates(board, row, col, box);
    bool changes = true;
    while (emptyCells && changes) {
        changes = false;
        if (dif >= 0) {
            if (nakedSingle(emptyCells)) {
                changes = true;
                // cout << "Naked Single" << endl;
            }
            if (hiddenSingle(emptyCells)) {
                changes = true;
                // cout << "Hidden Single" << endl;
            }
        }

        if (dif >= 1) {
            if (nakedPair()) {
                changes = true;
                // cout << "Naked Pair" << endl;
            }
        }

        if (dif >= 2) {
            if (xWing()) {
                changes = true;
                // cout << "X-Wing" << endl;
            }
        }
 
    }

    if (emptyCells != 0) {
        cout << "Human logic couldn't solve it" << endl;
    }

    return (emptyCells == 0);
}