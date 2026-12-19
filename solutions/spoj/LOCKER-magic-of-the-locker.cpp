/**
 * Problem: Magic of the locker
 * Judge: SPOJ
 * Problem ID: LOCKER
 * Link: https://www.spoj.com/problems/LOCKER/
 *
 * Algorithm: Binary Power, Greedy, Math
 * Time Complexity: O(tlogn)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;
const int MOD = 1e9 + 7;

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

    int test;

    cin >> test;

    while (test--) {
        long long n;

        cin >> n;

        if (n <= 3) {
            cout << n << '\n';
        } else if (n % 3 == 0) {
            cout << power(3, n / 3) << '\n';
        } else if (n % 3 == 1) {
            cout << 4 * power(3, (n - 4) / 3) % MOD << '\n';
        } else {
            cout << 2 * power(3, (n - 2) / 3) % MOD << '\n';
        }
    }
}

