// Given an R x C grid of characters and a target word, check if the word can be formed by moving horizontally or vertically (Up, Down, Left, Right) without reusing the same cell twice.
// How it works: Scan the grid for the first letter of the word. Whenever found, launch a recursive DFS in 4 directions, 
// temporarily marking visited cells with '#' so you don't loop back, and restoring the original letter when backtracking.
#include <iostream>
using namespace std;

const int R = 3, C = 4;
char board[R][C] = {
    {'F', 'A', 'S', 'T'},
    {'K', 'H', 'I', 'X'},
    {'D', 'S', 'A', 'Z'}
};

bool searchWord(int r, int c, char word[], int idx) {
    // Base Case 1: Matched every character in the word
    if (word[idx] == '\0') return true;

    // Base Case 2: Out of bounds or character mismatch
    if (r < 0 || r >= R || c < 0 || c >= C || board[r][c] != word[idx]) {
        return false;
    }

    char temp = board[r][c];
    board[r][c] = '#'; // Mark cell as visited in current path

    // Explore all 4 directions (Down, Up, Right, Left)
    bool found = searchWord(r + 1, c, word, idx + 1) ||
                 searchWord(r - 1, c, word, idx + 1) ||
                 searchWord(r, c + 1, word, idx + 1) ||
                 searchWord(r, c - 1, word, idx + 1);

    board[r][c] = temp; // Backtrack: restore original character
    return found;
}

int main() {
    char word[] = "FAST";
    bool exists = false;

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (searchWord(i, j, word, 0)) {
                exists = true;
                break;
            }
        }
    }

    if (exists) cout << "Word found!" << endl;
    else cout << "Word NOT found." << endl;
    return 0;
}
