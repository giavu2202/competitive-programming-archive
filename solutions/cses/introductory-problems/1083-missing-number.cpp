/*
 * Problem: Missing Number
 * Judge: CSES
 * Problem ID: 1083
 * Link: https://cses.fi/problemset/task/1083
 *
 * Algorithm: Math
 * Time Complexity: O(n)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e5 + 5;

long long n;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;

    long long sum = 0;

    for (int i = 1; i < n; ++i) {
        int a;
        cin >> a;
        sum += a;
    }

    cout << n * (n + 1) / 2  - sum;

}

