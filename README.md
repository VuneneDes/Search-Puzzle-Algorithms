# 15-Puzzle Search Algorithms (BFS & A*)

This C++ project implements uninformed and heuristic search strategies to solve the $4\times4$ 15-Puzzle from a 16-character board string (using # for the blank space) to the goal configuration ABCDEFGHIJKLMNO#. It also compares algorithm efficiency across solution depths using node expansion counts and a log-scale plot.   

Algorithms & Implementations: Validates the 16-character input string and runs BFS with unit move cost (1) to find the shortest path length to the goal state.   

A with Misplaced Tiles, $h_1$: Uses A* search with a min-heap priority queue, counting misplaced non-blank tiles (# excluded) relative to the goal board.   

A with Tile Distances, $h_2$: Uses A* search with Manhattan distance from each non-blank tile's current position to its target slot based on 'A'–'O'.  

Comparison & Plot: Tabulates solution depth and node counts across 42 test puzzles for BFS, A*-h1, and A*-h2 (using 100000 on depth-15 puzzles where BFS hit the cap in the results table), alongside a chart plotting average node expansions against solution depth on a logarithmic y-axis.   
