/**
 * Problem: Books
 * Judge: Codeforces
 * Problem ID: 279B
 * Link: https://codeforces.com/contest/279/problem/B
 *
 * Algorithm: Two Pointers
 * Time Complexity: O(n)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;

int n, t;
int a[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    int s = 1;
    int e = 1;
    int ans = 0;
    int time = 0;

    while (e <= n) {
        time += a[e];

        while (time > t) {
            time -= a[s];
            s++;
        }

        ans = max(ans, e - s + 1);
        e++;
    }

    cout << ans;
}

