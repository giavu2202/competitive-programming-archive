/**
 * Problem: Palindrome Reorder
 * Judge: CSES
 * Problem ID: 1755
 * Link: https://www.cses.fi/problemset/task/1755
 *
 * Algorithm: Hashing, Greedy
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e6 + 5;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int n;
    string s;

    cin >> s;

    n = s.size();
    s = "!" + s;

    map<char,int> mp;
    for (int i = 1; i <= n; ++i)
        mp[s[i]]++;

    string ans;
    int odd = 0;
    char leftOver = '!';
    for (char c = 'A'; c <= 'Z'; ++c) {
        while(mp[c] > 1) {
            ans += c;
            mp[c] -= 2;
        }

        if (mp[c]) {
            odd++;
            leftOver = c;
        }
    }

    if (((n & 1) && odd > 1) || (!(n & 1) && odd > 0)) {
        cout << "NO SOLUTION";
    } else {
        cout << ans;
        if (leftOver != '!') cout << leftOver;
        reverse(ans.begin(), ans.end());
        cout << ans;
    }
}


