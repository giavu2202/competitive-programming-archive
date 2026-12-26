/**
 * Problem: Less or Equal
 * Judge: Codeforces
 * Problem ID: 977C
 * Link: https://codeforces.com/contest/977/problem/C
 *
 * Algorithm: Sorting
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e5 + 5;

int n, k;
int a[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    a[0] = 1;

    sort(a + 1, a + 1 + n);

    if (a[k] == a[k + 1])
        cout << -1;
    else
        cout << a[k];
}

