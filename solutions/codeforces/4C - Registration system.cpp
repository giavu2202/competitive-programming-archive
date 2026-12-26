/**
 * Problem: Registration system
 * Judge: Codeforces
 * Problem ID: 4C
 * Link: https://codeforces.com/contest/4/problem/C
 *
 * Algorithm: Hashing
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;

int n;
map<string,int> mp;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;

    while (n--) {
        string name;

        cin >> name;

        if (mp[name] == 0)
            cout << "OK" << '\n';
        else
            cout << name << mp[name] << '\n';

        mp[name]++;
    }
}

