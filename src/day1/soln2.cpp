#include <bits/stdc++.h>

using namespace std;

int main() {
    unordered_map<int, int> counter;

    string s;
    int id;
    int c1 = INT_MAX, id1 = 0;
    int c2 = INT_MAX, id2 = 0;
    int c3 = INT_MAX, id3 = 0;
    vector<int> id_storage;
    while (getline(cin, s)) {
        id = stoi(s);
        if (counter.find(id) == counter.end()) {
            counter[id] = 1; id_storage.push_back(id);
        }
        else counter[id] += 1;
    }

    for (auto id : id_storage) {
        int cnt = counter[id];
        cout << "id - " << id << "," << "cnt - " << cnt << endl;
        if (cnt <= c1) {
            c3 = c2; c2 = c1; c1 = cnt;
            id3 = id2; id2 = id1; id1 = id;
        } else if (cnt >= c1 && cnt <= c2) {
            c3 = c2; c2 = cnt;
            id3 = id2; id2 = id;
        } else if (cnt >= c2 && cnt <= c3) {
            c3 = cnt;
            id3 = id;
        }

        cout << c1 << "," << c2 << "," << c3 << endl;
        cout << id1 << "," << id2 << "," << id3 << endl;
    }

    cout << id1 * id2 * id3 << endl;
}