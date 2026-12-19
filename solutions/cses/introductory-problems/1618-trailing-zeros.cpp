/**
 * Problem: Trailing Zeros
 * Judge: CSES
 * Problem ID: 1618
 * Link: https://cses.fi/problemset/task/1618
 *
 * Algorithm: Math
 * Time Complexity: O(logn)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;

long long n;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;

    long long result = 0;

    for (int i = 1; i <= 25; ++i)
        result += n / pow(5, i);

    cout << result;
}

