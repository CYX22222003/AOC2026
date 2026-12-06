#include "day6.hpp"

int main()
{
    ifstream test("./src/day6/inputs/test.in");
    ifstream input("./src/day6/inputs/input.in");

    cout << "load file" << endl;

    Graph test_graph = buildGraph(test);
    Grid test_grid = buildGrid(test_graph);

    cout << "grid buit" << endl;

    Coordinates test_cord = mapPoints(test_grid, TEST_COORDINATES);
    cout << test_cord.at(7).first << " "
         << test_cord.at(7).second << endl;

    Graph input_graph = buildGraph(input);

    Grid input_grid = buildGrid(input_graph);

    Coordinates actual_cord = mapPoints(input_grid, INPUT_COORDINATES);
    cout << actual_cord.at(2026).first << " " << actual_cord.at(2026).second << endl;
}