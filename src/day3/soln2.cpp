#include <bits/stdc++.h>
#include "day3.hpp"

using namespace std;

int main()
{
    vector<string> map;
    string s;
    while (getline(cin, s))
        map.push_back(s);
    int R = map.size(), C = map[0].size();
    cout << R << " " << C << endl;

    // Build trees
    unordered_set<coordinate, CoordinateHash> trees;
    for (int r = 0; r < R; r++)
    {
        for (int c = 0; c < C; c++)
        {
            if (map[r][c] == '#')
                trees.insert(coordinate{r, c});
        }
    }
    int cnt = 0;
    // Check each tree cordinates
    for (int r = 0; r < R; r++)
    {
        for (int c = 1; c < C; c++)
        {
            // simulate rotated square cordinates, each diff by a triangle of (r, c)
            // let p be the top left vertice v1 --(+r, +c)--> v2 --(+c, -r)--> v3 --(-r, -c)--> v4  ---(-c, +r)--> v1
            if (r == 0 && c == 0) continue;

            for (auto &p : trees)
            {
                coordinate v1 = p;
                coordinate v2 = {v1.first + r, v1.second + c};
                coordinate v3 = {v2.first + c, v2.second - r};
                coordinate v4 = {v3.first - r, v3.second - c};
                assert(v4.first - c == v1.first);
                assert(v4.second + r == v1.second);
                if (check_all(v2.first, v2.second,
                              v3.first, v3.second,
                              v4.first, v4.second, trees))
                {
                    cnt++;
                }
            }
        }
    }
    cout << cnt << endl;
}