// You are given an array of $N$ item prices (or weights) and a target budget $T$. Find and print all combinations (subsets) of items 
// whose sum equals $T$.How it works: At every index i, you have two choices: include arr[i] in your current selection, 
// or exclude it and move to i + 1.
#include <iostream>
using namespace std;

int arr[] = {10, 20, 30, 40, 50};
int n = 5;
int target = 50;
int chosen[10]; // Stores the current subset being tested

void findSubsets(int idx, int currentSum, int count) {
    // Base Case 1: Found a valid combination that hits the target
    if (currentSum == target) {
        cout << "{ ";
        for (int i = 0; i < count; i++) cout << chosen[i] << " ";
        cout << "}" << endl;
        return;
    }

    // Base Case 2: Reached end of array or exceeded the budget
    if (idx == n || currentSum > target) {
        return;
    }

    // CHOICE 1: Include arr[idx]
    chosen[count] = arr[idx];
    findSubsets(idx + 1, currentSum + arr[idx], count + 1);

    // CHOICE 2: Exclude arr[idx] (Backtrack by simply overwriting chosen[count] next time)
    findSubsets(idx + 1, currentSum, count);
}

int main() {
    cout << "Subsets summing to " << target << ":" << endl;
    findSubsets(0, 0, 0);
    return 0;
}
