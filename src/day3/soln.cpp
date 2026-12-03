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
    unordered_set<coordinate, CoordinateHash> trees;
    for (int r = 0; r < R; r++)
    {
        for (int c = 0; c < C; c++)
        {
            if (map[r][c] == '#')
                trees.insert(coordinate{r, c});
        }
    }

    int L = R > C ? C : R, cnt = 0;
    for (int s = 1; s <= L - 1; s++)
    {
        for (auto &p : trees)
        {
            int r = p.first, c = p.second;
            int r1 = r + s, c1 = c, r2 = r + s, c2 = c + s, r3 = r, c3 = c + s;

            if (check_all(r1, c1, r2, c2, r3, c3, trees))
                cnt++;
        }
    }

    cout << cnt << endl;
}