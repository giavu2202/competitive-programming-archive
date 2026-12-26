/**
 * Problem: Number of Ways
 * Judge: Codeforces
 * Problem ID: 466C
 * Link: https://codeforces.com/contest/466/problem/C
 *
 * Algorithm: Prefix Sum, Math, Hashing
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 5e5 + 5;

int n;
int a[N];
int prefixSum[N];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        prefixSum[i] = prefixSum[i - 1] + a[i];
    }

    map<int,int> mp;
    for (int i = 1; i <= n - 1; ++i)
        mp[prefixSum[i]]++;

    long long result = 0;
    for (int i = 1; i <= n - 2; ++i) {
        mp[prefixSum[i]]--;
        if (2 * prefixSum[i] == prefixSum[n] - prefixSum[i])
            result += mp[2 * prefixSum[i]];
    }

    cout << result;
}

