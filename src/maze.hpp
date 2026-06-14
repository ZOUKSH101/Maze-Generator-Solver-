#pragma once

#include <cstdint>
#include <vector>


constexpr std::uint8_t WALL_NORTH = 1;
constexpr std::uint8_t WALL_EAST  = 2;
constexpr std::uint8_t WALL_SOUTH = 4;
constexpr std::uint8_t WALL_WEST  = 8;
constexpr std::uint8_t WALL_ALL   = WALL_NORTH | WALL_EAST | WALL_SOUTH | WALL_WEST;

struct Cell
{
    std::uint8_t walls;
    bool visited;
};

/*
    fixed-size 2d grid of cells. coordinates are (x, y) with origin top-left,
    x increasing eastward and y increasing southward.
*/
class Grid
{
    public:
        /*
            build a width x height grid with every wall intact.
            args:
                width: positive grid width.
                height: positive grid height.
            returns:
                a fresh grid ready for generation.
        */
        Grid(int width, int height);

        int width() const
        {
            return width_;
        }

        int height() const
        {
            return height_;
        }

        Cell& at(int x, int y)
        {
            return cells_[indexOf(x, y)];
        }

        const Cell& at(int x, int y) const
        {
            return cells_[indexOf(x, y)];
        }

        int index(int x, int y) const
        {
            return y * width_ + x;
        }

        bool inBounds(int x, int y) const
        {
            return x >= 0 && x < width_ && y >= 0 && y < height_;
        }

        /*
            open the wall between two orthogonally adjacent cells.
            args:
                x1, y1: first cell coordinates.
                x2, y2: second cell coordinates. must be a neighbour of (x1, y1).
            returns:
                void. clears matching wall bits on both cells.
        */
        void carve(int x1, int y1, int x2, int y2);

        /*
            is there an open passage from (x, y) by stepping (dx, dy)?
            args:
                x, y: source cell coordinates.
                dx, dy: unit direction (n, e, s, or w).
            returns:
                true iff the neighbour exists and the shared wall is open.
        */
        bool canMove(int x, int y, int dx, int dy) const;

    private:
        std::size_t indexOf(int x, int y) const
        {
            return static_cast<std::size_t>(y) * static_cast<std::size_t>(width_)
                 + static_cast<std::size_t>(x);
        }

        int width_;
        int height_;
        std::vector<Cell> cells_;
};

/*
    ascii-render the maze to stdout with optional path overlay.
    args:
        grid: the maze to render.
        path: cell indices to mark with '*' (may be empty).
    returns:
        void. writes to std::cout; start at top-left, goal at bottom-right.
*/
void render(const Grid& grid, const std::vector<int>& path);
