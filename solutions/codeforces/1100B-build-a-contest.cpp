/**
 * Problem: Build a Contest
 * Judge: Codeforces
 * Problem ID: 1100B
 * Link: https://codeforces.com/contest/1100/problem/B
 *
 * Algorithm: Set (Red-Black Tree)
 * Time Complexity: O(mlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;

int n, m;
int a[N], cnt[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> a[i];

    set<pair<int,int>> s;
    for (int i = 1; i <= n; ++i)
        s.insert({cnt[i], i});

    int offset = 0;
    for (int i = 1; i <= m; ++i) {
        s.erase(s.find({cnt[a[i]], a[i]}));
        cnt[a[i]]++;
        s.insert({cnt[a[i]], a[i]});

        int num = (*s.begin()).first;

        if (num - offset == 1) {
            offset++;
            cout << 1;
        } else {
            cout << 0;
        }
    }
}

