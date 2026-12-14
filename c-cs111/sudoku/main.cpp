#include <iostream>
#include "generator.h"
using namespace std;


int main() {
    generateFullBoard();
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            cout << grid[r][c] << " ";
        } 
        cout << endl;
    }
    return 0;
}