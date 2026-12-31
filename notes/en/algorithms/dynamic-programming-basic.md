# Basic Dynamic Programming

> **Topics:** Dynamic Programming · States · Transitions · Memoization · One-dimensional and Two-dimensional DP  
> **Vietnamese version:** [Quy Hoạch Động cơ bản](../../vi/algorithms/dynamic-programming-basic.md)

**Main contents:**
* What dynamic programming is and why it can make a solution faster.
* How to define states, derive transitions, establish base cases, and determine the order of computation.
* Two common approaches: memoized recursion and bottom-up dynamic programming.
* Some fundamental problems: Fibonacci, minimum coin change, Frog 1, and counting paths on a grid.

**Conventions:**
* The examples use C++23 and the C++ standard library.
* For each problem, we explain exactly what `dp` represents before introducing a formula or code.
* To make the explanations easier to follow, position-based problems generally use 1-based indexing unless stated otherwise.

------------------------------------------------------------------------

## 1. What Is Dynamic Programming?

### 1.1. Idea

**Dynamic Programming (DP)** is a technique for solving a problem by breaking it into smaller subproblems, storing the results we have already computed, and using those results to solve larger subproblems.

Simply put: **once we have solved a subproblem, we do not want to solve it all over again**.

Recall the recursive Fibonacci solution from [Recursion and Backtracking](recursion-and-backtracking.md):

$$
F_n =
\begin{cases}
0, & \text{if } n=0,\\
1, & \text{if } n=1,\\
F_{n-1}+F_{n-2}, & \text{if } n\ge 2.
\end{cases}
$$

To calculate $F_5$, we need $F_4$ and $F_3$. However, while calculating $F_4$, we have to calculate $F_3$ once again.

Part of the recursive call tree looks like this:

```mermaid
flowchart TD
    A["F(5)"] --> B["F(4)"]
    A --> C["F(3)"]
    B --> D["F(3)"]
    B --> E["F(2)"]
    C --> F["F(2)"]
    C --> G["F(1)"]
    D --> H["F(2)"]
    D --> I["F(1)"]
```

Notice that the same values, such as $F_3$ and $F_2$, appear in several branches. As $n$ grows, the number of repeated calls increases rapidly.

**The idea behind DP:** Instead of recalculating $F_3$ every time we need it, we compute it once, store the result in `dp[3]`, and reuse it later.

### 1.2. When Should We Consider DP?

Dynamic programming is often suitable when a problem has the following properties:

* **Overlapping subproblems:** Different approaches or branches repeatedly need the results of the same smaller subproblems.
* **Larger results can be built from smaller ones:** For example, the result at position `i` can be calculated using results from earlier positions.
* **States contain enough information:** Once we know the result and the information represented by a state, we can continue solving the problem without remembering the entire sequence of earlier decisions.

For minimization and maximization problems, we often also rely on the principle that an optimal solution can be constructed from optimal solutions to suitable subproblems.

**Note:** Not every problem requires DP, and not every DP algorithm runs in polynomial time. Its performance depends on **the number of states** and **the number of transitions** we examine.

### 1.3. How Is DP Different from Recursion?

Recursion is a way for a function to call itself. Dynamic programming is a way of organizing subproblem computations and storing their results.

Therefore:

* A recursive function is **not necessarily** a dynamic programming solution.
* Dynamic programming **can use recursion**, but it can also be implemented entirely with loops.
* The important part of DP is not naming an array `dp`, but **avoiding unnecessary recomputation of states whose results are already known**.

------------------------------------------------------------------------

## 2. Components of a Dynamic Programming Solution

Before writing code, we should be able to answer the following five questions.

### 2.1. State

A **state** represents a subproblem whose result we want to store.

For example:

* `dp[i]` is the `i`-th Fibonacci number.
* `dp[x]` is the minimum number of coins needed to make a total of `x`.
* `dp[i]` is the minimum cost of reaching stone `i`.
* `dp[i][j]` is the number of ways to reach cell `(i, j)` on a grid.

The most important thing is to explain **exactly what one entry of `dp` represents**. If the state definition is vague, it becomes very easy to write an incorrect transition.

### 2.2. Transition / Recurrence

After defining the state, we look for a relationship between the current state and smaller states.

For example, for Fibonacci:

$$
\boxed{dp[i]=dp[i-1]+dp[i-2]\quad(i\ge2)}
$$

This means that before calculating `dp[i]`, we need to know `dp[i - 1]` and `dp[i - 2]`.

For optimization problems, transitions often use `min()` or `max()`. For counting problems, we often add up the numbers of ways from states that can lead to the current state.

### 2.3. Base Case

Base cases are states whose results we already know without deriving them from other states.

For Fibonacci:

$$
\boxed{dp[0]=0,\qquad dp[1]=1}
$$

If we initialize them incorrectly, all subsequent results may also be wrong.

For minimization problems, we sometimes need a very large value, usually called `INF`, to represent a state that is **not yet reachable**. We should not confuse this value with an actual answer.

### 2.4. Computation Order and Final Answer

We should only calculate a state after the states it depends on have already been computed.

For example, if `dp[i]` depends on `dp[i - 1]` and `dp[i - 2]`, we can compute the values in order from `0` to `n`.

Finally, we must identify **where the answer is stored**:

* Some problems simply return `dp[n]`.
* Others require finding `min(dp[i])` or `max(dp[i])` over several states.
* Some require tracing back the decisions to reconstruct an actual solution.

### 2.5. Steps for Building a DP Solution

When facing a DP problem, try following these steps:

1. **Define the state:** What does `dp[...]` mean?
2. **Find the transition:** Which states can lead to the current state?
3. **Initialize:** Which states have known results? Are any states unreachable?
4. **Choose the computation order:** Should we use memoized recursion or loops? Which states must be computed first?
5. **Find the answer and analyze complexity:** What value should be returned, and how many states and transitions are involved?

------------------------------------------------------------------------

## 3. Example 1 — Fibonacci: From Recursion to Dynamic Programming

### 3.1. Problem

Given a non-negative integer `n`, calculate the `n`-th Fibonacci number.

We already know the recurrence:

$$
F_n=F_{n-1}+F_{n-2}\quad(n\ge2)
$$

with the base cases $F_0=0$ and $F_1=1$.

A direct recursive implementation repeatedly calculates the same states. Its running time can be bounded above by $O(2^n)$.

We will improve it using two common DP approaches.

### 3.2. Approach 1 — Top-down / Memoization

We still use recursion, but every time we finish calculating `F(i)`, we store the result in `memo[i]`.

When the function is called again with the same value of `i`, we can immediately return the stored result instead of repeating the recursive calls.

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 1e2 + 5;

int n;
long long memo[N];

long long fibonacci(int n) {
    if (n <= 1) return n;
    
    if (memo[n] != -1) {
        return memo[n]; // This state has already been computed
    }
    
    return memo[n] = fibonacci(n - 1) + fibonacci(n - 2);
}

int main() {
    cin >> n;
    
    memset(memo, -1, sizeof memo);
    
    cout << fibonacci(n) << '\n';
    
    return 0;
}
```

Here, `-1` marks an uncomputed state because Fibonacci numbers are always non-negative. If a valid answer could be `-1`, we would need a different way to mark computed states, such as a `visited[]` array.

**Complexity:**

* Time: $O(n)$, because each state requiring a transition is computed only once, while base cases can be returned immediately.
* Auxiliary space: $O(n)$ for the memoization array and the recursive call stack.

### 3.3. Approach 2 — Bottom-up / Tabulation

Instead of starting from `F(n)` and recursively working backward toward smaller states, we calculate `dp[0]`, `dp[1]`, `dp[2]`, ... until `dp[n]`.

The resulting table for `n = 6` is:

| `i` | `dp[i]` |
|---:|---:|
| 0 | 0 |
| 1 | 1 |
| 2 | 1 |
| 3 | 2 |
| 4 | 3 |
| 5 | 5 |
| 6 | 8 |

Implementation (assuming $0\le n\le92$):

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 1e2 + 5;

int n;
long long dp[N];

int main() {
    cin >> n;
    
    dp[1] = 1;
    
    for (int i = 2; i <= n; ++i) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }
    
    cout << dp[n] << '\n';
    
    return 0;
}
```

**Complexity:**

* Time: $O(n)$.
* Auxiliary space: $O(n)$ for the `dp` array.

### 3.4. Space Optimization

Looking at the recurrence, we can see that calculating `dp[i]` only requires the two values `dp[i - 1]` and `dp[i - 2]`.

Therefore, we do not necessarily need to store the entire array. We only need two variables holding the most recent results:

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 1e2 + 5;

int n;

int main() {
    cin >> n;
    
    long long prev2 = 0, prev1 = 1;
    
    if (n == 0) {
        cout << 0 << '\n';
        return 0;
    }
    
    for (int i = 2; i <= n; ++i) {
        long long current = prev1 + prev2;
        prev2 = prev1;
        prev1 = current;
    }
    
    cout << prev1 << '\n';
    
    return 0;
}
```

The time complexity remains $O(n)$, but the auxiliary space is reduced to $O(1)$.

**Note:** The `long long` type can represent Fibonacci numbers exactly only up to $F_{92}$. If a problem allows a very large `n`, we need to consider modular arithmetic or an appropriate representation for large integers.

------------------------------------------------------------------------

## 4. Example 2 — Minimum Coin Change

### 4.1. Problem

Given `n` coin denominations with positive integer values $c_1,c_2,\ldots,c_n$ and a target sum `S`.

We may use **an unlimited number of coins of each denomination**. Find the minimum number of coins needed to make exactly `S`. If it is impossible, return `-1`.

For example, with denominations `1, 3, 5` and `S = 11`, we can choose:

$$
11=5+5+1
$$

So we need at least `3` coins.

### 4.2. Defining the State

Let:

$$
\boxed{dp[x]=\text{the minimum number of coins needed to make a sum of }x}
$$

where $0\le x\le S$.

The base case is:

$$
\boxed{dp[0]=0}
$$

We do not need any coins to make a sum of zero.

Initially, for positive sums that we do not yet know how to form, we set `dp[x] = INF`.

### 4.3. Deriving the Transition

Suppose the last coin we choose has denomination `c`.

Before taking this coin, we must be able to form the sum `x - c`. If we can form that sum using `dp[x - c]` coins, we need exactly one more coin to form `x`:

$$
dp[x-c]+1
$$

We try every denomination $c\le x$ and choose the option using the fewest coins:

$$
\boxed{dp[x]=\min_{c\in C,\ c\le x}\big(dp[x-c]+1\big)}
$$

This transition only considers **reachable** states `dp[x - c]`. If no option is possible, `dp[x]` remains `INF`.

For denominations `1, 3, 5`, the resulting table is:

| Sum `x` | `dp[x]` | One optimal choice of coins |
|---:|---:|---|
| 0 | 0 | No coins |
| 1 | 1 | `1` |
| 2 | 2 | `1 + 1` |
| 3 | 1 | `3` |
| 4 | 2 | `3 + 1` |
| 5 | 1 | `5` |
| 6 | 2 | `3 + 3` |
| 7 | 3 | `5 + 1 + 1` |
| 8 | 2 | `5 + 3` |
| 9 | 3 | `3 + 3 + 3` |
| 10 | 2 | `5 + 5` |
| 11 | 3 | `5 + 5 + 1` |

### 4.4. Implementation (Bottom-up)

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 1e4 + 5;
const int INF = INT_MAX;

int n, S;
int coins[N], dp[N];

int main() {
    cin >> n >> S;
	for (int i = 1; i <= n; ++i) {
		cin >> coins[i];
	}
	
	fill(dp, dp + S + 1, INF);
	dp[0] = 0;
    
    for (int x = 1; x <= S; ++x) {
        for (int i = 1; i <= n; ++i) {
	        int c = coins[i];
            if (c > x || dp[x - c] == INF) continue;
            dp[x] = min(dp[x], dp[x - c] + 1);
        }
    }

    cout << (dp[S] == INF ? -1 : dp[S]) << '\n';
    
    return 0;
}
```

**Complexity:**

With `n` denominations and a target sum of `S`:

* Time: $O(n\cdot S)$.
* Auxiliary space: $O(S)$.

If there is no coin with denomination `1`, some sums may be impossible to form. For example, with denominations `4, 6`, we cannot make a sum of `5`, so the answer must be `-1`.

### 4.5. Why Doesn't Greedy Always Work?

You might think that repeatedly choosing the largest coin not exceeding the remaining amount will always use the fewest coins.

However, with denominations `1, 3, 4` and `S = 6`:

* **Greedy:** Choose `4 + 1 + 1`, using `3` coins.
* **Optimal:** Choose `3 + 3`, using only `2` coins.

Dynamic programming explores the necessary possibilities through stored states, so it does not depend on a choice that merely looks best at the current step.

------------------------------------------------------------------------

## 5. Example 3 — Frog 1

### 5.1. Problem

There are `n` stones numbered from `1` to `n`. Stone `i` has height `h[i]`.

A frog starts on the first stone. At each step, it can jump to the next stone or skip one stone and land two positions ahead.

If it jumps from stone `i` to stone `j`, the cost is:

$$
|h[i]-h[j]|
$$

Find the minimum total cost required for the frog to reach stone `n`.

### 5.2. State and Transition

Let:

$$
\boxed{dp[i]=\text{the minimum cost of reaching stone }i}
$$

Since the frog starts on the first stone:

$$
\boxed{dp[1]=0}
$$

To reach stone `i`, the final jump can only come from:

* Stone `i - 1`, with a jump cost of $|h[i]-h[i-1]|$.
* Stone `i - 2`, with a jump cost of $|h[i]-h[i-2]|$, if $i\ge3$.

For `i = 2`, the frog can only jump from the first stone:

$$
dp[2]=dp[1]+|h[2]-h[1]|.
$$

For $i\ge3$, we choose the option with the smaller total cost:

$$
\boxed{dp[i]=\min\left(
    dp[i-1]+|h[i]-h[i-1]|,
    \ dp[i-2]+|h[i]-h[i-2]|
\right)}
$$

### 5.3. Example

Consider four stones with heights:

```text
10 30 40 20
```

We calculate the values one by one:

| Stone `i` | Height `h[i]` | `dp[i]` |
|---:|---:|---:|
| 1 | 10 | 0 |
| 2 | 30 | 20 |
| 3 | 40 | 30 |
| 4 | 20 | 30 |

One minimum-cost path is:

$$
1\rightarrow2\rightarrow4
$$

with total cost:

$$
|10-30|+|30-20|=20+10=30.
$$

### 5.4. Implementation

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 2e5 + 5;
const long long INF = LLONG_MAX;

int n;
long long h[N], dp[N];

int main() {
    cin >> n;
    
    for (int i = 1; i <= n; ++i) {
	    cin >> h[i];
	    dp[i] = INF;
    }
	
    dp[1] = 0;
    
    for (int i = 2; i <= n; ++i) {
        dp[i] = dp[i - 1] + abs(h[i] - h[i - 1]);
        
        if (i >= 3) {
            dp[i] = min(dp[i], dp[i - 2] + abs(h[i] - h[i - 2]));
        }
    }
    
    cout << dp[n] << '\n';
    
    return 0;
}
```

**Complexity:**

* Time: $O(n)$, because we consider at most two possible incoming jumps for each stone.
* Auxiliary space: $O(n)$ for the `dp` and height arrays.

This example also shows that we do not need to know exactly which stones the frog visited in order to calculate the minimum cost of reaching the current stone. We only need to store the minimum cost for each position.

------------------------------------------------------------------------

## 6. Example 4 — Two-dimensional DP: Counting Paths on a Grid

### 6.1. Problem

Given a grid with `n` rows and `m` columns:

* `.` represents an empty cell that we can pass through.
* `#` represents a blocked cell that we cannot enter.

We start at the top-left cell `(1, 1)` and want to reach the bottom-right cell `(n, m)`. At each step, we may only move **right** or **down**.

Count the number of valid paths. Since the answer may be very large, return it modulo $10^9+7$.

### 6.2. Defining the State

Let:

$$
\boxed{dp[i][j]=\text{the number of paths from }(1,1)\text{ to }(i,j)}
$$

If cell `(i, j)` is blocked, we cannot reach it, so:

$$
dp[i][j]=0.
$$

If the starting cell is empty, we have:

$$
\boxed{dp[1][1]=1}
$$

We count one way of staying at the starting cell without taking any steps.

### 6.3. Transition

To reach an empty cell `(i, j)`, the final step can only come from:

* The cell above `(i - 1, j)`.
* The cell to the left `(i, j - 1)`.

```mermaid
flowchart TD
    A["Cell above: dp[i-1][j]"] --> C["Current cell: dp[i][j]"]
    B["Cell to the left: dp[i][j-1]"] --> C
```

Since these two groups of paths do not overlap, the number of ways to reach the current cell is their sum:

$$
\boxed{dp[i][j]=(dp[i-1][j]+dp[i][j-1])\bmod(10^9+7)}
$$

This formula only applies to **empty cells other than the starting cell**. Positions outside the grid are treated as having `0` paths.

### 6.4. Example

Consider a `3 × 3` grid:

```text
...
.#.
...
```

The middle cell is blocked. If we write the number of ways to reach each cell, we get:

```text
1 1 1
1 # 1
1 1 2
```

Therefore, there are exactly `2` valid paths from `(1, 1)` to `(3, 3)`.

### 6.5. Implementation

```cpp
#include <bits/stdc++.h>

using namespace std;

const int MOD = 1e9 + 7;

int n, m;

int main() {
    cin >> n >> m;

    vector<string> grid(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> grid[i];
        grid[i] = " " + grid[i];
    }
    
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (grid[i][j] == '#') continue;

            if (i == 1 && j == 1) {
                dp[i][j] = 1;
            } else {
                dp[i][j] = (dp[i - 1][j] + dp[i][j - 1]) % MOD;
            }
        }
    }

    cout << dp[n][m] << '\n';
    
    return 0;
}
```

**Complexity:**

For a grid with `n` rows and `m` columns:

* Time: $O(n\cdot m)$.
* Auxiliary space: $O(n\cdot m)$ for the `dp` table and input data.

------------------------------------------------------------------------

## 7. Summary and Important Notes

### 7.1. Two Ways to Implement DP

| Criterion | Top-down (Memoization) | Bottom-up (Tabulation) |
|---|---|---|
| Computation | Start from the target state and recursively visit its dependencies. | Calculate smaller states first, then build larger states. |
| Tools | Recursion, memoization arrays, or other structures for storing states. | Loops and `dp` arrays. |
| Advantages | Closely follows the recursive recurrence and may calculate only the states actually needed. | Usually makes the computation order easier to control and avoids excessively deep recursion. |
| Caution | May cause a stack overflow if the recursion depth becomes too large. | Requires the correct order so that no state uses a result that has not yet been computed. |

Both approaches can be valid dynamic programming solutions. We choose the one that best fits the problem and is easier to implement correctly.

### 7.2. Common Types of DP States

| Problem type | Typical meaning of a state | Common transition |
|---|---|---|
| Counting | Number of ways to reach or construct the current state. | Add the numbers of ways. |
| Minimization | Minimum cost or number of steps. | Apply `min()` over valid choices. |
| Maximization | Maximum score or value. | Apply `max()` over valid choices. |
| Two-dimensional DP | A result depending on two parameters, such as row and column indices. | Combine neighboring or previously computed states. |

**Note:** One-dimensional and two-dimensional DP are distinguished by the number of parameters needed to describe a state, not by whether the code contains one loop or two.

### 7.3. Common Mistakes

* **Not defining `dp` clearly:** Writing a recurrence without understanding what each state represents.
* **Incorrect initialization:** Forgetting base cases or assigning `0` to a state that is actually unreachable.
* **Wrong computation order:** Using `dp[j]` before it contains the correct result.
* **Forgetting to check unreachable states:** For example, adding `1` to `INF` without checking first.
* **Indexing mistakes:** Mixing 0-based and 1-based arrays.
* **Integer overflow:** Counts or costs may exceed the range of the chosen data type; when a problem requires a modulus, apply it correctly.
* **Excessive recursion depth:** Top-down DP still uses the call stack and may cause a stack overflow.
* **Incorrect complexity estimates:** Count not only the number of `dp` entries, but also the choices examined when calculating each entry.

### 7.4. Key Takeaways

The central idea of DP is **building larger solutions from smaller subproblems whose results are already known, while avoiding unnecessary recomputation**.

When you cannot see a solution yet, start by asking:

**"If I already knew the answers to some smaller subproblems, could I use them to calculate the answer to the current one?"**

Then try to define `dp`, derive the transition, and identify the base cases. This is often the hardest step, but also the most important skill to develop when learning dynamic programming.

------------------------------------------------------------------------

## 8. Practice Problems

1. [Frog 1 - AtCoder Educational DP A](https://atcoder.jp/contests/dp/tasks/dp_a)

2. [Frog 2 - AtCoder Educational DP B](https://atcoder.jp/contests/dp/tasks/dp_b)

3. [Minimizing Coins - CSES 1634](https://cses.fi/problemset/task/1634/)

4. [Dice Combinations - CSES 1633](https://cses.fi/problemset/task/1633/)

5. [Removing Digits - CSES 1637](https://cses.fi/problemset/task/1637/)

6. [Vacation - AtCoder Educational DP C](https://atcoder.jp/contests/dp/tasks/dp_c)

7. [Grid 1 - AtCoder Educational DP H](https://atcoder.jp/contests/dp/tasks/dp_h)

8. [Grid Paths I - CSES 1638](https://cses.fi/problemset/task/1638/)

9. [Knapsack 1 - AtCoder Educational DP D](https://atcoder.jp/contests/dp/tasks/dp_d)

10. [Coin Combinations I - CSES 1635](https://www.cses.fi/problemset/task/1635)

11. [Coin Combinations II - CSES 1636](https://www.cses.fi/problemset/task/1636)

12. [Book Shop - CSES 1158](https://www.cses.fi/problemset/task/1158)

13. [Array Description - CSES 1746](https://www.cses.fi/problemset/task/1746)

14. [Edit Distance - CSES 1639](https://www.cses.fi/problemset/task/1639)
