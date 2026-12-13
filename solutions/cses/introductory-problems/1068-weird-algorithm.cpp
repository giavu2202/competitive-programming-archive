/**
 * Problem: Weird Algorithm
 * Judge: CSES
 * Problem ID: 1068
 * Link: https://cses.fi/problemset/task/1068
 *
 * Algorithm: Implementation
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

    while (n != 1) {
        cout << n << ' ';
        if (n % 2 == 1)
            n = n * 3 + 1;
        else
            n = n >> 1;
    }

    cout << n;
}

