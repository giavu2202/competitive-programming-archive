/**
 * Problem: Two Sets
 * Judge: CSES
 * Problem ID: 1092
 * Link: https://cses.fi/problemset/task/1092
 *
 * Algorithm: Math, Greedy
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e6 + 5;

int n;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;

    long long sum = n * (n + 1) >> 1;

    if (sum & 1) {
        cout << "NO";
    } else {
        cout << "YES" << '\n';

        set<int> g1, g2;

        for (int i = 1; g1.size() < n + 1 >> 1; ++i)
            g1.insert(i),
            g1.insert(n - i + 1);

        for (int i = (n + 1 >> 2) + 1; i <= n + 1 >> 1; ++i)
            g2.insert(i),
            g2.insert(n - i + 1);

        if (n & 1) {
            int difference = n + 1 >> 2;
            g1.erase(difference);
            g2.insert(difference);
        }

        cout << g1.size() << '\n';
        for (auto x : g1) cout << x << " ";
        cout << '\n';
        cout << g2.size() << '\n';
        for (auto x : g2) cout << x << " ";
    }
}

