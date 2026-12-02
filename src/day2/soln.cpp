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

int dist(int s, int d) {
    if (d > s) return d - s;
    if (d <= s) return 6 - s + d;
    return -1;
}

void update_pos(int& s, int dist) {
    s = (s + dist) % 6;
}

int main() {
    string instruction;
    cin >> instruction;
    int src = 0, instr = 0, d = 0, out = 0;
    for (auto& c : instruction) {
        instr = index(c);
        d = dist(src, instr);
        update_pos(src, d);
        out += d;
    }
    cout << out << endl;
    return 0;
}