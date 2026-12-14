/**
 * Problem: Removing Digits
 * Judge: CSES
 * Problem ID: 1637
 * Link: https://www.cses.fi/problemset/task/1637
 *
 * Algorithm: Dynamic Programming
 * Time Complexity: O(n)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e6 + 5;

int n;
int dp[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;

    for (int num = 1; num <= n; ++num) {
        dp[num] = 2e9;

        int temp = num;
        while (temp) {
            int digit = temp % 10;
            dp[num] = min (dp[num], dp[num - digit] + 1);
            temp /= 10;
        }
    }

    cout << dp[n];
}

