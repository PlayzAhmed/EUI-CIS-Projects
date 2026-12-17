#include "generator.h"
#include "logical_steps.h"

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


bool nakedSingle() {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (__builtin_popcount(cand[r][c]) == 1) {
                return true;
            }
        }
    }
    return false;
}

bool hiddenSingle() {
    // Check row
    for (int r = 0; r < SIZE; r++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0 ;
            for (int c = 0; c < SIZE; c++) {
                if (bit & cand[r][c]) {
                    cnt++;
                }
                if (cnt > 1) break;
            }
            if (cnt == 1) return true;
        }
    }

    // Check col
    for (int c = 0; c < SIZE; c++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0 ;
            for (int r = 0; r < SIZE; r++) {
                if (bit & cand[r][c]) {
                    cnt++;
                }
                if (cnt > 1) break;
            }
            if (cnt == 1) return true;
        }
    }

    // check box
    for (int b = 0; b < SIZE; b++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0;
            for (int r = BOX[b][0]; r < BOX[b][0] + 3; r++) {
                for (int c = BOX[b][1]; c < BOX[b][1] + 3; c++) {
                    if (bit & cand[r][c]) {
                        cnt++;
                    }
                    if (cnt > 1) break;
                }
            }
            if (cnt == 1) return true;
        }
    }

    return false;
}

bool hasPair(int masks[SIZE], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i+1; j < n; j++) {
            if (masks[i] == masks[j]) {
                return true;
            }
        }
    }
    return false;
}

bool nakedPair() {
    int masks[SIZE], n;
    for (int r = 0; r < SIZE; r++) {
        n = 0;
        for (int c = 0; c < SIZE; c++) {
            if (__builtin_popcount(cand[r][c]) == 2) {
                masks[n] = cand[r][c];
                n++;
            }
        }
        if (hasPair(masks, n)) return true;
    }

    for (int c = 0; c < SIZE; c++) {
        n = 0;
        for (int r = 0; r < SIZE; r++) {
            if (__builtin_popcount(cand[r][c]) == 2) {
                masks[n] = cand[r][c];
                n++;
            }
        }
        if (hasPair(masks, n)) return true;
    }

    for (int b = 0; b < SIZE; b++) {
        n = 0;
        for (int r = BOX[b][0]; r < BOX[b][0]+3; r++) {
            for (int c = BOX[b][1]; c < BOX[b][1] + 3; c++) {
                if (__builtin_popcount(cand[r][c]) == 2) {
                    masks[n] = cand[r][c];
                    n++;
                }
            }
        }
        if (hasPair(masks, n)) return true;
    }
    return false;
}

bool hasParallelRow(int bit, int r, int c1, int c2) {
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
                if ((cand[tr][c1] & bit) || (cand[tr][c2] & bit)) return true;

            }
        }
    }
    return false;
}

bool hasParallelCol(int bit, int c, int r1, int r2) {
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
                if ((cand[r1][tc] & bit) || (cand[r2][tc] & bit)) return true;
            }
        }
    }
    return false;
}

bool xWing() {
    // check parallel row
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

            if (cnt == 2 && hasParallelRow(bit, r, c1, c2)) return true;
            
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

            if (cnt == 2 && hasParallelCol(bit, c, r1, r2)) return true;
            
        }
    }

    return false;
}

void checkHumanLogic(int board[SIZE][SIZE], int row[SIZE], int col[SIZE], int box[SIZE]) {
    createCandidates(board, row, col, box);
}