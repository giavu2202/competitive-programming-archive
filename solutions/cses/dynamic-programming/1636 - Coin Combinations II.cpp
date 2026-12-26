/**
 * Problem: Coin Combinations II
 * Judge: CSES
 * Problem ID: 1636
 * Link: https://www.cses.fi/problemset/task/1636
 *
 * Algorithm: Dynamic Programming
 * Time Complexity: O(nx)
 * Auxiliary Space: O(n + x)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e2 + 5;
const int MOD = 1e9 + 7;

int n, x;
int c[N];
long long dp[1000001];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n >> x;
    for (int i = 1; i <= n; ++i)
        cin >> c[i];

    dp[0] = 1;

    for (int i = 1; i <= n; ++i) {
        for (int sum = 1; sum <= x; ++sum) {
            int coin = c[i];
            if (sum >= coin)
                dp[sum] += dp[sum - coin],
                dp[sum] %= MOD;
        }
    }

    cout << dp[x];
}


