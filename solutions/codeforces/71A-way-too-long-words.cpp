/**
 * Problem: Way Too Long Words
 * Judge: Codeforces
 * Problem ID: 71A
 * Link: https://codeforces.com/contest/71/problem/A
 *
 * Algorithm: Implementation
 * Time Complexity: O(n)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e5 + 5;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int n;

    cin >> n;

    while (n--) {
        string s;

        cin >> s;

        if (s.size() <= 10)
            cout << s;
        else
            cout << s[0] << s.size() - 2 << s[s.size() - 1];

        cout << '\n';
    }
}

