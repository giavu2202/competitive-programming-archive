/*
 * Problem: Repetitions
 * Judge: CSES
 * Problem ID: 1069
 * Link: https://cses.fi/problemset/task/1069
 *
 * Algorithm: Implementation
 * Time Complexity: O(n)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e5 + 5;

int n;
string s;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int n;

    cin >> s;

    n = s.size();
    s = " " + s;

    int ans = 1;
    for (int i = 1; i <= n; ++i) {
        int j = i, cnt = 0;

        while (j <= n && s[j] == s[i]) {
            cnt++;
            j++;
        }

        i = j - 1;
        ans = max(ans, cnt);
    }

    cout << ans;

}


