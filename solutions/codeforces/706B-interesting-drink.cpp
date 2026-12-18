/**
 * Problem: Interesting drink
 * Judge: Codeforces
 * Problem ID: 706B
 * Link: https://codeforces.com/contest/706/problem/B
 *
 * Algorithm: Sorting, Binary Search
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;

int n;
int x[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];

    sort(x + 1, x + 1 + n);

    int q;

    cin >> q;

    while (q--) {
        int m;

        cin >> m;

        cout << upper_bound(x + 1, x + 1 + n, m) - x - 1 << '\n';
    }
}

