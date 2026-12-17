/**
 * Problem: Approximating a Constant Range
 * Judge: Codeforces
 * Problem ID: 602B
 * Link: https://codeforces.com/contest/602/problem/B
 *
 * Algorithm: Sliding Window
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;

int n;
int a[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    multiset<int> ms;
    int l = 1;
    int r = 1;
    int result = 0;

    while (r <= n) {
        ms.insert(a[r]);

        while (ms.size()) {
            auto maxima = --ms.end();
            auto minima = ms.begin();

            if (*maxima - *minima > 1) {
                ms.erase(ms.find(a[l]));
                l++;
            } else {
                break;
            }
        }

        result = max(result, r - l + 1);
        r++;
    }

    cout << result;
}

