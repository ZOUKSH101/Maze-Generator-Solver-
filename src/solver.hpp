#pragma once

#include "maze.hpp"

#include <cstddef>
#include <vector>


/*
    result of a maze solve. path is empty if the goal was unreachable.
*/
struct SolveResult
{
    std::vector<int> path;
    std::size_t visited;
    long long timeMicros;
};

/*
    shortest-path solve using bfs over the custom queue.
    args:
        grid: a generated maze.
    returns:
        solveresult with path from (0, 0) to (width - 1, height - 1).
*/
SolveResult solveBfs(const Grid& grid);

/*
    shortest-path solve using a* with manhattan heuristic over the custom min-heap.
    args:
        grid: a generated maze.
    returns:
        solveresult with the same path length as bfs but typically fewer visited cells.
*/
SolveResult solveAstar(const Grid& grid);
