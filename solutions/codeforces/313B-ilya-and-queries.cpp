/**
 * Problem: Ilya and Queries
 * Judge: Codeforces
 * Problem ID: 313B
 * Link: https://codeforces.com/contest/313/problem/B
 *
 * Algorithm: Prefix Sum
 * Time Complexity: O(n + m)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;

int n;
string s;
int prefixSum[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> s;

    n = s.size();
    s = ' ' + s;

    for (int i = 1; i < n; ++i)
        prefixSum[i] = prefixSum[i - 1] + (s[i] == s[i + 1]);

    int m;

    cin >> m;

    while (m--) {
        int l, r;

        cin >> l >> r;

        cout << prefixSum[r - 1] - prefixSum[l - 1] << '\n';
    }
}


