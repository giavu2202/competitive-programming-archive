/**
 * Problem: Parking Lot
 * Judge: Codeforces
 * Problem ID: 630I
 * Link: https://codeforces.com/contest/630/problem/I
 *
 * Algorithm: Math
 * Time Complexity: O(logn)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 3e1 + 5;

int n;

long long power(long long n, long long k) {
    long long result = 1;

    while (k > 0) {
        if (k & 1) result = result * n;
        n *= n;
        k >>= 1;
    }

    return result;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;

    long long lot = (n << 1) - 2;
    long long edgeCase = 2 * 4 * 3 * power(4, lot - n - 1);
    long long innerCase = (lot - 2 - n + 1) * 4 * 3 * 3 * power(4, lot - n - 2);

    cout << edgeCase + innerCase;
}

