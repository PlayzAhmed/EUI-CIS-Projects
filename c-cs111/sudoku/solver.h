#ifndef SOLVER_H
#define SOLVER_H

#include "generator.h"
using namespace std;

extern int board[SIZE][SIZE];
extern int Brow[SIZE], Bcol[SIZE], Bbox[SIZE];

bool MRVSolver(int dif);

#endif