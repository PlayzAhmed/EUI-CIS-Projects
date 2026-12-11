/*
Stage 1: Full Grid Generation — Seed the 3 diagonal 3x3 boxes randomly, then fill the remaining 54 cells using bitmask randomized backtracking.

Stage 2: Iterative Digging — Remove cells in random order, running an MRV bitmask solver after each removal to ensure only 1 unique solution exists.

Stage 3: Difficulty Grading — Run a human-logic solver (Singles --> Pairs/Locked Candidates --> X-Wing) to verify the puzzle stays within your target difficulty tier.
*/