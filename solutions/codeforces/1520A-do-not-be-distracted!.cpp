/**
 * Problem: Do Not Be Distracted!
 * Judge: Codeforces
 * Problem ID: 1520A
 * Link: https://codeforces.com/contest/1520/problem/A
 *
 * Algorithm: Hashing, Linear Scan
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 5e1 + 5;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int test;

    cin >> test;

    while(test--) {
        int n;
        bool ok = true;
        string s;
        unordered_map<char, bool> mp;

        cin >> n >> s;

        mp[s[0]] = true;

        for (int i = 1; i < n; ++i) {
            if (s[i] != s[i - 1] && mp[s[i]] == true) {
                ok = false;
                break;
            }
            mp[s[i]] = true;
        }

        cout << (ok ? "YES" : "NO") << '\n';
    }
}

