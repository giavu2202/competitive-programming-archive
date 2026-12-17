/**
 * Problem: Number of Pairs
 * Judge: Codeforces
 * Problem ID: 1538C
 * Link: https://codeforces.com/problemset/problem/1538/C
 *
 * Algorithm: Sorting, Binary Search, Math
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e5 + 5;

int n, l, r;
int a[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int test;

    cin >> test;

    while (test--) {
        cin >> n >> l >> r;
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        sort(a + 1, a + 1 + n);

        long long result = 0;

        for (int i = 1; i <= n; ++i) {
            int leftLimit = lower_bound(a + 1 + i, a + 1 + n, l - a[i]) - a;
            int rightLimit = upper_bound(a + 1 + i, a + 1 + n, r - a[i]) - a - 1;
            int x = rightLimit - leftLimit + 1;
            result += max(0, x);
        }

        cout << result << '\n';
    }
}


