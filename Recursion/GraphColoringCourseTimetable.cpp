// Given an undirected graph of $V$ courses (where an edge between u and v means they have overlapping students and cannot be scheduled 
// in the same slot) and $M$ available exam slots (colors), assign a slot (1 to M) to every course so no two connected courses share the same slot.
// How it works: Try assigning slot 1 through M to vertex v. Check all neighbors of v—if safe, assign it and move to v + 1. 
// If a dead end is hit, reset color[v] = 0 (backtrack) and try the next slot.
