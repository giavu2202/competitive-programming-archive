/**
 * Problem: Hacking the random number generator
 * Judge: SPOJ
 * Problem ID: HACKRNDM
 * Link: https://www.spoj.com/problems/HACKRNDM/
 *
 * Algorithm: Hashing
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;

int n, k;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n >> k;

    map<int,int> mp;
    long long result = 0;

    for (int i = 1; i <= n; ++i) {
        int a;

        cin >> a;

        result += mp[a - k];
        result += mp[a + k];

        mp[a]++;
    }

    cout << result;
}

