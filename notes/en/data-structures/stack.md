# Stack Data Structure

> **Topics:** Stack · LIFO · STL  
> **Vietnamese version:** [Cấu trúc dữ liệu Ngăn xếp (Stack)](../../vi/data-structures/stack.md)

**Main contents:**
* What a Stack is and how the LIFO principle works.
* How to use `std::stack` in C++.
* Common applications of Stack in competitive programming.

**Conventions:**
* The examples use C++23 and the C++ Standard Library.
* To make each idea easier to follow, we start with small examples before moving on to practical applications.

------------------------------------------------------------------------

## 1. What is a Stack?

### 1.1. Idea

A **Stack** is a linear data structure that follows the principle:

$$
\boxed{\text{LIFO — Last In, First Out}}
$$

In simple terms: **the element added last is the first one to be removed**.

Imagine a pile of plates stacked on top of one another. When you want to take a plate, you usually take the one at the top first; you cannot arbitrarily pull one out from the middle of the pile.

A Stack works in the same way:

* Elements are added only at the **top** of the Stack.
* Elements are removed only from the **top** of the Stack.
* We cannot directly access an arbitrary element in the middle of a Stack as we can with an array or `vector`.

### 1.2. How it works

Suppose the Stack is initially empty. We perform the following operations:

1. `push(10)`: add `10` to the Stack.
2. `push(20)`: add `20` on top of `10`.
3. `push(30)`: add `30` to the top.
4. `pop()`: remove `30` from the Stack.

The Stack changes as follows:

```mermaid
flowchart TD
    A["Empty Stack"] -->|"push(10)"| B["Top: 10"]
    B -->|"push(20)"| C["Top: 20, below: 10"]
    C -->|"push(30)"| D["Top: 30, below: 20, 10"]
    D -->|"pop()"| E["Top: 20, below: 10"]
```

We can visualize the Stack after adding three elements as follows:

```text
        TOP
         |
      +     +
      |  30 |
      +-----+
      |  20 |
      +-----+
      |  10 |
      +-----+
```

After calling `pop()`, the element `30` is removed and `20` becomes the new top element.

### 1.3. Basic operations

A Stack commonly provides the following operations:

| Operation | Description |
|---|---|
| `push(x)` | Add element `x` to the top of the Stack. |
| `pop()` | Remove the element at the top of the Stack. |
| `top()` | Access the top element without removing it. |
| `empty()` | Check whether the Stack is empty. |
| `size()` | Return the current number of elements in the Stack. |

For example, suppose the Stack contains `10, 20, 30`, with `30` at the top:

| Operation | Result | Stack after the operation (bottom → top) |
|---|---|---|
| `top()` | `30` | `10, 20, 30` |
| `pop()` | Does not return a value | `10, 20` |
| `top()` | `20` | `10, 20` |
| `push(40)` | Adds `40` | `10, 20, 40` |
| `size()` | `3` | `10, 20, 40` |

### 1.4. Complexity

| Operation | Complexity |
|---|---:|
| `push(x)` | $O(1)$ |
| `pop()` | $O(1)$ |
| `top()` | $O(1)$ |
| `empty()` | $O(1)$ |
| `size()` | $O(1)$ |

------------------------------------------------------------------------

## 2. Using Stack in C++

### 2.1. Declaration

A basic declaration looks like this:

```cpp
#include <bits/stdc++.h>

using namespace std;

int main() {
    stack<int> st;

    return 0;
}
```

In this example:

* `stack<int>` is a Stack that stores elements of type `int`.
* `st` is the name of the Stack variable.
* A Stack declared this way is initially empty.

We can also use Stack to store other data types:

```cpp
stack<long long> st1;
stack<char> st2;
stack<string> st3;
```

**Note:** In C++, `std::stack` is a **container adaptor**. It provides a LIFO interface rather than exposing all operations of the underlying data structure.

By default, `std::stack<T>` uses `deque<T>` as its underlying container. For most competitive programming problems, we can simply declare `stack<T>` as usual without worrying about this implementation detail.

### 2.2. Commonly used functions

#### a. `push(x)` — Add an element

Add element `x` to the top of the Stack.

```cpp
stack<int> st;

st.push(10);
st.push(20);
st.push(30);
```

After these operations, the Stack looks like this:

```text
        TOP
         |
         V
      +     +
      |  30 |
      +-----+
      |  20 |
      +-----+
      |  10 |
      +-----+
```

#### b. `top()` — Access the top element

Return the element currently at the top of the Stack, but **do not remove it**.

```cpp
cout << st.top(); // 30
```

The Stack still contains all three elements after this operation.

#### c. `pop()` — Remove the top element

Remove the element currently at the top of the Stack.

```cpp
st.pop();
```

After this operation, `30` is removed and `20` becomes the new top element.

**Important:** `pop()` only removes the element; it does not return the removed value. If we need that value, we must call `top()` before removing it:

```cpp
int x = st.top();
st.pop();
```

#### d. `empty()` — Check whether the Stack is empty

Return `true` if the Stack contains no elements; otherwise, return `false`.

```cpp
if (st.empty()) {
    cout << "Stack is empty";
}
```

#### e. `size()` — Get the number of elements

Return the current number of elements in the Stack.

```cpp
cout << st.size();
```

#### f. `emplace()` — Construct an element directly

`emplace()` works similarly to `push()`, but constructs the object directly at the top of the Stack instead of creating a separate object and then inserting it.

For basic data types such as `int`, `push()` is usually enough. `emplace()` is more useful when the Stack stores complex objects.

```cpp
stack<pair<int, int>> st;

st.emplace(2, 5);
st.emplace(3, 7);
```

### 2.3. A complete example

The following program demonstrates how to declare a Stack and use its basic operations:

```cpp
#include <bits/stdc++.h>

using namespace std;

int main() {
    stack<int> st;

    st.push(10);
    st.push(20);
    st.push(30);

    cout << st.top() << '\n';  // 30

    st.pop();

    cout << st.top() << '\n';  // 20
    cout << st.size() << '\n'; // 2

    if (st.empty()) {
        cout << "Empty\n";
    } else {
        cout << "Not empty\n";
    }

    return 0;
}
```

Output:

```text
30
20
2
Not empty
```

### 2.4. Traversing the elements in a Stack

One thing to remember is that `std::stack` **does not support direct traversal with a range-based `for` loop**, and it does not provide indexing like an array or `vector`.

If we want to retrieve the elements one by one, we commonly use a `while` loop together with `top()` and `pop()`:

```cpp
while (!st.empty()) {
    cout << st.top() << ' ';
    st.pop();
}
```

This process retrieves the elements from top to bottom and empties the Stack at the same time.

If we want to traverse the Stack without changing the original one, we can first make a copy:

```cpp
stack<int> temp = st;

while (!temp.empty()) {
    cout << temp.top() << ' ';
    temp.pop();
}
```

In this case, only `temp` is modified; the original `st` remains unchanged.

### 2.5. Some important notes

* **Do not call `top()` or `pop()` when the Stack is empty.** These operations are invalid in that state and may result in undefined behavior.
* If the Stack may be empty, use `empty()` before calling `top()` or `pop()`.
* `pop()` does not return the removed element. If we need its value, store `top()` in a variable first.
* Stack does not support direct indexing such as `st[0]`, nor does it provide `begin()` and `end()`.
* Stack allows duplicate values. It does not automatically sort elements or remove duplicates.

------------------------------------------------------------------------

## 3. Some applications of Stack

Stack appears in many problems. The following are some common applications in competitive programming.

### 3.1. Reversing the order of elements

Because Stack follows the LIFO principle, if we insert elements one by one and then remove them, the order in which we receive them will be reversed.

**Example:** Given the sequence:

```text
10 20 30 40
```

After pushing all elements into the Stack, the order in which they are removed will be:

```text
40 30 20 10
```

Implementation:

```cpp
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;

    stack<int> st;

    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;
        st.push(x);
    }

    while (!st.empty()) {
        cout << st.top() << ' ';
        st.pop();
    }

    cout << '\n';
    return 0;
}
```

For $n$ elements:

* Time: $O(n)$.
* Auxiliary space: $O(n)$.

### 3.2. Checking valid parentheses

This is a very common application of Stack.

**Problem:** Given a string containing only the brackets `(`, `)`, `[`, `]`, `{`, `}`, determine whether the brackets are correctly opened and closed in the right order.

Examples:

| String | Result | Explanation |
|---|---|---|
| `()[]{}` | Valid | All bracket pairs are closed in the correct order. |
| `([{}])` | Valid | The brackets are nested correctly. |
| `([)]` | Invalid | The closing order is incorrect. |
| `((()` | Invalid | Some opening brackets are not closed. |
| `())` | Invalid | There is a closing bracket without a matching opening bracket. |

**Idea:**

* When we encounter an opening bracket `(`, `[` or `{`, push it onto the Stack.
* When we encounter a closing bracket, check the Stack:
  * If the Stack is empty, there is no matching opening bracket, so the string is invalid.
  * If the Stack is not empty, take the opening bracket at the top and check whether it matches the current closing bracket.
* After processing the entire string, if the Stack is empty, all brackets have been matched correctly. Otherwise, some opening brackets remain unclosed.

Implementation:

```cpp
#include <bits/stdc++.h>

using namespace std;

bool isBalanced(const string& s) {
    stack<char> st;

    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        } else {
            if (st.empty()) return false;

            char open = st.top();
            st.pop();

            if (c == ')' && open != '(') return false;
            if (c == ']' && open != '[') return false;
            if (c == '}' && open != '{') return false;
        }
    }

    return st.empty();
}

int main() {
    string s;
    cin >> s;

    cout << (isBalanced(s) ? "YES" : "NO") << '\n';

    return 0;
}
```

**Complexity:**

Let $n$ be the length of the string:

* Time: $O(n)$, because each character is processed exactly once.
* Auxiliary space: $O(n)$ in the worst case, when all characters are opening brackets.

### 3.3. Finding the next greater element to the right (Next Greater Element)

This is an important application of Stack, especially when learning about **Monotonic Stack**.

**Problem:** Given an array of $n$ elements, for each element find the first element to its right that is greater than it. If no such element exists, the answer is `-1`.

Example:

```text
Input:
5
2 1 5 3 4

Output:
5 5 -1 4 -1
```

Explanation:

* For `2`, the first greater element to its right is `5`.
* For `1`, the first greater element to its right is also `5`.
* For `5`, there is no greater element to its right, so the answer is `-1`.
* For `3`, the first greater element to its right is `4`.
* For `4`, there is no greater element to its right, so the answer is `-1`.

**Idea:**

We traverse the array from left to right and use a Stack to store the **indices** of elements whose next greater element has not been found yet.

For each current element `a[i]`:

1. While the Stack is not empty and the element at its top is smaller than `a[i]`, we have found the answer for the index at the top. Set its answer to `a[i]`, then remove that index from the Stack.
2. After processing all smaller elements, push the current index `i` onto the Stack.
3. After traversing the entire array, the indices still in the Stack have no greater element to their right, so their answers remain `-1`.

Implementation:

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 2e5 + 5;

int n;
long long a[N];

vector<long long> nextGreaterElement(long long a[]) {
    vector<long long> ans(n + 5, -1);
    stack<int> st;

    for (int i = 1; i <= n; ++i) {
        while (!st.empty() && a[st.top()] < a[i]) {
            ans[st.top()] = a[i];
            st.pop();
        }

        st.push(i);
    }

    return ans;
}

int main() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
		cin >> a[i];
    }

    vector<long long> ans = nextGreaterElement(a);

    for (long long x : ans) {
        cout << x << ' ';
    }
    cout << '\n';

    return 0;
}
```

**Why is the algorithm $O(n)$?**

Although there is a `while` loop inside the `for` loop, we do not process an element repeatedly:

* Each index is pushed onto the Stack exactly once.
* Each index is removed from the Stack at most once.
* Therefore, the total number of `push()` and `pop()` operations is bounded by a constant multiple of $n$.

Thus:

* Time: $O(n)$.
* Auxiliary space: $O(n)$.

This is the key idea behind Monotonic Stack: use the order of elements in the Stack to discard candidates that are no longer useful.

### 3.4. Other applications

Besides the examples above, Stack is also used in many problems:

* **DFS (Depth-First Search):** Stack can be used to implement DFS without recursion.
* **Expression processing:** It helps with bracket checking, converting expressions, and evaluating infix or postfix expressions.
* **Backtracking and undo operations:** Store previous states or operations so that we can return to them when needed.
* **Call Stack:** Programs use a stack mechanism to manage function calls, especially when recursion is involved.

------------------------------------------------------------------------

## 4. Summary and some important notes

### 4.1. Comparing Stack and Queue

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

### 4.2. Key points to remember

* Stack follows the **LIFO (Last In, First Out)** principle.
* In C++, declare it using `stack<T>`.
* `push()` adds an element, `top()` accesses the top element, and `pop()` removes the top element.
* `pop()` does not return a value. To retrieve the value before removing it, call `top()` first.
* Always check `empty()` before calling `top()` or `pop()` if the Stack may be empty.
* The basic Stack operations have $O(1)$ complexity when using the default underlying container.
* Stack is especially useful for bracket matching, DFS, expression processing, and Monotonic Stack problems.

------------------------------------------------------------------------

## 5. Practice Problems

1. [Valid Parentheses — LeetCode 20](https://leetcode.com/problems/valid-parentheses/)

2. [Longest Regular Bracket Sequence — Codeforces 5C](https://codeforces.com/problemset/problem/5/C)

3. [Nearest Smaller Values — CSES 1645](https://cses.fi/problemset/task/1645/)

4. [Advertisement — CSES 1142](https://cses.fi/problemset/task/1142/)

5. [Smallest on the Stack — SPOJ MINSTACK](https://spoj.com/problems/MINSTACK/)

6. [Largest Rectangle in a Histogram — SPOJ HISTOGRA](https://spoj.com/problems/HISTOGRA/)
