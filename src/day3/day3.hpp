#include <bits/stdc++.h>
using namespace std;
using coordinate = pair<int, int>;

struct CoordinateHash
{
    size_t operator()(const coordinate &p) const
    {
        return hash<int>{}(p.first) * 1000000007ULL + hash<int>{}(p.second);
    }
};

bool check_all(int r1, int c1, int r2, int c2, int r3, int c3, unordered_set<coordinate, CoordinateHash> &trees)
{
    return trees.count({r1, c1}) &&
       trees.count({r2, c2}) &&
       trees.count({r3, c3});
}