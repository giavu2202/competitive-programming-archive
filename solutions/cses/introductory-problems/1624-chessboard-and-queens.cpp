/**
 * Problem: Chessboard and Queens
 * Judge: CSES
 * Problem ID: 1624
 * Link: https://cses.fi/problemset/task/1624
 *
 * Algorithm: Brute Force, Branch-and-Bound
 * Time Complexity: O(1)
 * Auxiliary Space: O(1)
 */

#include <bits/stdc++.h>

using namespace std;

#define int128 __int128

const int N = 8e0 + 5;

char board[N][N];
int underAttacked[N][N];
int answer = 0;

void dfs(int col) {
    if (col > 8) {
        answer++;
        return;
    }

    for (int row = 1; row <= 8; ++row) {
        if (board[row][col] == '*' || underAttacked[row][col])
            continue;

        int attackRow;
        int attackCol;

        /// Up
        for (attackRow = row - 1, attackCol = col; attackRow >= 1; --attackRow)
            underAttacked[attackRow][attackCol]++;

        /// Down
        for (attackRow = row + 1, attackCol = col; attackRow <= 8; ++attackRow)
            underAttacked[attackRow][attackCol]++;

        /// Horizontal right
        for (attackRow = row, attackCol = col + 1; attackCol <= 8; ++attackCol)
            underAttacked[attackRow][attackCol]++;

        /// Diagonal up right
        for (attackRow = row - 1, attackCol = col + 1; attackRow >= 1 && attackCol <= 8; --attackRow, ++attackCol)
            underAttacked[attackRow][attackCol]++;

        /// Diagonal down right
        for (attackRow = row + 1, attackCol = col + 1; attackRow <= 8 && attackCol <= 8; ++attackRow, ++attackCol)
            underAttacked[attackRow][attackCol]++;

        dfs(col + 1);

        for (attackRow = row - 1, attackCol = col; attackRow >= 1; --attackRow)
            underAttacked[attackRow][attackCol]--;

        for (attackRow = row + 1, attackCol = col; attackRow <= 8; ++attackRow)
            underAttacked[attackRow][attackCol]--;

        for (attackRow = row, attackCol = col + 1; attackCol <= 8; ++attackCol)
            underAttacked[attackRow][attackCol]--;

        for (attackRow = row - 1, attackCol = col + 1; attackRow >= 1 && attackCol <= 8; --attackRow, ++attackCol)
            underAttacked[attackRow][attackCol]--;

        for (attackRow = row + 1, attackCol = col + 1; attackRow <= 8 && attackCol <= 8; ++attackRow, ++attackCol)
            underAttacked[attackRow][attackCol]--;
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    for (int i = 1; i <= 8; ++i)
        for (int j = 1; j <= 8; ++j)
            cin >> board[i][j];

    dfs(1);

    cout << answer;
}

