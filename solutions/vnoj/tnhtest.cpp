/**
 * Problem: Kiểm tra siêu máy tính

 * Judge: VNOJ
 * Problem ID: tnhtest
 * Link: https://oj.vnoi.info/problem/tnhtest
 *
 * Algorithm: Math
 * Time Complexity: O(|a| + |b|)
 * Auxiliary Space: O(|a| + |b|)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e6 + 5;

string a, b;
int c;

long long power(long long n, long long k) {
    long long result = 1;

    while (k) {
        if (k & 1)
            result = result * n % c;
        n = n * n % c;
        k >>= 1;
    }

    return result;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> a >> b >> c;

    long long base = 0;

    for (int i = 0; i <= a.size() - 1; ++i) {
        base *= 10;
        base %= c;
        base += a[i] - '0';
        base %= c;
    }

    long long ans = 1;

    for (int i = b.size() - 1; i >= 0; --i) {
        ans *= power(base, b[i] - '0');
        ans %= c;
        base = power(base, 10);
    }

    cout << ans;
}

