/**
 * Problem: Apple Division
 * Judge: CSES
 * Problem ID: 1623
 * Link: https://cses.fi/problemset/task/1623
 *
 * Algorithm: Brute Force
 * Time Complexity: O(2^n)
 * Auxiliary Space: O(n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e1 + 5;

int n;
int p[N];

long long result = LLONG_MAX;
string binStr;

void process() {
    long long g1 = 0;
    long long g2 = 0;

    for (int i = 1; i <= n; ++i) {
        if (binStr[i - 1] == '0')
            g1 += p[i];
        else
            g2 += p[i];
    }

    result = min(result, abs(g1 - g2));
}

void gen(int pos) {
    if (pos > n) {
        process();
        return;
    }

    for (char i = '0'; i <= '1'; ++i) {
        binStr.push_back(i);
        gen(pos + 1);
        binStr.pop_back();
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];

    gen(1);

    cout << result;
}

