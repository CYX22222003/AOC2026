#pragma once

#include <bits/stdc++.h>

using namespace std;

// ============================================================
// Input Handling and Graph simulation
// ============================================================

using Graph = unordered_map<int, unordered_set<int>>;

void process_line(Graph &g, string &s)
{
    stringstream ss{s};
    string t;
    if (!getline(ss, t, '-') || t.empty())
        return;

    int src = stoi(t);
    g.try_emplace(src);

    while (getline(ss, t, ','))
    {
        if (t.empty())
            continue;
        int dest = stoi(t);
        g[src].insert(dest);
        g[dest].insert(src);
    }
}

void validate_graph(const Graph &g)
{
    size_t n = g.size();
    size_t k = sqrt(n);
    assert(n > 0 && k * k == n);
    for (const auto &[node, neighbors] : g)
    {
        assert(neighbors.size() >= 2);
    }
}

Graph buildGraph(istream &in = cin)
{
    Graph graph;

    string line;

    while (getline(in, line))
        process_line(graph, line);
    validate_graph(graph);
    return graph;
}

// ============================================================
// Grid formulation
// ============================================================

using Grid = vector<vector<int>>;

Grid buildGrid(const Graph &graph)
{
    validate_graph(graph);

    int n = sqrt(graph.size());

    Grid grid = Grid(n, vector<int>(n, 0));
    unordered_set<int> placed;

    // fill the grid using graph information

    // 1. fix the corner -> those edges that has only two neigbors -> if we don't have exactly 4, throw an error

    vector<int> corners;

    for (const auto &[node, neighbors] : graph)
    {
        if (neighbors.size() == 2)
            corners.push_back(node);
    }

    if (corners.size() != 4)
        throw runtime_error("Expected exactly 4 corners");

    grid[0][0] = corners[0];
    placed.insert(corners[0]);

    // 2. fix the edge -> starting from any corner to find the nodes on edges (those nodes should have exactly 3 neighbors)
    auto fill_edge = [&](int r, int c, int dr, int dc, int steps)
    {
        for (int i = 1; i <= steps; i++)
        {
            int curr = grid[r][c];

            // Boundary nodes have degree 3, corners have degree 2
            int degree = (i == n - 1) ? 2 : 3;

            bool found = false;

            for (int next : graph.at(curr))
            {
                if (placed.count(next))
                    continue;

                if (graph.at(next).size() != degree)
                    continue;

                r += dr;
                c += dc;

                grid[r][c] = next;
                placed.insert(next);

                found = true;
                break;
            }

            if (!found)
                throw runtime_error("Cannot construct boundary");
        }
    };

    fill_edge(0, 0, 0, 1, n - 1);          // Top
    fill_edge(0, n - 1, 1, 0, n - 1);      // Right
    fill_edge(n - 1, n - 1, 0, -1, n - 1); // Bottom
    fill_edge(n - 1, 0, -1, 0, n - 2);     // Left

    // 3. fill the rest -> starting from the top left unfilled (value of 0), tried to find the
    // intersect of its corresponding nodes in the edge, continue untill all grids are filled

    for (int r = 1; r < n - 1; r++)
    {
        for (int c = 1; c < n - 1; c++)
        {
            int top = grid[r - 1][c];
            int left = grid[r][c - 1];

            bool found = false;

            for (int node : graph.at(top))
            {
                if (placed.count(node))
                    continue;

                if (graph.at(left).count(node))
                {
                    grid[r][c] = node;
                    placed.insert(node);

                    found = true;
                    break;
                }
            }

            if (!found)
                throw runtime_error("Cannot construct interior");
        }
    }

    return grid;
}

void printGrid(const Grid &grid)
{
    for (const auto &row : grid)
    {
        for (int node : row)
            cout << setw(5) << node;
        cout << '\n';
    }
}

// ============================================================
// Build Grid with Coordinates
// ============================================================

using Coordinates = unordered_map<int, pair<int, int>>;

Coordinates TEST_COORDINATES = {{1, {11, 20}}, {2, {10, 22}}, {3, {12, 20}}};

Coordinates INPUT_COORDINATES = {{1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}};

// Rotate clockwise by 90 degrees
void rotateGrid(Grid &grid)
{
    int n = grid.size();
    Grid rotated(n, vector<int>(n));

    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++)
            rotated[c][n - 1 - r] = grid[r][c];

    grid = std::move(rotated);
}

// Flip vertically (swap top and bottom)
void flipGrid(Grid &grid)
{
    reverse(grid.begin(), grid.end());
}

// Find the relative (x, y) position of a vertex
pair<int, int> findPosition(const Grid &grid, int node)
{
    int n = grid.size();

    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++)
            if (grid[r][c] == node)
                return {r, c};

    throw runtime_error("Vertex not found");
}

// Check relative displacements between reference vertices
bool checkOritentation(const Grid &grid, const Coordinates &cons)
{
    const auto &[ref, ref_pos] = *cons.begin();

    auto [x0, y0] = findPosition(grid, ref);
    auto [ax0, ay0] = ref_pos;

    for (const auto &[node, pos] : cons)
    {
        auto [x, y] = findPosition(grid, node);
        auto [ax, ay] = pos;

        if (x - x0 != ax - ax0 || y - y0 != ay - ay0)
            return false;
    }

    return true;
}

// Fill actual coordinates using any reference vertex
Coordinates fillGrid(const Grid &grid, const Coordinates &cons)
{
    int n = grid.size();
    Coordinates coords;

    const auto &[ref, ref_pos] = *cons.begin();

    auto [r0, c0] = findPosition(grid, ref);
    auto [x0, y0] = ref_pos;

    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++)
            coords[grid[r][c]] = {
                x0 + r - r0,
                y0 + c - c0};

    return coords;
}

Coordinates mapPoints(Grid grid, const Coordinates &cons)
{
    if (cons.empty())
        throw runtime_error("At least one reference is required");

    int n = grid.size();

    // Try all 8 orientations
    for (int f = 0; f < 2; f++)
    {
        for (int rot = 0; rot < 4; rot++)
        {
            if (checkOritentation(grid, cons)) // check the relative position of the cordinates meet the actual cordinates
            {
                return fillGrid(grid, cons); // fill the grid, since the orientation is correct, start from any member of cons with known actual coordinates
            }

            rotateGrid(grid);
        }

        flipGrid(grid);
    }

    throw runtime_error("No consistent coordinate mapping found");
}