# Queue Data Structure

> **Topics:** Queue · FIFO · BFS · STL  
> **Vietnamese version:** [Cấu trúc dữ liệu Hàng đợi (Queue)](../../vi/data-structures/queue.md)

**Main contents:**
* What a Queue is and how the FIFO principle works.
* How to use `std::queue` in C++.
* Common applications of Queue, especially BFS traversal on graphs.

**Conventions:**
* The examples use C++23 and the C++ Standard Library.
* To make each idea easier to follow, we start with small examples before moving on to practical applications.

------------------------------------------------------------------------

## 1. What is a Queue?

### 1.1. Idea

A **Queue** is a linear data structure that follows the principle:

$$
\boxed{\text{FIFO — First In, First Out}}
$$

In simple terms: **the element added first is the one removed first**.

Imagine a line of people waiting to buy tickets. The person who arrives first is served first, while anyone who arrives later has to stand at the end of the line and wait for their turn.

A Queue works in the same way:

* Elements are added at the **back** of the Queue.
* Elements are removed from the **front** of the Queue.
* We cannot arbitrarily remove an element from the middle of a Queue.

### 1.2. How it works

Suppose the Queue is initially empty. We perform the following operations:

1. `push(10)`: add `10` to the Queue.
2. `push(20)`: add `20` after `10`.
3. `push(30)`: add `30` to the back of the Queue.
4. `pop()`: remove `10` from the Queue.

The Queue changes as follows:

```mermaid
flowchart TD
    A["Empty Queue"] -->|"push(10)"| B["Front: 10"]
    B -->|"push(20)"| C["Front: 10 · Back: 20"]
    C -->|"push(30)"| D["Front: 10 · Back: 30"]
    D -->|"pop()"| E["Front: 20 · Back: 30"]
```

We can visualize the Queue after adding three elements as follows:

```text
 FRONT                    BACK
   |                       |
   v                       v
+------+    +------+    +------+
|  10  | -- |  20  | -- |  30  |
+------+    +------+    +------+
```

After calling `pop()`, the element `10` is removed. The element `20` becomes the front element.

### 1.3. Basic operations

A Queue commonly provides the following operations:

| Operation | Description |
|---|---|
| `push(x)` | Add element `x` to the back of the Queue. |
| `pop()` | Remove the element at the front of the Queue. |
| `front()` | Access the front element without removing it. |
| `back()` | Access the last element without removing it. |
| `empty()` | Check whether the Queue is empty. |
| `size()` | Return the current number of elements in the Queue. |

For example, suppose the Queue contains `10, 20, 30` from front to back:

| Operation | Result | Queue after the operation |
|---|---|---|
| `front()` | `10` | `10, 20, 30` |
| `back()` | `30` | `10, 20, 30` |
| `pop()` | Does not return a value | `20, 30` |
| `push(40)` | Adds `40` | `20, 30, 40` |
| `size()` | `3` | `20, 30, 40` |

### 1.4. Complexity

With `std::queue` and its default underlying container, the basic operations have constant time complexity:

| Operation | Complexity |
|---|---:|
| `push(x)` | $O(1)$ |
| `pop()` | $O(1)$ |
| `front()` | $O(1)$ |
| `back()` | $O(1)$ |
| `empty()` | $O(1)$ |
| `size()` | $O(1)$ |

------------------------------------------------------------------------

## 2. Using Queue in C++

### 2.1. Declaration

A basic declaration looks like this:

```cpp
#include <bits/stdc++.h>

using namespace std;

int main() {
    queue<int> q;

    return 0;
}
```

In this example:

* `queue<int>` is a Queue that stores elements of type `int`.
* `q` is the name of the Queue variable.
* A Queue declared this way is initially empty.

We can also use Queue to store other data types:

```cpp
queue<long long> q1;
queue<char> q2;
queue<string> q3;
queue<pair<int, int>> q4;
```

**Note:** In C++, `std::queue` is a **container adaptor**. It provides a FIFO interface rather than exposing all operations of the underlying data structure.

By default, `std::queue<T>` uses `deque<T>` as its underlying container. For most competitive programming problems, we can simply declare `queue<T>` as usual without worrying about this implementation detail.

### 2.2. Commonly used functions

#### a. `push(x)` — Add an element

Add element `x` to the back of the Queue.

```cpp
queue<int> q;

q.push(10);
q.push(20);
q.push(30);
```

After these operations, `10` is at the front of the Queue, while `30` is at the back.

#### b. `front()` — Access the front element

Return the element at the front of the Queue, but **do not remove it**.

```cpp
cout << q.front(); // 10
```

The Queue still contains all three elements after this operation.

#### c. `back()` — Access the last element

Return the element at the back of the Queue, but **do not remove it**.

```cpp
cout << q.back(); // 30
```

#### d. `pop()` — Remove the front element

Remove the element currently at the front of the Queue.

```cpp
q.pop();
```

After this operation, `10` is removed and `20` becomes the front element.

**Important:** `pop()` only removes the element; it does not return the removed value. If we need that value, we must call `front()` before removing it:

```cpp
int x = q.front();
q.pop();
```

#### e. `empty()` — Check whether the Queue is empty

Return `true` if the Queue contains no elements; otherwise, return `false`.

```cpp
if (q.empty()) {
    cout << "Queue is empty";
}
```

#### f. `size()` — Get the number of elements

Return the current number of elements in the Queue.

```cpp
cout << q.size();
```

#### g. `emplace()` — Construct an element directly

`emplace()` works similarly to `push()`, but constructs the object directly inside the Queue instead of creating a separate object and then inserting it.

This is useful when the Queue stores more complex objects, such as `pair`:

```cpp
queue<pair<int, int>> q;

q.emplace(2, 5);
q.emplace(3, 7);
```

### 2.3. A complete example

The following program demonstrates how to declare a Queue and use its basic operations:

```cpp
#include <bits/stdc++.h>

using namespace std;

int main() {
    queue<int> q;

    q.push(10);
    q.push(20);
    q.push(30);

    cout << q.front() << '\n'; // 10
    cout << q.back() << '\n';  // 30

    q.pop();

    cout << q.front() << '\n'; // 20
    cout << q.size() << '\n';  // 2

    if (q.empty()) {
        cout << "Empty\n";
    } else {
        cout << "Not empty\n";
    }

    return 0;
}
```

Output:

```text
10
30
20
2
Not empty
```

### 2.4. Traversing the elements in a Queue

One thing to remember is that `std::queue` **does not support direct traversal with a range-based `for` loop**, and it does not provide indexing like an array or `vector`.

If we want to retrieve the elements one by one, we commonly use a `while` loop together with `front()` and `pop()`:

```cpp
while (!q.empty()) {
    cout << q.front() << ' ';
    q.pop();
}
```

This process retrieves the elements from front to back and empties the Queue at the same time.

If we want to traverse the Queue without changing the original one, we can first make a copy:

```cpp
queue<int> temp = q;

while (!temp.empty()) {
    cout << temp.front() << ' ';
    temp.pop();
}
```

In this case, only `temp` is modified; the original `q` remains unchanged.

### 2.5. Some important notes

* **Do not call `front()`, `back()`, or `pop()` when the Queue is empty.** These operations are invalid in that state and may result in undefined behavior.
* If the Queue may be empty, use `empty()` before accessing or removing an element.
* `pop()` does not return a value. If we need the front element, call `front()` before `pop()`.
* Queue does not support direct indexing such as `q[0]`, nor does it provide `begin()` and `end()`.
* Queue allows duplicate values. It does not automatically sort elements or remove duplicates.

------------------------------------------------------------------------

## 3. Some applications of Queue

Queue appears in many problems that require processing elements in order or traversing states layer by layer. One of its most important applications in competitive programming is **BFS (Breadth-First Search)**.

### 3.1. Simulating a waiting line

Queue is suitable for problems that simulate objects being processed one by one.

For example, imagine a line of people waiting to be served. Each new person joins the back of the line. When someone is served, the person at the front leaves the line.

We can simulate this process using:

* `push(x)`: person `x` arrives and joins the back of the line.
* `front()`: see who is currently at the front.
* `pop()`: serve the person at the front and remove them from the line.

Because of the FIFO principle, the processing order follows the arrival order.

### 3.2. BFS traversal on a graph

**BFS (Breadth-First Search)** is a graph traversal algorithm that explores vertices layer by layer, starting from a source vertex.

The idea is:

1. Add the starting vertex to the Queue and mark it as visited.
2. Remove the vertex at the front of the Queue and process it.
3. Visit its unvisited neighbors, mark them as visited, and add them to the back of the Queue.
4. Continue until the Queue becomes empty.

Because vertices are added to the Queue in the order they are discovered, BFS processes vertices closer to the source before those farther away.

The layer-by-layer traversal can be visualized as follows:

```mermaid
flowchart TD
    A["Source: s<br/>Distance 0"] --> B["Vertices one edge from s<br/>Distance 1"]
    B --> C["Vertices two edges from s<br/>Distance 2"]
    C --> D["Vertices in the next layer<br/>Distance 3"]
```

**Important application:** In an unweighted graph (or a graph where all edges have the same weight), BFS can find the minimum number of edges from the source to every reachable vertex.

The following implementation uses BFS to find the distance from source vertex `s` to every vertex in an undirected graph:

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 2e5 + 5;

int n, m, s;
vector<int> adj[N];

int main() {
    cin >> n >> m;

    for (int i = 1; i <= m; ++i) {
        int u, v;
        cin >> u >> v;
        
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    cin >> s;
	
	vector<int> dist(N, -1);
    queue<int> q;

    dist[s] = 0;
    q.push(s);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (dist[v] != -1) continue;

            dist[v] = dist[u] + 1;
            q.push(v);
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << dist[i] << ' ';
    }
    cout << '\n';

    return 0;
}
```

**Explanation:**

* `adj[u]` stores the vertices adjacent to vertex `u`.
* `dist[v] = -1` means that vertex `v` has not been visited yet.
* When we discover a new vertex `v`, we set `dist[v] = dist[u] + 1` and add `v` to the Queue.
* Each vertex is added to the Queue only once because we mark it as visited as soon as it is discovered.

If a vertex cannot be reached from `s`, its `dist` value remains `-1`.

**Complexity:**

For a graph with $n$ vertices and $m$ edges:

* Time: $O(n+m)$ when using an adjacency list.
* Auxiliary space: $O(n)$ for the Queue and distance array, excluding the graph storage.

### 3.3. Other applications

Besides simulating a waiting line and BFS, Queue is also used in many other problems:

* **Level Order Traversal:** Process tree nodes level by level, from top to bottom and from left to right.
* **Shortest paths on a grid:** BFS uses a Queue to explore cells in increasing order of their distance from the starting cell.
* **Step-by-step spreading:** For example, finding how long it takes for a state to spread to every reachable position.
* **System simulation:** Process requests, tasks, or events in the order they arrive.

------------------------------------------------------------------------

## 4. Comparing Queue with other data structures

### 4.1. Queue and Stack

Stack and Queue are both linear data structures, but they differ in the order in which elements are removed.

| Criterion | Stack | Queue |
|---|---|---|
| Principle | LIFO — Last In, First Out | FIFO — First In, First Out |
| Insertion | `push()` at the top | `push()` at the back |
| Removal | `pop()` from the top | `pop()` from the front |
| Access | `top()` | `front()` and `back()` |

In simple terms:

* **Stack:** The element added last is removed first.
* **Queue:** The element added first is removed first.

### 4.2. Queue and Priority Queue

A regular Queue processes elements in arrival order (FIFO).

In contrast, `priority_queue` processes elements according to their **priority**. By default, C++ `priority_queue` places the largest element at `top()`, so it is removed first.

Therefore, if a problem requires processing elements in arrival order, consider Queue. If it requires repeatedly retrieving the element with the largest or smallest value (or priority), consider `priority_queue`.

------------------------------------------------------------------------

## 5. Practice Problems

1. [Jzzhu and Children — Codeforces 450A](https://codeforces.com/problemset/problem/450/A)

2. [Labyrinth — CSES 1193](https://cses.fi/problemset/task/1193/)

3. [Message Route — CSES 1667](https://cses.fi/problemset/task/1667/)

4. [Number of Recent Calls — LeetCode 933](https://leetcode.com/problems/number-of-recent-calls/description/)

5. [Time Needed to Buy Tickets — LeetCode 2073](https://leetcode.com/problems/time-needed-to-buy-tickets/description/)

6. [Huyền thoại Lục Vân Tiên — VNOJ mink](https://oj.vnoi.info/problem/mink)
