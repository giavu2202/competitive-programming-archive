/**
 * Problem: Good Subarrays
 * Judge: Codeforces
 * Problem ID: 1398C
 * Link: https://codeforces.com/contest/1398/problem/C
 *
 * Algorithm: Math, Hashing
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int test;

    cin >> test;

    while (test--) {
        int n;
        string a;

        cin >> n >> a;

        map<long long, long long> cnt;
        long long sum = 0;

        cnt[0] = 1;
        for (int i = 1; i <= n; ++i) {
            sum += (a[i - 1] - '0');
            cnt[sum - i]++;
        }

        long long ans = 0;

        for (auto x : cnt)
            ans += x.second * (x.second - 1) / 2;

        cout << ans << '\n';
    }
}

