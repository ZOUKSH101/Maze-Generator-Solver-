# maze

A small C++17 maze generator and solver. Builds random perfect mazes with
iterative DFS, then solves them with BFS or A*. Two data structures are
hand-rolled in `src/`: a circular-array `Queue<T>` and an array-backed
`MinHeap<T>`. The BFS solver uses the queue, A* uses the heap.

## build

In WSL (or anywhere with a recent g++):

```
g++ -std=c++17 -Wall -Wextra -O2 -static -static-libgcc -static-libstdc++ src/*.cpp -o maze.exe
```

The `-static*` flags fold the libstdc++/libgcc/winpthread runtimes into the
binary so `maze.exe` runs from a plain PowerShell without MinGW on `PATH`.
Drop them if you'd rather link dynamically.


## run

```
.\maze.exe generate 20 10 42
.\maze.exe solve bfs   30 15 7
.\maze.exe solve astar 30 15 7
```

Seed is optional. Same seed = same maze. ASCII output: `S` is the start
(top-left), `G` the goal (bottom-right), `*` traces the path the solver
took. The solver also dumps a one-line summary at the end:
`visited=...path_len=...time_us=...`.

## tests

```
g++ -std=c++17 -Wall -Wextra -O2 -static -static-libgcc -static-libstdc++ tests/tests.cpp src/maze.cpp src/generator.cpp src/solver.cpp -o tests.exe
.\tests.exe
```

Tiny `expect()` helper, no framework, no flags. Should print
`24 passed, 0 failed`.

## layout

```
src/
  queue.hpp        - Queue<T> (circular array)
  minHeap.hpp      - MinHeap<T> (array-backed binary heap)
  maze.hpp/.cpp    - Cell, Grid, ASCII renderer
  generator.hpp/.cpp
  solver.hpp/.cpp  - BFS and A*
  main.cpp
tests/
  tests.cpp
docs/
  report.md        - longer writeup
```

## notes

- The grid is unit-weight, so on any maze BFS and A* return paths of the
  same length. A* visits slightly fewer cells but is usually a touch slower
  in wall time at the sizes I tested — the heap's log-n factor eats the
  savings on a small grid. Interesting trade-off; left it in instead of
  smoothing it over.
