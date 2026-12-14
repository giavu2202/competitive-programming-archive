/**
 * Problem: Minimizing Coins
 * Judge: CSES
 * Problem ID: 1634
 * Link: https://www.cses.fi/problemset/task/1634
 *
 * Algorithm: Dynamic Programming
 * Time Complexity: O(nx)
 * Auxiliary Space: O(n + x)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e2 + 5;

int n, x;
int c[N];
int dp[1000001];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n >> x;
    for (int i = 1; i <= n; ++i)
        cin >> c[i];

    for (int i = 1; i <= x; ++i)
        dp[i] = INT_MAX;

    for (int sum = 1; sum <= x; ++sum) {
        for (int i = 1; i <= n; ++i) {
            int coin = c[i];
            if (coin <= sum && dp[sum - coin] != INT_MAX)
                dp[sum] = min(dp[sum], dp[sum - coin] + 1);
        }
    }

    cout << (dp[x] == INT_MAX ? -1 : dp[x]);
}

