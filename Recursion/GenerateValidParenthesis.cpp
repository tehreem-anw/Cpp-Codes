// Given $N$ pairs of brackets, print all combinations of well-formed (balanced) parentheses (e.g., for $N = 2$: (()) and ()()).
// How it works: Keep track of how many ( (open) and ) (close) brackets you have placed so far. You can add ( as long as open < N, 
// and you can add ) only when close < open.
#include <iostream>
using namespace std;

int N = 3;
char str[20]; // Holds current bracket string

void generateBrackets(int idx, int open, int close) {
    // Base Case: Placed N opening and N closing brackets
    if (open == N && close == N) {
        str[idx] = '\0'; // Null-terminate C-string
        cout << str << endl;
        return;
    }

    // Choice 1: Add '(' if we haven't used all N opening brackets
    if (open < N) {
        str[idx] = '(';
        generateBrackets(idx + 1, open + 1, close);
    }

    // Choice 2: Add ')' only if there is an unmatched '(' waiting
    if (close < open) {
        str[idx] = ')';
        generateBrackets(idx + 1, open, close + 1);
    }
}

int main() {
    cout << "Valid combinations for N = " << N << ":" << endl;
    generateBrackets(0, 0, 0);
    return 0;
}
