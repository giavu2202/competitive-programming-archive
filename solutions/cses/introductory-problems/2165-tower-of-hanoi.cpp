/**
 * Problem: Tower of Hanoi
 * Judge: CSES
 * Problem ID: 2165
 * Link: https://cses.fi/problemset/task/2165
 *
 * Algorithm: Recursion
 * Time Complexity: O(2^n)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e1 + 5;

int n;

void towerOfHanoi(int n, int sourceRod, int auxiliaryRod, int targetRod) {
    if (n == 1) {
        cout << sourceRod << " " << targetRod << '\n';
        return;
    }

    towerOfHanoi(n - 1, sourceRod, targetRod, auxiliaryRod);

    cout << sourceRod << " " << targetRod << '\n';

    towerOfHanoi(n - 1, auxiliaryRod, sourceRod, targetRod);
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;

    cout << (1 << n) - 1 << '\n';

    towerOfHanoi(n, 1, 2, 3);
}

