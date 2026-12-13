/**
 * Problem: Soldier and Badges
 * Judge: Codeforces
 * Problem ID: 546B
 * Link: https://codeforces.com/contest/546/problem/B
 *
 * Algorithm: Sorting, Greedy, Linear Scan
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 3e3 + 5;

int n;
int a[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    sort(a + 1, a + 1 + n);

    int result = 0;

    for (int i = 2; i <= n; ++i) {
        if (a[i] > a[i - 1])
            continue;

        int difference = a[i - 1] - a[i] + 1;
        a[i] += difference;
        result += difference;
    }

    cout << result;
}

