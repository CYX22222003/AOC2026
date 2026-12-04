#include <bits/stdc++.h>

using namespace std;

string merge_string(string& s1, string& s2) {
    assert(s1.size() == s2.size());
    string s = "";
    int n = s1.size();
    for (int i = 0; i < n; i++) {
        if (s1[i] == '?') {
            s += s2[i];
        } else {
            if (s2[i] != '?' && s2[i] != s1[i]) return "";
            s += s1[i];
        }
    }
    return s;
}

bool check_str1(string& s, int par_size) {
    // split string into par_size substring ==> append with "?" to make sure every thing align
    // For each of the par_size substring, check whether they are mergeable --> for position can reduce to the same character
    // "abc", "?b?", "??c", this is mergeable
    // "abc", "bb?", this is not mergeable
    assert(par_size > 0);

    int n = s.size();
    string merged(par_size, '?');
    cout << "debug: " << par_size << endl;
    for (int i = 0; i < n; i += par_size) {
        string sub = s.substr(i, par_size);
        sub.resize(par_size, '?');
        cout << "debug: " << sub << endl;
        merged = merge_string(merged, sub);

        if (merged.empty()) return false;
    }

    return true;
}

int process_str1(string& s) {
    int left = 1;
    int right = s.size();
    int res;
    for (int par_size = left; par_size <= right; par_size++) {
        if (check_str1(s, par_size)) {
            return par_size;
        }
    }
    
    return -1;
}

void soln2() {
    string temp;
    string s = "";
    while (getline(cin, temp)) {
        s += temp;
    }

    cout << process_str1(s) << endl;
}

void soln1() {
    string s;
    int out = 0;
    while (getline(cin, s)) {
        out += process_str1(s);
    }
    cout << out << endl;
}

int main() {
    // soln1();
    soln2();
}