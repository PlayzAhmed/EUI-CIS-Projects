#ifndef LOGICAL_STEPS_H
#define LOGICAL_STEPS_H

#include "generator.h"
using namespace std;

extern int cand[SIZE][SIZE];

bool checkHumanLogic(int board[SIZE][SIZE], int row[SIZE], int col[SIZE], int box[SIZE], int dif, int emptyCells);

#endif