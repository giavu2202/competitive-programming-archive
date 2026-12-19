/**
 * Problem: Creating Strings
 * Judge: CSES
 * Problem ID: 1622
 * Link: https://cses.fi/problemset/task/1622
 *
 * Algorithm: Brute Force
 * Time Complexity: O(n!)
 * Auxiliary Space: O(n!)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 8e0 + 5;

int n;
string s;

int permutation[N];
bool used[N];
map<string,bool> exist;

void process() {
    string str;

    for (int i = 1; i <= n; ++i)
        str += s[permutation[i]];

    exist[str] = true;
}

void gen(int pos) {
    if (pos > n) {
        process();
        return;
    }

    for (int i = 1; i <= n; ++i) {
        if (used[i]) continue;
        used[i] = true;
        permutation[pos] = i;
        gen(pos + 1);
        used[i] = false;
        permutation[pos] = 0;
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> s;

    n = s.size();
    s = ' ' + s;

    gen(1);

    cout << exist.size() << '\n';
    for (auto s : exist)
        cout << s.first << '\n';
}


