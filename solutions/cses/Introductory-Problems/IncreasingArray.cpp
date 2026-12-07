/*
 * Problem: Increasing Array
 * Judge: CSES
 * Problem ID: 1094
 * Link: https://www.cses.fi/problemset/task/1094
 *
 * Algorithm: Linear Scan
 * Time Complexity: O(n)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e5 + 5;

int n;
int x[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    long long ans = 0;

    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> x[i];
    }

    for (int i = 2; i <= n; ++i) {
        if (x[i] < x[i - 1]) {
            ans += x[i - 1] - x[i];
            x[i] = x[i - 1];
        }
    }

    cout << ans;
}


