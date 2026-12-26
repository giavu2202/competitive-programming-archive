/**
 * Problem: Dice Combinations
 * Judge: CSES
 * Problem ID: 1633
 * Link: https://www.cses.fi/problemset/task/1633
 *
 * Algorithm: Dynamic Programming
 * Time Complexity: O(n)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e6 + 5;
const int MOD = 1e9 + 7;

int n;
long long ways[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;

    ways[0] = 1ll;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= min(6, i); ++j)
            ways[i] += ways[i - j],
            ways[i] %= MOD;

    cout << ways[n];
}


