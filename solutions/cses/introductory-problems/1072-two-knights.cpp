/**
 * Problem: Two Knights
 * Judge: CSES
 * Problem ID: 1072
 * Link: https://cses.fi/problemset/task/1072
 *
 * Algorithm: Math
 * Time Complexity: O(n)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 1e4 + 5;
const int R[] = {1, 1, -1, -1, 2, 2, -2, -2};
const int C[] = {2, -2, 2, -2, 1, -1, 1, -1};

int n;

/** My main idea is when n is increased by 1, new tiles (edges) contribute how many to the result of n?
 *  I know this is awkward and quite ambiguous
 *  So I suggest draw a 5x5 chess board to further understand my formula :)
 */

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> n;

    cout << 0 << '\n';

    long long result = 0;
    for (int sz = 2; sz <= n; ++sz) {
        long long newTiles = sz + sz - 1;
        long long pairsTiles = sz * sz - 1;

        result = result                          /// Previous result of n
                + newTiles * pairsTiles          /// Choose random new tile, combine with others
                - newTiles * (newTiles - 1) / 2  /// -> Ways counted twice (both knights in new tiles)
                - 6                              /// 3 new corner tiles, each has 2 invalid ways
                - 12                             /// 4 new corner-adjacent tiles, each has 3 invalid ways
                - 2 * (sz - 4) * 4               /// Other new tiles, each has 4 invalid ways
                + 2;                             /// -> Ways uncounted twice (both knights in new tiles)

        cout << result << '\n';
    }
}

