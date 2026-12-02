#include <bits/stdc++.h>

using namespace std;

int index(char c) {
    switch (c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
    }
    return -1;
}


int chr(int c) {
    switch (c) {
        case 0: return 'r';
        case 1: return 'o';
        case 2: return 'y';
        case 3: return 'g';
        case 4: return 'b';
        case 5: return 'v';
    }
    return -1;
}

int main() {
    string instruction;
    cin >> instruction;
    unordered_map<int, int> counter;
    int id = 0;
    // debug
    // cout << instruction << endl;
    for (auto& c : instruction) {
        id = index(c);
        if (counter.find(id) == counter.end()) {
            counter[id] = 1;
        } else {
            counter[id]++;
        }
    }

    // debug
    // for (auto& p : counter) {
    //     cout << p.first <<" " << p.second << endl;
    // }

    string s = "";
    int r_cnt = counter[0];
    for (int i = 0; i < r_cnt; i++) {
        s += chr(0);
    }

    for (int i = 5; i >= 1; i--) {
        int r_cnt = counter[i];
        for (int j = 0; j < r_cnt; j++) {
            s += chr(i);
        }
    }
    cout << s << endl;
    // print the output and supply it to the program of soln.cpp
    return 0;
}