/**
 * Problem: Burning Midnight Oil
 * Judge: Codeforces
 * Problem ID: 165B
 * Link: https://codeforces.com/contest/165/problem/B
 *
 * Algorithm: Binary Search
 * Time Complexity: O((logn)^2)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e1 + 5;

int n, k;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n >> k;

    int ans = 1;
    int left = 1;
    int right = 1e9;

    while (left <= right) {
        int mid = left + right >> 1;
        int v = mid;
        int exponent = 0;
        long long total = 0;

        while (true) {
            long long lines = v / (long long) pow(k, exponent);

            if (lines == 0)
                break;

            total += lines;
            exponent++;
        }

        if (total >= n) {
            right = mid - 1;
            ans = mid;
        } else {
            left = mid + 1;
        }
    }

    cout << ans;
}

