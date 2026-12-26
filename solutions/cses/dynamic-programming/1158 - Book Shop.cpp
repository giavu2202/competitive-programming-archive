/**
 * Problem: Book Shop
 * Judge: CSES
 * Problem ID: 1158
 * Link: https://www.cses.fi/problemset/task/1158
 *
 * Algorithm: Dynamic Programming
 * Time Complexity: O(nx)
 * Auxiliary Space: O(nx)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e3 + 5;

int n, x;
int h[N], s[N];
int dp[1005][100005];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n >> x;
    for (int i = 1; i <= n; ++i)
        cin >> h[i];
    for (int i = 1; i <= n; ++i)
        cin >> s[i];

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= x; ++j) {
            dp[i][j] = dp[i - 1][j];

            if (j >= h[i])
                dp[i][j] = max(dp[i][j], dp[i - 1][j - h[i]] + s[i]);
        }
    }

    cout << dp[n][x];
}

