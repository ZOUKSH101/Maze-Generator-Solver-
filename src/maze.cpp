#include "maze.hpp"

#include <iostream>

Grid::Grid(int width, int height)
    : width_(width),
      height_(height),
      cells_(static_cast<std::size_t>(width) * static_cast<std::size_t>(height))
{
    for (auto& cell : cells_)
    {
        cell.walls = WALL_ALL;
        cell.visited = false;
    }
}

void Grid::carve(int x1, int y1, int x2, int y2)
{
    int dx = x2 - x1;
    int dy = y2 - y1;
    Cell& cellA = at(x1, y1);
    Cell& cellB = at(x2, y2);

    // a shared wall lives on both cells, so opening it clears the bit on each side.
    if (dx == 1)
    {
        cellA.walls = static_cast<std::uint8_t>(cellA.walls & ~WALL_EAST);
        cellB.walls = static_cast<std::uint8_t>(cellB.walls & ~WALL_WEST);
    }
    else if (dx == -1)
    {
        cellA.walls = static_cast<std::uint8_t>(cellA.walls & ~WALL_WEST);
        cellB.walls = static_cast<std::uint8_t>(cellB.walls & ~WALL_EAST);
    }
    else if (dy == 1)
    {
        cellA.walls = static_cast<std::uint8_t>(cellA.walls & ~WALL_SOUTH);
        cellB.walls = static_cast<std::uint8_t>(cellB.walls & ~WALL_NORTH);
    }
    else if (dy == -1)
    {
        cellA.walls = static_cast<std::uint8_t>(cellA.walls & ~WALL_NORTH);
        cellB.walls = static_cast<std::uint8_t>(cellB.walls & ~WALL_SOUTH);
    }
}

bool Grid::canMove(int x, int y, int dx, int dy) const
{
    if (!inBounds(x + dx, y + dy))
    {
        return false;
    }
    const Cell& cell = at(x, y);
    if (dx == 1)  return (cell.walls & WALL_EAST)  == 0;
    if (dx == -1) return (cell.walls & WALL_WEST)  == 0;
    if (dy == 1)  return (cell.walls & WALL_SOUTH) == 0;
    if (dy == -1) return (cell.walls & WALL_NORTH) == 0;
    return false;
}

void render(const Grid& grid, const std::vector<int>& path)
{
    int width = grid.width();
    int height = grid.height();

    // each grid row prints two text rows: the cell contents (north wall is the
    // previous row's south wall) and then the row of south walls below them.
    std::vector<bool> onPath(
        static_cast<std::size_t>(width) * static_cast<std::size_t>(height),
        false
    );
    for (int cellIndex : path)
    {
        onPath[static_cast<std::size_t>(cellIndex)] = true;
    }

    for (int x = 0; x < width; ++x)
    {
        std::cout << "+--";
    }
    std::cout << "+\n";

    for (int y = 0; y < height; ++y)
    {
        std::cout << "|";
        for (int x = 0; x < width; ++x)
        {
            char glyph = ' ';
            if (x == 0 && y == 0)
            {
                glyph = 'S';
            }
            else if (x == width - 1 && y == height - 1)
            {
                glyph = 'G';
            }
            else if (onPath[static_cast<std::size_t>(grid.index(x, y))])
            {
                glyph = '*';
            }
            std::cout << ' ' << glyph;
            bool openEast = (grid.at(x, y).walls & WALL_EAST) == 0;
            std::cout << (openEast ? ' ' : '|');
        }
        std::cout << "\n";

        std::cout << "+";
        for (int x = 0; x < width; ++x)
        {
            bool openSouth = (grid.at(x, y).walls & WALL_SOUTH) == 0;
            std::cout << (openSouth ? "  " : "--");
            std::cout << "+";
        }
        std::cout << "\n";
    }
}
