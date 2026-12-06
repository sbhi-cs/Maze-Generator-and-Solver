# Maze Generator and Solver!!!

## What is this program about?
* This program generates a maze, then solves it
* Two things are defined by user input:
    * Maze size (number of rows and columns)
    * Which searching algorithm is used (DFS/BFS)

### What is DFS and BFS?
* DFS and BFS are both acronyms for searching algorithms
    * DFS stands for: Depth First Search
    * This algorithm works by:
        * Consistently going forward in one direction
        * If it reaches a fork, it will randomly choose which direction to go
        * If it reaches a dead end, it will backtrack until it reaches another unsearched tile
        * It will keep doing this until it reaches the end
        * It works sort of how a human like you or me would traverse through a maze
    * I implemented DFS through a stack
        * Going to a new tile pushes to the stack, while backtracking pops the top value of the stack
        * DFS can also be implemented using recursion (the call stack)
    * DFS is sorta luck based, so it can sometimes produce better results than BFS, though not very consistently

    * BFS stands for: Breadth First Search
    * This algorithm works by:
        * Going forward in multiple directions (sort of like rippling outwards)
        * If it reaches a fork, it will create a new strand that will start searching in that direction
            * This tends to slow down the searching of every other strand, since now it needs to loop through one more
        * If it reaches a dead end, that strand gets dequeued forever, letting the other strands traverse faster (no backtracking)
        * It will keep rippling outwards until one strand reaches the end
    * I implemented BFS through a queue, which is the standard way of implementing it
        * Going to a new tile dequeues the old tile and enqueues the new tile
    * BFS is waaay more consisent than DFS, and usually outperforms DFS
* In the program, you can decide whether to solve the maze using DFS or BFS

## Why did I make this?
* I wanted to learn and get more comfortable with graph/2D array searching algorithms like BFS and DFS
* There isn't really another reason, mainly this

## How to run/use this program?
* This program runs in the terminal window
* You can download the zipped executable file for this program here: **INSERT LINK**
* It runs on Linux, Windows, and Mac
* After downloading, unzip the program, and run it!

## Images
INSERT ON GITHUB

# Hope you like it :D