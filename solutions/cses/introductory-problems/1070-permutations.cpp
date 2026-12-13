/**
 * Problem: Permutations
 * Judge: CSES
 * Problem ID: 1070
 * Link: https://cses.fi/problemset/task/1070
 *
 * Algorithm: Greedy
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

    if (n == 2 || n == 3) {
        cout << "NO SOLUTION";
        exit(0);
    }

    for (int i = 2; i <= n; i += 2) cout << i << " ";
    for (int i = 1; i <= n; i += 2) cout << i << " ";
}

