/**
 * Problem: Number Spiral
 * Judge: CSES
 * Problem ID: 1071
 * Link: https://cses.fi/problemset/task/1071
 *
 * Algorithm: Math
 * Time Complexity: O(t)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e5 + 5;

/// Find which spiral layer it is stading on based on max

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int t;

    cin >> t;

    while (t--) {
        long long x, y, z;

        cin >> x >> y;

        z = max(x, y);

        cout << z * z - (z % 2 ? abs(x - 1) + abs(y - z)
                               : abs(x - z) + abs(y - 1)) << '\n';
    }
}

