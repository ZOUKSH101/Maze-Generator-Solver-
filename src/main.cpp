#include "generator.hpp"
#include "maze.hpp"
#include "solver.hpp"

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>


namespace
{
    void printUsage()
    {
        std::cout << "Usage:\n"
                  << "maze generate    <width> <height> [seed]\n"
                  << "maze solve bfs   <width> <height> [seed]\n"
                  << "maze solve astar <width> <height> [seed]\n";
    }

    int parseInt(const char* text)
    {
        return std::atoi(text);
    }

    // optional seed argument; defaults to 0 when absent.
    std::uint64_t parseSeed(int argc, char** argv, int index)
    {
        if (argc > index)
        {
            return static_cast<std::uint64_t>(std::strtoull(argv[index], nullptr, 10));
        }
        return 0;
    }
}

int main(int argc, char** argv)
{
    if (argc < 2)//u have to give me a height and width i aint gunna guess em
    {
        printUsage();
        return 1;
    }

    std::string command = argv[1];

    if (command == "generate")
    {
        if (argc < 4)//cool numbers idk what those are 
        {
            printUsage();
            return 1;
        }
        int width = parseInt(argv[2]);//get the width from the command input
        int height = parseInt(argv[3]);//get the height from the command input
        if (width <= 0 || height <= 0)//seriously 
        {
            std::cerr << "width and height must be positive\n";
            return 1;
        }
        std::uint64_t seed = parseSeed(argc, argv, 4);//checks the full list and gets the seed value if inputted if not u get a 0 seed 
        Grid grid = generateDfs(width, height, seed);//make me theee grid
        render(grid, {});//show me da grid
        return 0;
    }

    if (command == "solve")
    {
        if (argc < 5)//not enough my friend just not enough 
        {
            printUsage();
            return 1;
        }
        std::string algorithm = argv[2];//get the string for algo name
        int width = parseInt(argv[3]);//the width and height again
        int height = parseInt(argv[4]);
        if (width <= 0 || height <= 0)//u really wanna test us huh
        {
            std::cerr << "width and height must be positive\n";
            return 1;
        }
        std::uint64_t seed = parseSeed(argc, argv, 5);//get the seed
        Grid grid = generateDfs(width, height, seed);//make the grid  

        SolveResult result;//woow thats where the result goes 
        if (algorithm == "bfs")//choose your method 
        {
            result = solveBfs(grid);
        }
        else if (algorithm == "astar")
        {
            result = solveAstar(grid);
        }
        else//ok 
        {
            printUsage();
            return 1;
        }

        render(grid, result.path);//show me the solution 
        std::cout << "visited=" << result.visited//how many nodes did we visit to find the way
                  << "path_len=" << result.path.size()//how long is the way 
                  << "time_us=" << result.timeMicros << "\n";//how fast where weeee
        return 0;
    }

    printUsage();
    return 1;
}//GG
