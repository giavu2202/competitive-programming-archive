# Deque Data Structure (Double-Ended Queue)

> **Topics:** Deque · Monotonic Deque · STL  
> **Vietnamese version:** [Cấu trúc dữ liệu Hàng đợi hai đầu (Deque)](../../vi/data-structures/deque.md)

**Main contents:**
* What a Deque is and how it differs from a regular Queue.
* How to use `std::deque` in C++.
* Important applications of Deque, especially sliding windows and 0-1 BFS.

**Conventions:**
* The examples use C++23 and the C++ Standard Library.
* To make each idea easier to follow, we start with small examples before moving on to practical applications.

------------------------------------------------------------------------

## 1. What is a Deque?

### 1.1. Idea

A **Deque (Double-Ended Queue)** is a data structure that allows elements to be inserted and removed at **both the front and the back**.

A regular Queue only inserts elements at the back and removes them from the front. A Deque is more flexible:

* Insert elements at the front or the back.
* Remove elements from the front or the back.
* Access the elements at both ends.
* With C++ `std::deque`, we can also access elements by index.

We can imagine a Deque as a queue that allows operations from both sides:

```text
 FRONT                    BACK
   |                       |
   v                       v
+------+    +------+    +------+
|  10  | -> |  20  | -> |  30  |
+------+    +------+    +------+
```

### 1.2. How it works

Suppose the Deque is initially empty. We perform the following operations:

1. `push_back(20)`: add `20` to the back.
2. `push_front(10)`: add `10` to the front.
3. `push_back(30)`: add `30` to the back.
4. `pop_front()`: remove the element at the front.
5. `pop_back()`: remove the element at the back.

The Deque changes as follows:

```mermaid
flowchart TD
    A["Empty Deque"] -->|"push_back(20)"| B["20"]
    B -->|"push_front(10)"| C["10 · 20"]
    C -->|"push_back(30)"| D["10 · 20 · 30"]
    D -->|"pop_front()"| E["20 · 30"]
    E -->|"pop_back()"| F["20"]
```

The important point is that we are not restricted to one insertion end and one removal end, as we are with Queue or Stack. We can choose the appropriate operation at either end depending on the problem.

### 1.3. Basic operations

A Deque commonly provides the following operations:

| Operation | Description |
|---|---|
| `push_front(x)` | Add element `x` to the front of the Deque. |
| `push_back(x)` | Add element `x` to the back of the Deque. |
| `pop_front()` | Remove the element at the front. |
| `pop_back()` | Remove the element at the back. |
| `front()` | Access the front element without removing it. |
| `back()` | Access the last element without removing it. |
| `empty()` | Check whether the Deque is empty. |
| `size()` | Return the current number of elements. |

In addition, `std::deque` supports indexed access, just like an array or `vector`:

* `dq[i]`: access the element at index `i` without checking whether the index is valid.
* `dq.at(i)`: access the element at index `i` with bounds checking.

### 1.4. Complexity

| Operation | Complexity |
|---|---:|
| `push_front(x)` | $O(1)$ |
| `push_back(x)` | $O(1)$ |
| `pop_front()` | $O(1)$ |
| `pop_back()` | $O(1)$ |
| `front()`, `back()` | $O(1)$ |
| `dq[i]`, `dq.at(i)` | $O(1)$ |
| `empty()`, `size()` | $O(1)$ |
| Insertion or removal in the middle | $O(n)$ |

Deque is suitable when a problem requires fast operations at both ends, or when we need both end operations and random access by index.

------------------------------------------------------------------------

## 2. Using Deque in C++

### 2.1. Declaration

A basic declaration looks like this:

```cpp
#include <bits/stdc++.h>

using namespace std;

int main() {
    deque<int> dq;

    return 0;
}
```

In this example:

* `deque<int>` is a Deque that stores elements of type `int`.
* `dq` is the name of the Deque variable.
* A Deque declared this way is initially empty.

We can also use Deque to store other data types:

```cpp
deque<long long> dq1;
deque<char> dq2;
deque<string> dq3;
deque<pair<int, int>> dq4;
```

**Note:** Unlike `std::queue`, `std::deque` is a **sequence container**. It supports random access, iterators, and many direct operations on its elements.

### 2.2. Commonly used functions

#### a. `push_back(x)` — Add an element to the back

```cpp
deque<int> dq;

dq.push_back(10);
dq.push_back(20);
```

The Deque now contains `10, 20`, where `10` is at the front and `20` is at the back.

#### b. `push_front(x)` — Add an element to the front

```cpp
dq.push_front(5);
```

The Deque now contains `5, 10, 20`.

#### c. `pop_front()` — Remove the front element

```cpp
dq.pop_front();
```

The element `5` is removed. The Deque now contains `10, 20`.

#### d. `pop_back()` — Remove the last element

```cpp
dq.pop_back();
```

The element `20` is removed. The Deque now contains `10`.

#### e. `front()` and `back()` — Access both ends

These functions return the elements at the front and back of the Deque without removing them.

```cpp
cout << dq.front(); // 10
cout << dq.back();  // 10
```

If the Deque contains more than one element, `front()` and `back()` may return different values.

#### f. `size()` and `empty()` — Check the Deque

```cpp
cout << dq.size();

if (dq.empty()) {
    cout << "Deque is empty";
}
```

#### g. `operator[]` and `at()` — Access by index

Deque supports random access:

```cpp
cout << dq[0];
cout << dq.at(1);
```

In particular:

* `dq[i]` does not check whether the index is within the valid range.
* `dq.at(i)` checks the bounds and throws an `out_of_range` exception if the index is invalid.

#### h. `emplace_front()` and `emplace_back()` — Construct elements directly

Similar to `emplace()` of Queue, these two functions construct an object directly at the front or back of the Deque.

```cpp
deque<pair<int, int>> dq;

dq.emplace_front(1, 2);
dq.emplace_back(3, 4);
```

### 2.3. A complete example

The following program demonstrates how to insert, remove, and access elements at both ends:

```cpp
#include <bits/stdc++.h>

using namespace std;

int main() {
    deque<int> dq;

    dq.push_back(20);
    dq.push_front(10);
    dq.push_back(30);

    cout << dq.front() << '\n'; // 10
    cout << dq.back() << '\n';  // 30

    dq.pop_front();
    dq.push_front(5);

    cout << dq[0] << '\n';      // 5
    cout << dq.size() << '\n';  // 3

    for (int x : dq) {
        cout << x << ' ';
    }
    cout << '\n';

    return 0;
}
```

Output:

```text
10
30
5
3
5 20 30
```

### 2.4. Traversing the elements in a Deque

Unlike `std::queue` and `std::stack`, `std::deque` supports iterators, so we can traverse it directly with a range-based `for` loop:

```cpp
for (int x : dq) {
    cout << x << ' ';
}
```

We can also traverse it using indices:

```cpp
for (int i = 0; i < (int)dq.size(); ++i) {
    cout << dq[i] << ' ';
}
```

To traverse from the back to the front:

```cpp
for (auto it = dq.rbegin(); it != dq.rend(); ++it) {
    cout << *it << ' ';
}
```

These traversal methods do not modify the contents of the Deque.

### 2.5. Some important notes

* **Do not call `front()`, `back()`, `pop_front()`, or `pop_back()` when the Deque is empty.** These operations are invalid in that state and may result in undefined behavior.
* `std::deque` supports indexed access, but its elements are not guaranteed to be stored contiguously in memory like those of `std::vector`.
* `push_front()` and `push_back()` both have $O(1)$ complexity; they do not require shifting all existing elements as inserting at the front of a `vector` would.
* Insertion or removal in the middle of a Deque generally takes $O(n)$ time.
* `std::deque` is not the same as `std::queue`. Queue is a container adaptor that can use Deque as its underlying container, while Deque is a sequence container with a richer interface.

------------------------------------------------------------------------

## 3. Some applications of Deque

Deque is especially useful in problems that require operations at both ends. In competitive programming, two important applications are **Monotonic Deque** and **0-1 BFS**.

### 3.1. Checking whether a string is a palindrome

Deque allows us to access and remove elements from both the front and the back, so we can use it to check whether a string is a palindrome.

**Problem:** Given a string, determine whether it reads the same forward and backward.

**Idea:**

1. Insert every character of the string into a Deque.
2. Compare the characters at the front and the back.
3. If the two characters are different, the string is not a palindrome.
4. If they are equal, remove both characters and continue.
5. If the Deque contains at most one character, the string is a palindrome.

Implementation:

```cpp
#include <bits/stdc++.h>

using namespace std;

bool isPalindrome(const string& s) {
    deque<char> dq(s.begin(), s.end());

    while (dq.size() > 1) {
        if (dq.front() != dq.back()) {
            return false;
        }

        dq.pop_front();
        dq.pop_back();
    }

    return true;
}

int main() {
    string s;
    cin >> s;

    cout << (isPalindrome(s) ? "YES" : "NO") << '\n';

    return 0;
}
```

Let $n$ be the length of the string:

* Time: $O(n)$.
* Auxiliary space: $O(n)$ to store the characters in the Deque.

### 3.2. Sliding Window Maximum

This is an important application of Deque, commonly solved using a technique called **Monotonic Deque**.

**Problem:** Given an array of $n$ elements and an integer $k$, find the maximum value in every contiguous subarray of exactly $k$ elements.

Example:

```text
Input:
8 3
1 3 -1 -3 5 3 6 7

Output:
3 3 5 5 6 7
```

Explanation:

| Window | Maximum value |
|---|---:|
| `[1, 3, -1]` | `3` |
| `[3, -1, -3]` | `3` |
| `[-1, -3, 5]` | `5` |
| `[-3, 5, 3]` | `5` |
| `[5, 3, 6]` | `6` |
| `[3, 6, 7]` | `7` |

**Idea:**

We use a Deque to store the **indices** of array elements rather than storing their values directly.

The Deque is maintained so that:

* The indices in the Deque are always increasing from front to back.
* The corresponding values are decreasing from front to back.
* The index at the front always points to the maximum value in the current window.

When processing the current element `a[i]`, we perform the following steps:

1. **Remove indices outside the current window:** If the index at the front of the Deque is no longer inside the current window, remove it using `pop_front()`.
2. **Remove unnecessary candidates:** While the value at the back of the Deque is less than or equal to `a[i]`, remove that index using `pop_back()`. Since `a[i]` is newer and greater than or equal to the old candidate, the old candidate can no longer become the answer in any future window.
3. Add the current index `i` to the back of the Deque.
4. Once the window contains `k` elements, the value at the index at the front of the Deque is the maximum of the current window.

Implementation:

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 2e5 + 5;

int n, k;
int a[N];

vector<long long> slidingWindowMaximum() {
    deque<int> dq;
    vector<long long> ans;

    for (int i = 1; i <= n; ++i) {
        while (!dq.empty() && dq.front() <= i - k) {
            dq.pop_front();
        }

        while (!dq.empty() && a[dq.back()] <= a[i]) {
            dq.pop_back();
        }

        dq.push_back(i);

        if (i >= k) {
            ans.push_back(a[dq.front()]);
        }
    }

    return ans;
}

int main() {
    cin >> n >> k;

    if (k < 1 || k > n) {
        return 0;
    }
    
    for (int i = 1; i <= n; ++i) {
	    cin >> a[i];
    }

    vector<long long> ans = slidingWindowMaximum();

    for (long long x : ans) {
        cout << x << ' ';
    }
    cout << '\n';

    return 0;
}
```

**Why is the algorithm $O(n)$?**

Although there is a `while` loop inside the `for` loop, each index is processed only a constant number of times:

* Each index is inserted into the Deque exactly once.
* Each index is removed from the Deque at most once.

Therefore, the total number of insertion and removal operations is bounded by a constant multiple of $n$.

Thus:

* Time: $O(n)$.
* Auxiliary space: $O(k)$, because the Deque only needs to store indices belonging to the current window and the remaining candidates.

### 3.3. BFS with edge weights 0 and 1 (0-1 BFS)

Ordinary BFS finds shortest paths in an unweighted graph, or in a graph where all edges have the same weight.

If every edge weight is either `0` or `1`, we can use a BFS variant called **0-1 BFS**, which uses a Deque instead of a regular Queue.

**Idea:**

When we are at vertex `u` and consider an edge from `u` to `v` with weight `w`:

* If `w = 0`, the distance does not increase. We add the new state to the **front of the Deque** using `push_front()`.
* If `w = 1`, the distance increases by 1. We add the new state to the **back of the Deque** using `push_back()`.

By placing states with smaller costs toward the front, the algorithm processes vertices in a suitable distance order without needing a Priority Queue as in Dijkstra's algorithm.

The following implementation finds the shortest distance from vertex `s` to vertex `t` in a directed graph where every edge has weight `0` or `1`.

**Input:**
* The first line contains `n, m`: the number of vertices and edges.
* The next `m` lines each contain `u, v, w`, representing a directed edge from `u` to `v` with weight `w`.
* The last line contains `s, t`: the source and destination vertices.

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 2e5 + 5;
const int INF = 1e9;

int n, m, s, t;
vector<pair<int, int>> adj[N];

int main() {
    cin >> n >> m;

    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;

        adj[u].push_back({v, w});
    }

    cin >> s >> t;
    
    vector<int> dist(n + 1, INF);
    deque<pair<int, int>> dq;

    dist[s] = 0;
    dq.push_front({0, s});

    while (!dq.empty()) {
        auto [d, u] = dq.front();
        dq.pop_front();

        if (d != dist[u]) continue;

        for (auto [v, w] : adj[u]) {
            int new_dist = d + w;

            if (dist[v] > new_dist) {
                dist[v] = new_dist;

                if (w == 0) {
                    dq.push_front({dist[v], v});
                } else {
                    dq.push_back({dist[v], v});
                }
            }
        }
    }

    if (dist[t] == INF) {
        cout << -1 << '\n';
    } else {
        cout << dist[t] << '\n';
    }

    return 0;
}
```

**Notes:**

* Every edge weight must be either `0` or `1`. If larger weights are allowed, 0-1 BFS cannot be applied in this form.
* The code considers a directed graph. For an undirected graph, add the reverse edge with `adj[v].push_back({u, w})`.
* The condition `if (d != dist[u]) continue;` skips outdated states whose distance is no longer the best known distance for vertex `u`.

**Complexity:**

For a graph with $n$ vertices and $m$ edges:

* Time: $O(n+m)$.
* Auxiliary space: $O(n)$ for the Deque and distance array, excluding graph storage.

### 3.4. Other applications

Besides the examples above, Deque is used in many other problems:

* **Sliding Window Minimum:** Similar to finding the maximum, but the Deque is maintained in increasing order to find the minimum in each sliding window.
* **0-1 BFS:** Find shortest paths when edge weights are restricted to 0 and 1.
* **Palindrome checking:** Compare and remove elements from both ends.
* **Simulation:** Problems that require inserting or removing elements at both the front and the back.

------------------------------------------------------------------------

## 4. Comparing Stack, Queue, and Deque

These three data structures are closely related, but they differ in where elements can be inserted and removed.

| Criterion | Stack | Queue | Deque |
|---|---|---|---|
| Principle | LIFO | FIFO | Operations at both ends |
| Insertion | Top | Back | Front or back |
| Removal | Top | Front | Front or back |
| Access at the ends | `top()` | `front()`, `back()` | `front()`, `back()` |
| Indexed access | No | No | Yes |
| C++ type | `stack<T>` | `queue<T>` | `deque<T>` |

A quick way to choose:

* **Stack:** When the last element added must be removed first, such as in bracket matching or DFS.
* **Queue:** When elements must be processed in arrival order, such as in BFS.
* **Deque:** When we need insertion and removal at both ends, or random access, such as in Sliding Window Maximum and 0-1 BFS.

------------------------------------------------------------------------

## 5. Practice Problems

1. [Design Circular Deque — LeetCode 641](https://leetcode.com/problems/design-circular-deque/)

2. [Sliding Window Maximum — LeetCode 239](https://leetcode.com/problems/sliding-window-maximum/)

3. [Minimum Cost to Make at Least One Valid Path in a Grid — LeetCode 1368](https://leetcode.com/problems/minimum-cost-to-make-at-least-one-valid-path-in-a-grid/)

4. [Sliding Window Sum — CSES 3220](https://cses.fi/problemset/task/3220)

5. [Shortest Subarray with Sum at Least K — LeetCode 862](https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/description/)

6. [Jump Game VI — LeetCode 1696](https://leetcode.com/problems/jump-game-vi/description/)
