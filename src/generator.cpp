#include "generator.hpp"

#include <array>
#include <random>
#include <utility>
#include <vector>



/*
Abstract description 

the function takes in some width and some height to the maze i.e. the dimensions of a square/rectangle per se

each one of these nodes has 4 walls i.e. it's impenetrable of sorts 

then the algorithm proceeds to carve and break these walls down into a maze using DFS (Depth First Search)

the algorithm has a few steps it keeps repeating at each node 

first checking if this cell has been previously visited

if not 
it pushes the cell's coordinates onto the stack

then
picking a random valid direction (checking if it was carved & if its in bounds) 

the first valid direction it finds it carves the corresponding wall and moves to it then repeats the steps 



if it has been visited 
the cell starts off at the top of the stack (it's the last node you were standing on)
it checks if there are any valid nodes that weren't visited
then that gets popped and you move to the previous node finding (you change the head to the previous node)

this process repeats until it moves to a visited node that has an unvisited neighbor 


this process keeps repeating until the stack is fully emptied 

*/
Grid generateDfs(int width, int height, std::uint64_t seed)
{
    Grid grid(width, height);
    std::mt19937_64 randomEngine(seed);

    const std::array<std::pair<int, int>, 4> directions =
    {{
        {0, -1}, 
        {1, 0}, 
        {0, 1}, 
        {-1, 0}
    }};//just a array of all 4 possible directions 

    std::vector<std::pair<int, int>> stack;
    stack.reserve(static_cast<std::size_t>(width) * static_cast<std::size_t>(height));
    //reserves enough space for the maze height * width 
    //casting everything into a size_t to prevent issues like overflow

    stack.push_back({0, 0});//pushing the default first cell
    grid.at(0, 0).visited = true;//uses vector std to set that cell as visited 

    while (!stack.empty())
    {
        auto [x, y] = stack.back(); //auto used instead of hardcoding the type 

        // shuffling the direction order is the maze's only source of randomness;
        // same seed therefore yields the same maze.
        std::array<int, 4> order = {0, 1, 2, 3};
        for (int swapPos = 3; swapPos > 0; --swapPos)
        {
            std::uniform_int_distribution<int> dist(0, swapPos);
            int randomIndex = dist(randomEngine);
            std::swap(order[static_cast<std::size_t>(swapPos)],
                order[static_cast<std::size_t>(randomIndex)]);
        }//a default array randomizer just keeps swapping positions at random 

        bool advanced = false;
        for (int dirIndex : order)//
        {
            int dx = directions[static_cast<std::size_t>(dirIndex)].first;//cast to silence warning about traversing using a int :D
            int dy = directions[static_cast<std::size_t>(dirIndex)].second;//first and second as in the x cord and y cord 
            int neighborX = x + dx;//cords of the neighbor 
            int neighborY = y + dy;
            if (grid.inBounds(neighborX, neighborY) && !grid.at(neighborX, neighborY).visited)
            //checks if both neighbors are in bounds
            //and if the cell at those cords was not visited
            {
                grid.carve(x, y, neighborX, neighborY);//carve function finds the corosponding wall between the 2 cords and carves it
                grid.at(neighborX, neighborY).visited = true;//sets visited to true 
                stack.push_back({neighborX, neighborY});//pushes the new node onto the stack to repeate the procedure 
                advanced = true;
                break;
            }
        }

        if (!advanced)//flag check for dead ends incase its a dead end ie no carve possible pop the node 
        {
            stack.pop_back();
        }
    }

    // reset the visited flag so solvers can reuse it cleanly.
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            grid.at(x, y).visited = false;
        }
    }

    return grid;
}
