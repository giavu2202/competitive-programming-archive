/**
 * Problem: Bit Strings
 * Judge: CSES
 * Problem ID: 1617
 * Link: https://cses.fi/problemset/task/1617
 *
 * Algorithm: Math, Binary Power
 * Time Complexity: O(logn)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e6 + 5;
const int MOD = 1e9 + 7;

int n;

long long power(long long n, long long k) {
    long long result = 1;

    while (k) {
        if (k & 1) result = result * n % MOD;
        n = n * n % MOD;
        k >>= 1;
    }

    return result;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;

    cout << power(2, n);
}

