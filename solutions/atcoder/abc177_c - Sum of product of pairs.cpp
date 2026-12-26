/**
 * Problem: Sum of product of pairs
 * Judge: AtCoder
 * Problem ID: abc177_c
 * Link: https://atcoder.jp/contests/abc177/tasks/abc177_c
 *
 * Algorithm: Math, Prefix Sum
 * Time Complexity: O(n)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e5 + 5;
const int MOD = 1e9 + 7;

int n;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;

    long long sum = 0;
    long long result = 0;

    for (int i = 1; i <= n; ++i) {
        int a;

        cin >> a;

        result += (a * sum);
        result %= MOD;
        sum += a;
        sum %= MOD;
    }

    cout << result;
}

