// Given an undirected graph of $V$ courses (where an edge between u and v means they have overlapping students and cannot be scheduled 
// in the same slot) and $M$ available exam slots (colors), assign a slot (1 to M) to every course so no two connected courses share the same slot.
// How it works: Try assigning slot 1 through M to vertex v. Check all neighbors of v—if safe, assign it and move to v + 1. 
// If a dead end is hit, reset color[v] = 0 (backtrack) and try the next slot.
#include <iostream>
using namespace std;

const int V = 4;
int adj[V][V] = {
    {0, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 0, 1, 0}
};
int color[V]; // Stores assigned slot (1..M) for each vertex

// Check if any neighbor of vertex v already has slot c
bool isSafe(int v, int c) {
    for (int i = 0; i < V; i++) {
        if (adj[v][i] == 1 && color[i] == c) {
            return false;
        }
    }
    return true;
}

bool solveColoring(int v, int M) {
    // Base Case: All V vertices have been assigned valid slots
    if (v == V) return true;

    // Try every slot from 1 to M
    for (int c = 1; c <= M; c++) {
        if (isSafe(v, c)) {
            color[v] = c;                        // 1. Make choice
            if (solveColoring(v + 1, M)) return true; // 2. Recurse
            color[v] = 0;                        // 3. Backtrack
        }
    }
    return false;
}

int main() {
    int M = 3; // Number of available exam slots
    if (solveColoring(0, M)) {
        cout << "Valid Schedule (Vertex -> Slot):" << endl;
        for (int i = 0; i < V; i++) {
            cout << "Course " << i << " -> Slot " << color[i] << endl;
        }
    } else {
        cout << "Cannot schedule with " << M << " slots." << endl;
    }
    return 0;
}
