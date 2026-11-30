#include <iostream>
using namespace std;

const int N = 9;

// Check if placing 'num' at grid[row][col] is valid
bool isSafe(int grid[N][N], int row, int col, int num) {
    // 1. Check the entire row and column
    for (int i = 0; i < N; i++) {
        if (grid[row][i] == num || grid[i][col] == num) {
            return false;
        }
    }

    // 2. Find the top-left corner of the 3x3 sub-box
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    // 3. Check all 9 cells inside that 3x3 sub-box
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[startRow + i][startCol + j] == num) {
                return false;
            }
        }
    }

    return true; // Safe to place!
}

bool solveSudoku(int grid[N][N]) {
    int row = -1, col = -1;
    bool isEmpty = false;

    // Step 1: Find the first empty cell (marked as 0)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 0) {
                row = i;
                col = j;
                isEmpty = true;
                break;
            }
        }
        if (isEmpty) break;
    }

    // Base Case: No empty cells left -> Sudoku is completely solved!
    if (!isEmpty) {
        return true;
    }

    // Step 2: Try placing digits 1 through 9 in the empty cell
    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;           // 1. Make choice

            if (solveSudoku(grid)) {        // 2. Recurse to solve the rest
                return true;
            }

            grid[row][col] = 0;             // 3. Backtrack: undo choice if it led to a dead end
        }
    }

    return false; // Trigger backtracking to the previous cell
}

void printGrid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << grid[i][j] << " ";
        }
        cout << endl;
    }
}

int main() {
    int grid[N][N] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    if (solveSudoku(grid)) {
        cout << "Solved Grid:" << endl;
        printGrid(grid);
    } else {
        cout << "No solution exists!" << endl;
    }

    return 0;
}
