#pragma once

#include "maze.hpp"

#include <cstdint>


/*
    generate a perfect maze with iterative randomized dfs (recursive backtracker).
    args:
        width: positive grid width.
        height: positive grid height.
        seed: rng seed for reproducibility.
    returns:
        a fully-carved grid where exactly one path exists between any two cells.
*/
Grid generateDfs(int width, int height, std::uint64_t seed);
