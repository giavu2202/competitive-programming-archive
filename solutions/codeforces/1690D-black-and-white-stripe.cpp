/**
 * Problem: Black and White Stripe
 * Judge: Codeforces
 * Problem ID: 1690D
 * Link: https://codeforces.com/contest/1690/problem/D
 *
 * Algorithm: Two Pointers
 * Time Complexity: O(n)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e5 + 5;

int n, k;
char a[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int test;

    cin >> test;

    while (test--) {
        cin >> n >> k;
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        int white = 0, ans = n;

        for (int e = 1; e <= n; ++e) {
            white += (a[e] == 'W');

            if (e >= k) {
                ans = min(ans, white);
                int s = e - k + 1;
                white -= (a[s] == 'W');
            }
        }

        cout << ans << '\n';
    }
}

