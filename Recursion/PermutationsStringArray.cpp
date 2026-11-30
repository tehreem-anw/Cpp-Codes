// Given a string (or list of $N$ student IDs), print every possible ordering (permutation) of its characters.
// How it works: Fix one character at position l by swapping it with every character from l to r, recurse for l + 1, 
// and swap back (backtrack) to restore the original order before trying the next swap.
#include <iostream>
using namespace std;

void swapChar(char &a, char &b) {
    char temp = a;
    a = b;
    b = temp;
}

void permute(char str[], int l, int r) {
    // Base Case: All positions fixed, print the arrangement
    if (l == r) {
        cout << str << endl;
        return;
    }

    for (int i = l; i <= r; i++) {
        swapChar(str[l], str[i]);      // 1. Make choice: put str[i] at index l
        permute(str, l + 1, r);        // 2. Recurse for the remaining positions
        swapChar(str[l], str[i]);      // 3. Backtrack: undo swap to restore state
    }
}

int main() {
    char str[] = "ABC";
    int n = 3;
    cout << "All permutations:" << endl;
    permute(str, 0, n - 1);
    return 0;
}
