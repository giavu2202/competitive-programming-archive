/**
 * Problem: K-th Not Divisible by n
 * Judge: Codeforces
 * Problem ID: 1352C
 * Link: https://codeforces.com/contest/1352/problem/C
 *
 * Algorithm: Math
 * Time Complexity: O(1)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e5 + 5;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int test;

    cin >> test;

    while (test--) {
        int n, k;

        cin >> n >> k;

        cout << n * (k / (n - 1)) + k % (n - 1) - (k % (n - 1) == 0) << '\n';
    }
}

