/**
 * Problem: Powers of Two
 * Judge: Codeforces
 * Problem ID: 702B
 * Link: https://codeforces.com/contest/702/problem/B
 *
 * Algorithm: Brute Force, Hashing, Math
 * Time Complexity: O(nlog(max(a)))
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

    map<int,int> mp;
    long long result = 0;

    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j <= 32; ++j) {
            int sum = (1 << j);
            result += mp[sum - a[i]];
        }
        mp[a[i]]++;
    }

    cout << result;
}

