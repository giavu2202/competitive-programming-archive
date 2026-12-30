# Recursion and Backtracking

> **Topics:** Recursion · Backtracking · Brute Force · Configuration Generation  
> **Vietnamese version:** [Đệ quy và Quay lui](../../vi/algorithms/recursion-and-backtracking.md)

**Main contents:**
* Recursion: solving a problem by calling the same problem in a smaller form.
* Backtracking: trying different choices, moving forward, and returning to try other choices.

**Conventions:**
* For clarity, we will use small values of `n` in examples and print all generated results.

------------------------------------------------------------------------

## 1. Recursion

### 1.1. Idea

An object is called **recursive** if it can be defined in terms of itself, or in terms of another object of the **same form** but simpler.

Some familiar examples:

* **Factorial:** $n!=n\cdot(n-1)!$ for $n\ge 1$.
* **Greatest common divisor:** $\gcd(a,b)=\gcd(b,a\bmod b)$ for $b\ne0$.
* **Fibonacci:** $F_n=F_{n-1}+F_{n-2}$ for $n\ge2$.

In programming, a **recursive function** is a function that can call itself. The important point is that each call should move the problem closer to a case that can be solved directly.

### 1.2. Two components of a recursive solution

A recursive solution usually has two parts:

1. **Base case / anchor case:** A case that can be answered immediately without making another recursive call. It is the stopping point of the recursive process.
2. **Recursive case:** The part that reduces the current problem to one or more smaller subproblems, then calls the function again to solve them.

For example, the factorial function is defined as:

$$
n!=
\begin{cases}
1, & \text{if }n=0,\\
n\cdot(n-1)!, & \text{if }n>0.
\end{cases}
$$

Here:

* `n == 0` is the **base case**.
* `factorial(n - 1)` is the **recursive call**.

### 1.3. The call stack and how recursion ends

Whenever a function is called, the program needs to store information about that call, such as its parameters and where execution should continue after the called function finishes. This information is managed by the **call stack**.

For `factorial(4)`, the function calls are stacked on top of one another:

1. `factorial(4)` calls `factorial(3)` and waits for its result.
2. `factorial(3)` calls `factorial(2)` and waits for its result.
3. This continues until `factorial(0)` is reached.
4. `factorial(0)` returns `1`.
5. The previous calls then receive their results one by one and finish.

This is why we often describe recursion as having two directions:

- **Going down:** creating smaller recursive calls.
- **Returning back up:** once the base case is reached, the calls finish one by one and return their results to the previous calls.

### 1.4. Example 1 — Factorial

The factorial of a non-negative integer $n$ is defined as:

$$
n!=1\cdot2\cdot\ldots\cdot n,\qquad 0!=1.
$$

First, the program **calls down** until it reaches `factorial(0)`. Then, the calls **return their results back up** one by one:

| Function call   | Expression inside the function | Returned result |
| --------------- | ------------------------------- | --------------- |
| `factorial(0)`  | `1`                             | `1`             |
| `factorial(1)`  | `1 × factorial(0)`              | `1 × 1 = 1`     |
| `factorial(2)`  | `2 × factorial(1)`              | `2 × 1 = 2`     |
| `factorial(3)`  | `3 × factorial(2)`              | `3 × 2 = 6`     |
| `factorial(4)`  | `4 × factorial(3)`              | `4 × 6 = 24`    |

![Illustration of recursive function calls](../../assets/recursion-stack-call.jpg)

Implementation:

```cpp
long long factorial(long long n) {
    if (n == 0) {
        return 1; // Base case
    }

    return n * factorial(n - 1); // Recursive case
}
```

### 1.5. Example 2 — Greatest Common Divisor (GCD)

From the Euclidean algorithm, we have:

$$
\gcd(a,b)=
\begin{cases}
a, & \text{if } b=0,\\
\gcd(b,a\bmod b), & \text{if } b\ne0.
\end{cases}
$$

Implementation for non-negative $a,b$ that are not both zero:

```cpp
long long gcdRecursive(long long a, long long b) {
    if (b == 0) {
        return a; // Base case
    }

    return gcdRecursive(b, a % b); // Recursive case
}
```

### 1.6. Example 3 — Fibonacci Sequence

The Fibonacci sequence is defined as follows:

$$
F_n=
\begin{cases}
0, & \text{if }n=0,\\
1, & \text{if }n=1,\\
F_{n-1}+F_{n-2}, & \text{if }n>1.
\end{cases}
$$

For `fibonacci(4)`, the call tree looks like this:

```mermaid
flowchart TD
    A["fib(4)"] --> B["fib(3)"]
    A --> C["fib(2)"]
    B --> D["fib(2)"]
    B --> E["fib(1)"]
    D --> F["fib(1)"]
    D --> G["fib(0)"]
    C --> H["fib(1)"]
    C --> I["fib(0)"]
```

Direct recursive implementation:

```cpp
long long fibonacci(int n) {
    if (n == 0) {
        return 0; // Base case
    }

    if (n == 1) {
        return 1; // Base case
    }

    return fibonacci(n - 1) + fibonacci(n - 2); // Recursive case
}
```

### 1.7. Complexity and some notes

The complexity of a recursive solution depends on the number of calls it creates and the amount of work done in each call. For the GCD function, the formula below assumes $a,b>0$; if either number is zero, the algorithm finishes in one step.

| Example                         |      Time Complexity | Auxiliary Space from Recursion |
| ------------------------------- | -------------------: | -----------------------------: |
| `factorial(n)`                  |               $O(n)$ |                         $O(n)$ |
| `gcdRecursive(a, b)`            | $O(\log(\min(a,b)))$ |           $O(\log(\min(a,b)))$ |
| Direct recursive `fibonacci(n)` |             $O(2^n)$ |                         $O(n)$ |

Some common mistakes when writing recursive functions:

- Forgetting the base case, so the function has no stopping condition.
- Writing a recursive case that does not make the problem smaller or move it closer to the stopping condition.
- Forgetting to `return` the result of a recursive call.
- Making calls that are too deep, which can cause a stack overflow.
- Overlooking repeated calls, as in the Fibonacci example, which can make the program very slow.

------------------------------------------------------------------------

## 2. Backtracking

### 2.1. Idea

**Backtracking** is a method for building a solution step by step by trying the possible choices at each position.

For each choice, we go deeper to consider the next step. Once the current branch has been fully explored, we **return to the state before making that choice** and try another option.

Backtracking is usually implemented with recursion. It is related to **brute-force search**, but it has an especially useful feature: we can **prune a branch that can no longer lead to a valid solution** without exploring it to the end.

### 2.2. Three important steps

A backtracking solution usually follows three steps:

1. **Choose:** Add a value to the solution being built.
2. **Explore:** Make a recursive call to consider the next position.
3. **Undo:** Remove the value just added and restore the previous state so that another value can be tried.

```mermaid
flowchart TD
    A["Choose a value"] --> B["Make a recursive call to continue"]
    B --> C["Undo the previous choice"]
    C --> D{"Are there other values to try?"}
    D -- "Yes" --> A
    D -- "No" --> E["Return to the previous call"]
```

### 2.3. General backtracking template

Most backtracking problems can be implemented using a common template. The following is **pseudocode** that describes the idea; the state and specific operations will vary from problem to problem:

```text
void backtrack(int pos) {
    if (/* The solution is complete */) {
        // Save or print the solution
        return;
    }

    for (/* Each possible choice */) {
        if (/* The choice is valid */) {
            // Choose: update the state

            backtrack(pos + 1);

            // Undo: restore the state
        }
    }
}
```

What changes from one problem to another usually includes:

- What information does the current state need to store?
- What choices are available at each step?
- When is a solution considered complete?
- What conditions make a choice invalid?
- Which changes must be undone after the recursive call?

### 2.4. Example 1 — Generate all binary strings of length n

**Problem:** Given an integer $n\ge1$, print all binary strings of exactly $n$ characters, where each character is either `0` or `1`.

For $n=3$, we consider the choices in order:

* First character: choose `0` or `1`.
* For each choice above, the second character can again be `0` or `1`.
* Repeat the same process for the third character.

The choice tree:

```mermaid
flowchart TD
    R["Empty string"] --> A["0"]
    R --> B["1"]
    A --> A0["00"]
    A --> A1["01"]
    B --> B0["10"]
    B --> B1["11"]
    A0 --> L000["000"]
    A0 --> L001["001"]
    A1 --> L010["010"]
    A1 --> L011["011"]
    B0 --> L100["100"]
    B0 --> L101["101"]
    B1 --> L110["110"]
    B1 --> L111["111"]
```

The result contains $2^3=8$ strings:

```text
000
001
010
011
100
101
110
111
```

Implementation (C++23):

```cpp
#include <bits/stdc++.h>

using namespace std;

int n;
string curString;

void genString(int pos) {
    if (pos > n) {
        cout << curString << '\n';
        return;
    }

    for (char bit = '0'; bit <= '1'; ++bit) {
        curString.push_back(bit); // Choose 0 or 1 bit
        genString(pos + 1);       // Explore down
        curString.pop_back();     // Undo 
    }
}

int main() {
    cin >> n;
    genString(1);
    return 0;
}
```

**Explanation:**
* `curString` stores the string currently being built.
* `pos` is the next position to fill, starting from `1`.
* When `pos > n`, the string has exactly $n$ characters, so we print it.
* `push_back()` adds a character; `pop_back()` removes the character just added so that another branch can be explored.

### 2.5. Example 2 — Generate all permutations of 1, 2, ..., n

**Problem:** Given an integer $n\ge1$, print all permutations of the numbers from $1$ to $n$, where each number appears **exactly once** in each permutation.

For $n=3$, the permutations are:

```text
1 2 3
1 3 2
2 1 3
2 3 1
3 1 2
3 2 1
```

In the binary-string example, the values `0` and `1` can appear multiple times. However, when generating permutations, **a number that has already been chosen cannot be chosen again in the same branch**.

We need two components:

* `permutation`: stores the chosen numbers in order.
* `used[i]`: indicates whether the number `i` has already appeared in the current permutation.

Implementation (C++23):

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 1e1 + 5;

int n;
int permutation[N];
bool used[N];

void genPermutation(int pos) { 
    if (pos > n) {
        for (int i = 1; i <= n; ++i) cout << permutation[i] << " "; 
        cout << '\n'; 
        return; 
    } 
	
    for (int i = 1; i <= n; ++i) {
        if (used[i]) continue; 
		
        permutation[pos] = i;    // Choose number i
        used[i] = true;	         // Mark chosen number
		
        genPermutation(pos + 1); // Explore down
		
        permutation[pos] = -1;   // Undo
        used[i] = false;         // Unmark chosen number
    } 
}

int main() {
    cin >> n;
    genPermutation(1);
    return 0;
}
```

**Why do we need to undo both operations?**

Suppose we have just finished exploring the branch that starts with `1 2`. When we return to the second position, if we do not remove `2` from `permutation` and reset `used[2] = false`, the program will not be able to correctly explore the branch `1 3`.

### 2.6. Pruning in backtracking

When the number of possible choices is large, we can check whether the current state can still lead to a valid solution.

If a branch clearly cannot lead to a solution, we can stop exploring it immediately instead of continuing. This technique is called **pruning**.

For example, suppose a problem asks us to choose non-negative numbers whose sum equals `target`. If the current sum has already exceeded `target`, we can stop exploring that branch because adding more non-negative numbers cannot decrease the sum.

Pruning reduces the number of states we need to examine, but the pruning condition must be proven safe so that no valid solution is accidentally discarded.

### 2.7. Complexity and some notes

Backtracking often has to examine many possibilities, so its time complexity can grow very quickly with the input size.

| Problem | Number of Solutions to Generate | Time Complexity (including output) |
|---|---:|---:|
| Binary strings of length `n` | $2^n$ | $O(n\cdot2^n)$ |
| Permutations of `n` distinct elements | $n!$ | $O(n\cdot n!)$ |

Some common mistakes:

- Forgetting to undo the state after a recursive call, such as forgetting `pop_back()` or forgetting to reset `used[i] = false`.
- Missing the base case or checking the completion position incorrectly.
- Failing to check whether a choice has already been used, which can produce invalid configurations.
- Using an incorrect pruning condition and accidentally discarding valid solutions.

------------------------------------------------------------------------

## 3. Distinguishing Recursion and Backtracking

| Criterion | Recursion | Backtracking |
|---|---|---|
| Main idea | A function calls itself to solve a subproblem. | A search technique that tries choices and returns when necessary. |
| Base case | Returns a result directly. | Handles a completed configuration. |
| State | Usually returns a value or updates a result. | Usually stores the configuration being built and marks chosen options. |
| Main concern | Stopping condition and call depth. | Making valid choices, checking conditions, and **undoing all changes**. |
| Examples | Factorial, GCD, Fibonacci. | Binary-string generation, permutations, maze solving. |

In simple terms:

- **Recursion** answers the question: How can a function solve a problem by calling itself?
- **Backtracking** answers the question: How can we try choices one by one, build a solution, and return when we need to explore another direction?

Backtracking is usually implemented with recursion, but not every recursive function is a backtracking algorithm.

------------------------------------------------------------------------

## 4. Practice Problems

1. [Preparing Olympiad - Codeforces 550B](https://codeforces.com/problemset/problem/550/B)

2. [Apple Division - CSES 1623](https://cses.fi/problemset/task/1623)

3. [Creating Strings - CSES 1622](https://cses.fi/problemset/task/1622)

4. [ORXOR - AtCoder abc197_c](https://atcoder.jp/contests/abc197/tasks/abc197_c)

5. [Shower Line - Codeforces 431B](https://codeforces.com/problemset/problem/431/B)

6. [Count Order - AtCoder abc150_c](https://atcoder.jp/contests/abc150/tasks/abc150_c)

7. [Average Length - AtCoder abc145_c](https://atcoder.jp/contests/abc145/tasks/abc145_c)

8. [Petr and a Combination Lock - Codeforces 1097B](https://codeforces.com/problemset/problem/1097/B)

9. [Chessboard and Queens - CSES 1624](https://cses.fi/problemset/task/1624)

10. [Tower of Hanoi - CSES 2165](https://cses.fi/problemset/task/2165)
