#include <bits/stdc++.h>
#include "day3.hpp"
#include <atomic>
#include <thread>

using namespace std;

int main()
{
    vector<string> map;
    string s;

    while (getline(cin, s))
        map.push_back(s);

    if (map.empty()) return 0;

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

    atomic<long long> cnt{0};

    int num_threads = min(
        R, static_cast<int>(max(1u, thread::hardware_concurrency()))
    );

    vector<thread> threads;

    auto worker = [&](int tid)
    {
        long long local_cnt = 0;

        for (int r = tid; r < R; r += num_threads)
        {
            for (int c = 1; c < C; c++)
            {
                for (const auto &p : trees)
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
                        local_cnt++;
                    }
                }
            }
        }

        // Atomic aggregation
        cnt.fetch_add(local_cnt, memory_order_relaxed);
    };

    // Launch threads
    for (int tid = 0; tid < num_threads; tid++)
        threads.emplace_back(worker, tid);

    // Wait for all threads to finish
    for (auto &t : threads)
        t.join();

    cout << cnt.load() << endl;
}