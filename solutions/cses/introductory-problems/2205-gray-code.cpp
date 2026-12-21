/**
 * Problem: Gray Code
 * Judge: CSES
 * Problem ID: 2205
 * Link: https://cses.fi/problemset/task/2205
 *
 * Algorithm: Brute Force, Adhoc
 * Time Complexity: O(n*2^n)
 * Auxiliary Space: O(2^n)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 2e1 + 5;

int n;
vector<string> grayCode;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;

    grayCode.push_back("0");
    grayCode.push_back("1");

    int k = 1;

    while (k < n) {
        vector<string> newGrayCode;

        for (int i = 0; i <= (1 << k) - 1; ++i)
            newGrayCode.push_back("0" + grayCode[i]);

        for (int i = (1 << k) - 1; i >= 0; --i)
            newGrayCode.push_back("1" + grayCode[i]);

        grayCode = newGrayCode;
        k++;
    }

    for (auto x : grayCode)
        cout << x << '\n';
}

