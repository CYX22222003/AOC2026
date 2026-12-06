#include "day6.hpp"

int getCenter(const Grid &grid)
{
    int n = grid.size();
    assert(n > 0 && n % 2 == 1);

    return grid[n / 2][n / 2];
}

int main()
{
    Graph g = buildGraph();
    Grid grid = buildGrid(g);
    printGrid(grid);
    cout << getCenter(grid) << endl;
}