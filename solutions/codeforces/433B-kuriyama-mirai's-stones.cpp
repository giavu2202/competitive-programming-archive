/**
 * Problem: Kuriyama Mirai's Stones
 * Judge: Codeforces
 * Problem ID: 433B
 * Link: https://codeforces.com/contest/433/problem/B
 *
 * Algorithm: Prefix Sum
 * Time Complexity: O(n + m)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;

int n;
int v[N];
long long prefixSum1[N], prefixSum2[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> v[i],
        prefixSum1[i] = prefixSum1[i - 1] + v[i];

    sort(v + 1, v + 1 + n);

    for (int i = 1; i <= n; ++i)
        prefixSum2[i] = prefixSum2[i - 1] + v[i];

    int m;

    cin >> m;

    while (m--) {
        int type, l, r;

        cin >> type >> l >> r;

        if (type == 1) {
            cout << prefixSum1[r] - prefixSum1[l - 1] << '\n';
        } else {
            cout << prefixSum2[r] - prefixSum2[l - 1] << '\n';
        }
    }
}

