#include "solver.hpp"

#include "minHeap.hpp"
#include "queue.hpp"

#include <array>
#include <chrono>
#include <climits>
#include <utility>
#include <vector>

/*
Abstract description


there are two algos at play in the solver 

First BFS (Breadth First Search)
Second A* 

both find the exact same route (shortest) with the exception of how they find it 

BFS is unguided and is pretty much brute forcing the maze, it explores all directions equally even if that means heading in the opposite direction 
A* is guided so it doesn't explore unnecessary nodes (unless its guiding system indicates it may be going in a longer route)

the process is as follows 

first BFS

simply it uses a queue to manage how many nodes are available to be searched 

it first checks if there is a valid node to go to (within bounds and has a carved wall)

if there is only one, that node it enqueues the new node while dequeuing the old one 

if there are multiple possible nodes it enqueues all of them 

then it moves to the next node repeating the same steps 

until it reaches the target node (escapes the maze)

once it arrives at the target node it retraces its steps back to the start node 

in case where there is no valid unvisited path the node is just dequeued and it continues with the other option 

secondly A*

A* is far more efficient needing to search through way less nodes to find its solution, it goes like this

firstly all movements of A* strictly adhere to what's more mathematically efficient to get to goal (lowest cost)

the equation goes as follows F(n) = G(n) + h(n)

G(n) is merely the movement cost of the distance between the node you are considering and the start 
this is known and doesn't need any estimate
(this basically generates an incrementation pattern with each step)

but the h(n) also known as the heuristic function is unknown as it attempts to measure the distance between where you are standing 
and the exit or the target node 

for this we use what's called the Manhattan distance i.e. assume you are at (x1,y1) and the goal is (x2,y2)
h(n) would be |x1-x2|+|y1-y2|, the modulus is a must as it only represents the estimated distance as a magnitude 

now at any point in time where we are standing on a node 

we first mark it down as visited 

then we find all possible next moves (excluding visited nodes (prevents backtracking))

calculate their F(n) and go to the node with the lowest F(n) even if it's not a direct neighbor 


both algorithms use a parent array mechanism to keep track of their shortest paths and that's what they trace back once they reach the goal


*/




namespace
{
    const std::array<std::pair<int, int>, 4> DIRECTIONS =
    {{
        {0, -1}, {1, 0}, {0, 1}, {-1, 0}
    }};//hi again to the directions 

    // walk parent[] back from the goal and reverse to get start->goal.
    std::vector<int> reconstruct(const std::vector<int>& parent, int startIndex, int goalIndex)
    {
        std::vector<int> path;
        int current = goalIndex;//starts off at the goal
        while (current != -1)
        {
            path.push_back(current);//adds current cell onto the path 
            if (current == startIndex)//checks if path has ended 
            {
                break;
            }
            current = parent[static_cast<std::size_t>(current)];//sets the current node to the parent of it (moves backwards) 
        }
        return std::vector<int>(path.rbegin(), path.rend());//traverses the array backwards 
    }

    int absInt(int value)//gets the absolute of an integar
    {
        return value < 0 ? -value : value;
    }
}

SolveResult solveBfs(const Grid& grid)
{
    auto startTime = std::chrono::high_resolution_clock::now();//gets a reading of exactly when the solution began

    int width = grid.width();//gets the width
    int height = grid.height();//and the height
    int totalCells = width * height;//the area of a rectangle :D 
    int startIndex = grid.index(0, 0);
    int goalIndex  = grid.index(width - 1, height - 1);

    std::vector<int> parent(static_cast<std::size_t>(totalCells), -1);//makes a vector sized the same as the total cells and sets everything to-1 (parents unkown)
    std::vector<bool> seen(static_cast<std::size_t>(totalCells), false);//same but sets the bool to false 
    Queue<int> queue;//makes a queue :D

    queue.push(startIndex);//pushes the first cell into the queue
    seen[static_cast<std::size_t>(startIndex)] = true;//sets it to true (seen it before)
    std::size_t visited = 0;()//counter lets see how much better A* is
    bool reached = (startIndex == goalIndex);// incase someone tries a 1x1 bas boring tbh 

    while (!queue.empty())//keeps going until no more nodes in the queueu
    {
        int current = queue.pop();//returns the index
        ++visited;
        if (current == goalIndex)//are we there yet?
        {
            reached = true;
            break;
        }

        int x = current % width;//getting the cords form the indecies 
        int y = current / width;
        for (auto [dx, dy] : DIRECTIONS)//repeated the same procedure for all 4 possible directions 
        {
            if (!grid.canMove(x, y, dx, dy))//if u cant go there wether out of bounds or the wall isnt carved
            {
                continue;
            }
            int neighborIndex = grid.index(x + dx, y + dy);//getting the neighbors index by reversing its cords
            if (seen[static_cast<std::size_t>(neighborIndex)])//checks if u have been here before (no dejavu moments)
            {
                continue;
            }
            seen[static_cast<std::size_t>(neighborIndex)] = true;//we saw something new yaaay
            parent[static_cast<std::size_t>(neighborIndex)] = current;//sets its parent to the current node for retace 
            queue.push(neighborIndex);//pushes it into queue to repeate the process 
        }
    }//AND DONE :D

    auto endTime = std::chrono::high_resolution_clock::now();//gets the final time
    long long elapsedMicros =
        std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime).count();//calculates the diffrence

    SolveResult result;
    result.visited = visited;//show how many nodes where explored (brute force gedan)
    result.timeMicros = elapsedMicros;//sets the time taken 
    if (reached)//we never fail to reach our goals 
    {
        result.path = reconstruct(parent, startIndex, goalIndex);//fill the path in the correct order 
    }
    return result;//salute BFS
}

SolveResult solveAstar(const Grid& grid)
{
    auto startTime = std::chrono::high_resolution_clock::now();//gets a reading of exactly when the solution began

    int width = grid.width();//gets the width
    int height = grid.height();//and the height
    int totalCells = width * height;//the area of a rectangle :D
    int startIndex = grid.index(0, 0);//get the index of the first cellaya 
    int goalIndex  = grid.index(width - 1, height - 1);//calculate the index of the goal 
    int goalX = width - 1;//the cords
    int goalY = height - 1;

    std::vector<int> parent(static_cast<std::size_t>(totalCells), -1);//makes the vector parent we sets it to -1
    std::vector<int> gScore(static_cast<std::size_t>(totalCells), INT_MAX);//g(n)
    std::vector<bool> closed(static_cast<std::size_t>(totalCells), false);////tracker for processed node (incase a new path needs exploring)

    using Entry = std::pair<int, int>;//shorthand (kefaya ketaba)
    MinHeap<Entry> heap;//a good nice min heap

    gScore[static_cast<std::size_t>(startIndex)] = 0;//sets the first indexs gscore to 0
    int startHeuristic = absInt(goalX - 0) + absInt(goalY - 0);//the manhatten distance for the first cell 
    heap.push({startHeuristic, startIndex});//pushes a entry to the heap with the h(n) and index

    std::size_t visited = 0;//lets start counting
    bool reached = (startIndex == goalIndex);//are we there yeet 

    while (!heap.empty())//repeat until the heap is empty 
    {
        Entry entry = heap.pop();//get the entry of the first cell and pops it out of the heap
        int current = entry.second;//sets the current index to the second value of the entry 

        // a cell may appear in the heap multiple times when its gScore improved;
        // closed[] picks the first (lowest-f) pop and discards the stale copies.
        if (closed[static_cast<std::size_t>(current)])//checks if current was processed
        {
            continue;
        }
        closed[static_cast<std::size_t>(current)] = true;//if it wasnt now it was 
        ++visited;//keep em counting 
        if (current == goalIndex)//how about now are we there yet 
        {
            reached = true;
            break;
        }

        int x = current % width;//cords of the current 
        int y = current / width;
        int currentG = gScore[static_cast<std::size_t>(current)];//just the gscore again 

        for (auto [dx, dy] : DIRECTIONS)//checks it for all directions 
        {
            if (!grid.canMove(x, y, dx, dy))//can we go there or nah
            {
                continue;
            }
            int neighborX = x + dx;//neighbors cord 
            int neighborY = y + dy;
            int neighborIndex = grid.index(neighborX, neighborY);//gets the neighbors index 
            if (closed[static_cast<std::size_t>(neighborIndex)])//checks if that neighbor was processed 
            {
                continue;
            }
            int tentative = currentG + 1;//a copy of the Gscore incremented 
            if (tentative < gScore[static_cast<std::size_t>(neighborIndex)])//if first pass tenative < integar max 
            {
                // push a fresh entry instead of trying to decrease-key in place;
                // the older (worse) entry will be filtered on pop by the closed check.
                gScore[static_cast<std::size_t>(neighborIndex)] = tentative;
                parent[static_cast<std::size_t>(neighborIndex)] = current;
                int neighborHeuristic = absInt(goalX - neighborX) + absInt(goalY - neighborY);//calcuates the h(n) for the neighbor 
                heap.push({tentative + neighborHeuristic, neighborIndex});//push the neighbor with its cool shiney new score
            }
        }
    }

    auto endTime = std::chrono::high_resolution_clock::now();//and bang ref get the time
    long long elapsedMicros =
        std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime).count();

    SolveResult result;
    result.visited = visited;
    result.timeMicros = elapsedMicros;
    if (reached)
    {
        result.path = reconstruct(parent, startIndex, goalIndex);
    }
    return result;
}//salute tany
