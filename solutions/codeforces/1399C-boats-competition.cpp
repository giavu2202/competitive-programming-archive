/**
 * Problem: Boats Competition
 * Judge: Codeforces
 * Problem ID: 1399C
 * Link: https://codeforces.com/contest/1399/problem/C
 *
 * Algorithm: Brute Force, Greedy
 * Time Complexity: O(tn^2logn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 5e1 + 5;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int test;

    cin >> test;

    while (test--) {
        int n;
        int w[N];

        cin >> n;
        for (int i = 1; i <= n; ++i)
            cin >> w[i];

        sort(w + 1, w + 1 + n);

        int result = 0;
        for (int s = 2; s <= 100; ++s) {
            multiset<int> ms;

            for (int i = 1; i <= n; ++i)
                ms.insert(w[i]);

            int pairs = 0;

            for (int i = 1; i <= n; ++i) {
                if (ms.empty())
                    break;

                if (ms.find(w[i]) == ms.end())
                    continue;

                ms.erase(ms.find(w[i]));

                if (ms.find(s - w[i]) != ms.end()) {
                    ms.erase(ms.find(s - w[i]));
                    pairs++;
                }
            }

            result = max(result, pairs);
        }

        cout << result << '\n';
    }
}


