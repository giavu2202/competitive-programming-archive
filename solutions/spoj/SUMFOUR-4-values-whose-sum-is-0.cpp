/**
 * Problem: 4 values whose sum is 0
 * Judge: SPOJ
 * Problem ID: SUMFOUR
 * Link: https://www.spoj.com/problems/SUMFOUR/
 *
 * Algorithm: Brute Force, Sorting, Binary Search
 * Time Complexity: O(n^2logn)
 * Auxiliary Space: O(n^2)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2505;

int n;
int a[N], b[N], c[N], d[N];
int e[N*N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i] >> c[i] >> d[i];

    int sz = 1;

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            e[sz++] = a[i] + b[j];

    sort(e + 1, e + sz);

    long long result = 0;

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) {
            auto bound = equal_range(e + 1, e + sz, - c[i] - d[j]);
            result += (bound.second - bound.first);
        }

    cout << result;
}

