/**
 * Problem: The last digit
 * Judge: SPOJ
 * Problem ID: LASTDIG
 * Link: https://www.spoj.com/problems/LASTDIG/
 *
 * Algorithm: Binary Power, Math
 * Time Complexity: O(tlogb)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 3e1 + 5;
const int MOD = 10;

/// P/s: Delete redundant parts by yourself

long long power(long long n, long long k) {
    long long result = 1;

    while (k) {
        if (k & 1) result = result * n % MOD;
        n *= n;
        n %= MOD;
        k >>= 1;
    }

    return result;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int t;

    cin >> t;

    while (t--) {
        long long a, b;
        cin >> a >> b;
        cout << power(a, b) % 10 << '\n';
    }
}


