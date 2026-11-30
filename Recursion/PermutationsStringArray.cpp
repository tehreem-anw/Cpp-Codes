// Given a string (or list of $N$ student IDs), print every possible ordering (permutation) of its characters.
// How it works: Fix one character at position l by swapping it with every character from l to r, recurse for l + 1, 
// and swap back (backtrack) to restore the original order before trying the next swap.
