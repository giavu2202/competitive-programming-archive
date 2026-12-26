/**
 * Problem: Coin Piles
 * Judge: CSES
 * Problem ID: 1754
 * Link: https://cses.fi/problemset/task/1754
 *
 * Algorithm: Math
 * Time Complexity: O(1)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int t;

    cin >> t;

    while (t--) {
        int a, b;

        cin >> a >> b;

        if (a > b) swap(a, b);

        int decrease = b - a;
        a -= decrease;
        b -= decrease * 2;

        if (a < 0 || a % 3) {
            cout << "NO" << '\n';
        } else {
            cout << "YES" << '\n';
        }
    }
}


