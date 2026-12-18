/**
 * Problem: Yet Another Walking Robot
 * Judge: Codeforces
 * Problem ID: 1296C
 * Link: https://codeforces.com/contest/1296/problem/C
 *
 * Algorithm: Hashing
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e5 + 5;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int test;

    cin >> test;

    while (test--) {
        int n;
        string s;

        cin >> n >> s;

        map<pair<int,int>,int> mp;
        int cur_x = 0;
        int cur_y = 0;
        int l = -1, r = -1;

        s = ' ' + s;
        mp[{0, 0}] = 0;a

        for (int i = 1; i <= n; ++i) {
            if (s[i] == 'L') cur_x--;
            if (s[i] == 'R') cur_x++;
            if (s[i] == 'D') cur_y--;
            if (s[i] == 'U') cur_y++;

            if (mp.find({cur_x, cur_y}) != mp.end()) {
                int new_l = mp[{cur_x, cur_y}] + 1;
                int new_r = i;

                if (l == -1 || new_r - new_l < r - l) {
                    l = new_l;
                    r = new_r;
                }
            }

            mp[{cur_x, cur_y}] = i;
        }

        if (l == -1)
            cout << -1 << '\n';
        else
            cout << l << " " << r << '\n';
    }
}


