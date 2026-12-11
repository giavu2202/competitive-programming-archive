/*
 * Problem: Increasing Array
 * Judge: CSES
 * Problem ID: 1094
 * Link: https://cses.fi/problemset/task/1094
 *
 * Algorithm: Greedy, Linear Scan
 * Time Complexity: O(n)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e5 + 5;

int n;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;

    long long previous;
    cin >> previous;

    long long operations = 0;

    for (int i = 1; i < n; ++i) {
        long long current;
        cin >> current;

        if (current < previous)
            operations += previous - current;
        else
            previous = current;
    }

    cout << operations << '\n';

    return 0;
}


