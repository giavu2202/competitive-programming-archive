/**
 * Problem: Fence
 * Judge: Codeforces
 * Problem ID: 363B
 * Link: https://codeforces.com/contest/363/problem/B
 *
 * Algorithm: Sliding Window
 * Time Complexity: O(n)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e5 + 5;

int n, k;
int h[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> h[i];

    int answer = 1;
    int bestSum = INT_MAX;
    int sum = 0;

    for (int r = 1; r <= n; ++r) {
        int l = max(0, r - k);

        sum += h[r];
        sum -= h[l];

        if (r < k)
            continue;

        if (bestSum > sum) {
            bestSum = sum;
            answer = l + 1;
        }
    }

    cout << answer;
}


