/**
 * Problem: Bear and Big Brother
 * Judge: Codeforces
 * Problem ID: 791A
 * Link: https://codeforces.com/contest/791/problem/A
 *
 * Algorithm: Implementation
 * Time Complexity: O(log(b/a))
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e1 + 5;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int a;
    int b;

    cin >> a >> b;

    int ans = 0;

    while (a <= b) {
        ++ans;
        a *= 3;
        b *= 2;
    }

    cout << ans;
}

