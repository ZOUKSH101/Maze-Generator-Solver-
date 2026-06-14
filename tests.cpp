#include "../src/generator.hpp"
#include "../src/maze.hpp"
#include "../src/minHeap.hpp"
#include "../src/queue.hpp"
#include "../src/solver.hpp"

#include <cstdint>
#include <iostream>
#include <string>

static int passed = 0;
static int failed = 0;

// tiny assertion: prints pass/fail and bumps the right counter.
void expect(bool condition, const std::string& name)
{
    if (condition)
    {
        ++passed;
        std::cout << "  pass: " << name << "\n";
    }
    else
    {
        ++failed;
        std::cout << "  FAIL: " << name << "\n";
    }
}

void testQueueBasic()
{
    std::cout << "[queue basic]\n";
    Queue<int> queue;
    expect(queue.empty(), "empty on construction");
    expect(queue.size() == 0, "size 0 on construction");

    queue.push(1);
    queue.push(2);
    queue.push(3);
    expect(!queue.empty(), "not empty after pushes");
    expect(queue.size() == 3, "size 3 after three pushes");
    expect(queue.front() == 1, "front is the first pushed value");

    expect(queue.pop() == 1, "first pop returns 1");
    expect(queue.pop() == 2, "second pop returns 2");
    expect(queue.pop() == 3, "third pop returns 3");
    expect(queue.empty(), "empty after all pops");
}

void testQueueGrow()
{
    std::cout << "[queue grow]\n";
    Queue<int> queue;
    for (int value = 0; value < 100; ++value)
    {
        queue.push(value);
    }
    expect(queue.size() == 100, "size 100 after 100 pushes");

    bool orderPreserved = true;
    for (int expectedValue = 0; expectedValue < 100; ++expectedValue)
    {
        if (queue.pop() != expectedValue)
        {
            orderPreserved = false;
            break;
        }
    }
    expect(orderPreserved, "fifo order preserved across buffer growths");
}

void testQueueWrap()
{
    std::cout << "[queue wrap]\n";
    // counts are chosen to leave the ring straddling the buffer boundary
    // (default capacity 8): 5 pushes + 3 pops + 5 more pushes lands tail
    // past index 8, exercising the modulo wrap on push.
    Queue<int> queue;
    for (int value = 0; value < 5; ++value)
    {
        queue.push(value);
    }
    for (int popCount = 0; popCount < 3; ++popCount)
    {
        queue.pop();
    }
    for (int value = 5; value < 10; ++value)
    {
        queue.push(value);
    }

    bool orderPreserved = true;
    for (int expectedValue = 3; expectedValue < 10; ++expectedValue)
    {
        if (queue.pop() != expectedValue)
        {
            orderPreserved = false;
            break;
        }
    }
    expect(orderPreserved, "fifo order preserved across ring wrap");
}

void testMinHeapBasic()
{
    std::cout << "[minheap basic]\n";
    MinHeap<int> heap;
    expect(heap.empty(), "empty on construction");

    heap.push(5);
    heap.push(2);
    heap.push(8);
    heap.push(1);
    expect(heap.size() == 4, "size 4 after four pushes");
    expect(heap.top() == 1, "top is the smallest value");

    expect(heap.pop() == 1, "pop 1");
    expect(heap.pop() == 2, "pop 2");
    expect(heap.pop() == 5, "pop 5");
    expect(heap.pop() == 8, "pop 8");
    expect(heap.empty(), "empty after all pops");
}

void testMinHeapSorted()
{
    std::cout << "[minheap sorted]\n";
    MinHeap<int> heap;
    int input[] = {7, 3, 9, 1, 4, 8, 2, 6, 5};
    for (int value : input)
    {
        heap.push(value);
    }

    int previous = -1;
    bool nonDecreasing = true;
    while (!heap.empty())
    {
        int value = heap.pop();
        if (value < previous)
        {
            nonDecreasing = false;
            break;
        }
        previous = value;
    }
    expect(nonDecreasing, "pop order is non-decreasing");
}

void testMazeSolvability()
{
    std::cout << "[maze solvability]\n";
    bool allSolved = true;
    for (int seed = 1; seed <= 20; ++seed)
    {
        Grid grid = generateDfs(20, 15, static_cast<std::uint64_t>(seed));
        SolveResult result = solveBfs(grid);
        if (result.path.empty())
        {
            allSolved = false;
            break;
        }
    }
    expect(allSolved, "bfs finds a path on every one of 20 random mazes");
}

void testSolverAgreement()
{
    std::cout << "[solver agreement]\n";
    // both solvers are shortest-path on unit weights, so the path lengths
    // must match exactly on every maze. visited counts can differ.
    bool sameLength = true;
    for (int seed = 1; seed <= 10; ++seed)
    {
        Grid grid = generateDfs(30, 20, static_cast<std::uint64_t>(seed));
        SolveResult bfsResult = solveBfs(grid);
        SolveResult aStarResult = solveAstar(grid);
        if (bfsResult.path.size() != aStarResult.path.size())
        {
            sameLength = false;
            break;
        }
    }
    expect(sameLength, "bfs and a* return the same path length on 10 mazes");
}

void testDeterminism()
{
    std::cout << "[determinism]\n";
    Grid gridA = generateDfs(25, 15, 12345);
    Grid gridB = generateDfs(25, 15, 12345);

    bool identical = true;
    for (int y = 0; y < gridA.height(); ++y)
    {
        for (int x = 0; x < gridA.width(); ++x)
        {
            if (gridA.at(x, y).walls != gridB.at(x, y).walls)
            {
                identical = false;
                break;
            }
        }
        if (!identical)
        {
            break;
        }
    }
    expect(identical, "same seed produces identical wall layout");
}

int main()
{
    testQueueBasic();
    testQueueGrow();
    testQueueWrap();
    testMinHeapBasic();
    testMinHeapSorted();
    testMazeSolvability();
    testSolverAgreement();
    testDeterminism();

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
