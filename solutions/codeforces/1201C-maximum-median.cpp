/**
 * Problem: Maximum Median
 * Judge: Codeforces
 * Problem ID: 1201C
 * Link: https://codeforces.com/contest/1201/problem/C
 *
 * Algorithm: Sorting, Greedy, Math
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

    sort(a + 1, a + 1 + n);

    long long ans = a[n / 2 + 1];
    long long cnt = 1; /// number of candidates to be increased

    for (int i = n / 2 + 1; i < n; ++i) {
        long long difference = a[i + 1] - a[i]; /// number of operations needed

        if (k >= difference * cnt) {
            k -= difference * cnt;
            cnt++;
            ans = a[i + 1];
        } else
            break;
    }

    cout << ans + k / cnt;
}

