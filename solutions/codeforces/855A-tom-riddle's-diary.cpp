/**
 * Problem: Tom Riddle's Diary
 * Judge: Codeforces
 * Problem ID: 855A
 * Link: https://codeforces.com/contest/855/problem/A
 *
 * Algorithm: Hashing
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e4 + 5;

int n;
map<string,bool> mp;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;

    for (int i = 1; i <= n; ++i) {
        string s;
        cin >> s;
        cout << (mp[s] ? "YES" : "NO") << '\n';
        mp[s] = true;
    }
}

