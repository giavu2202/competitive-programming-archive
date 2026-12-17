/**
 * Problem: Array Description
 * Judge: CSES
 * Problem ID: 1746
 * Link: https://www.cses.fi/problemset/task/1746
 *
 * Algorithm: Dynamic Programming
 * Time Complexity: O(nm)
 * Auxiliary Space: O(nm)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;
const int MOD = 1e9 + 7;

int n, m;
int x[N];
long long dp[100005][105];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];

    if (x[1] != 0)
        dp[1][x[1]] = 1;
    else
        for (int i = 1; i <= m; ++i)
            dp[1][i] = 1;

    for (int i = 2; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            bool not_0 = false;

            if (x[i] != 0) {
                not_0 = true;
                j = x[i];
            }

            dp[i][j] = dp[i - 1][j];

            if (j > 1) {
                dp[i][j] += dp[i - 1][j - 1];
                dp[i][j] %= MOD;
            }

            if (j < m) {
                dp[i][j] += dp[i - 1][j + 1];
                dp[i][j] %= MOD;
            }

            if (not_0)
                break;
        }
    }

    long long result = 0;
    for (int i = 1; i <= m; ++i)
        result += dp[n][i],
        result %= MOD;

    cout << result;
}

