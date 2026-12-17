/**
 * Problem: Beautiful Array
 * Judge: Codeforces
 * Problem ID: 1715B
 * Link: https://codeforces.com/contest/1715/problem/B
 *
 * Algorithm: Greedy, Math
 * Time Complexity: O(tn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;

/**
 * Consider:
 * x1 = k * y1 + z1
 * x2 = k * y2 + z2
 * ...
 * xn = k * yn + zn
 * zi in [0, k - 1]

 * We already have:
 *    y1 + y2 + ... + yn = b
 *    x1 + x2 + ... + xn = s
 * -> z1 + z2 + ... + zn = s - kb
 *
 * Let A = s - kb
 * If (A < 0), then we can't construct such satisfied array, print -1
 * Else, just construct the array where:
 *  1. y1 = b, others = 0
 *  2. Distributed each zi in range[0, k - 1] s.t. sum of them equals s - kb (= A)
 *     (Here, we greedily take k - 1 and so on)
 *     If can't distribute, print -1
 */

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int test;

    cin >> test;

    while (test--) {
        long long n, k, b, s;

        cin >> n >> k >> b >> s;

        long long A = s - k * b;

        if (A < 0) {
            cout << -1 << '\n';
        } else {
            vector<long long> z;

            for (int i = 1; i <= n; ++i) {
                long long remainder = min(A, k - 1);
                A -= remainder;
                z.push_back(remainder);
            }

            if (A) {
                cout << -1 << '\n';
            } else {
                cout << k * b + z[0] << " ";
                for (int i = 1; i < n; ++i)
                    cout << z[i] << " ";
                cout << '\n';
            }
        }
    }
}

