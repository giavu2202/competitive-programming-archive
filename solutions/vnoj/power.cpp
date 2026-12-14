/**
 * Problem: Lũy thừa

 * Judge: VNOJ
 * Problem ID: power
 * Link: https://oj.vnoi.info/problem/power
 *
 * Algorithm: Binary Search, Math, Brute Force
 * Time Complexity: O(logn)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e4 + 5;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int test;

    cin >> test;

    for (int testCase = 1; testCase <= test; ++ testCase) {
        long long leftLimit;
        long long rightLimit;

        cin >> leftLimit >> rightLimit;

        long long answer = 1;

        for (int k = 40; k >= 1; --k) {
            long long l = 1;
            long long r = rightLimit;

            while (l <= r) {
                long long mid = (l + r) / 2;

                long long x = mid;
                long long xPowk = 1;
                bool exceed = false;

                for (int i = 1; i <= k; ++i) {
                    if (xPowk > rightLimit / x) {
                        exceed = true;
                        break;
                    }
                    xPowk *= x;
                }

                if (exceed) {
                    r = x - 1;
                } else if (xPowk < leftLimit) {
                    l = x + 1;
                } else {
                    answer = k;
                    break;
                }
            }

            if (answer != 1)
                break;
        }

        cout << "Case #" << testCase << ": " << answer << '\n';
    }
}

