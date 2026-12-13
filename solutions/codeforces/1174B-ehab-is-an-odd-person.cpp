/**
 * Problem: Ehab Is an Odd Person
 * Judge: Codeforces
 * Problem ID: 1174B
 * Link: https://codeforces.com/contest/1174/problem/B
 *
 * Algorithm: Sorting
 * Time Complexity: O(nlogn)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e5 + 5;

int n;
int a[N];
bool odd, even;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];

        if (a[i] % 2 == 1)
            odd = true;
        else
            even = true;
    }

    if (odd && even)
        sort(a + 1, a + 1 + n);

    for (int i = 1; i <= n; ++i)
        cout << a[i] << " ";
}

