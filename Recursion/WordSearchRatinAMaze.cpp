// Given an R x C grid of characters and a target word, check if the word can be formed by moving horizontally or vertically (Up, Down, Left, Right) without reusing the same cell twice.
// How it works: Scan the grid for the first letter of the word. Whenever found, launch a recursive DFS in 4 directions, 
// temporarily marking visited cells with '#' so you don't loop back, and restoring the original letter when backtracking.
