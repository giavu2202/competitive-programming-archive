/**
 * Problem: Grid Paths I
 * Judge: CSES
 * Problem ID: 1638
 * Link: https://www.cses.fi/problemset/task/1638
 *
 * Algorithm: Dynamic Programming
 * Time Complexity: O(n^2)
 * Auxiliary Space: O(n^2)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e3 + 5;
const int MOD = 1e9 + 7;

int n;
char a[N][N];
long long dp[N][N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> a[i][j];

    dp[1][1] = (a[1][1] == '.');

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (a[i][j] == '*')
                continue;

            dp[i][j] += dp[i - 1][j];
            dp[i][j] %= MOD;
            dp[i][j] += dp[i][j - 1];
            dp[i][j] %= MOD;
        }
    }

    cout << dp[n][n];
}

