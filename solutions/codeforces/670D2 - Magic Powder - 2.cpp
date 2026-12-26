/**
 * Problem: Magic Powder - 2
 * Judge: Codeforces
 * Problem ID: 670D2
 * Link: https://codeforces.com/contest/670/problem/D2
 *
 * Algorithm: Binary Search, Linear Scan
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;

int n, k, ans;
int a[N], b[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];

    int l = 0, r = INT_MAX;

    while (l <= r) {
        long long mid = (long long) l + r >> 1;
        long long lack = 0;

        for (int i = 1; i <= n; ++i) {
            lack += max(0ll, (long long) a[i] * mid - b[i]);
            if (lack > k)
                break;
        }

        if (lack <= k) {
            l = mid + 1;
            ans = mid;
        } else {
            r = mid - 1;
        }
    }

    cout << ans;
}

