/**
 * Problem: Make It Increasing
 * Judge: Codeforces
 * Problem ID: 1675B
 * Link: https://codeforces.com/contest/1675/problem/B
 *
 * Algorithm: Greedy
 * Time Complexity: O(n)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 3e1 + 5;

int n;
int a[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int test;

    cin >> test;

    while (test--) {
        cin >> n;
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        bool ok = true;
        int ans = 0;

        for (int i = n - 1; i >= 1; --i) {
            while (a[i] && a[i] >= a[i + 1]) {
                a[i] >>= 1;
                ans++;
            }

            if (a[i] == a[i + 1]) {
                ok = false;
                break;
            }
        }

        cout << (ok ? ans : -1) << '\n';
    }
}

