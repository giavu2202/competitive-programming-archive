# Cấu trúc dữ liệu Ngăn xếp (Stack)

> **Chủ đề:** Stack · LIFO · STL                                 
> **Phiên bản tiếng Anh:** [Stack Data Structure](../../en/data-structures/stack.md)

**Nội dung chính:**
* Stack là gì và nguyên tắc hoạt động của nó.
* Cách sử dụng `std::stack` trong C++.
* Một số ứng dụng quen thuộc của Stack trong lập trình thi đấu.

**Quy ước:**
* Các ví dụ sử dụng C++23 và thư viện chuẩn của C++.
* Để dễ theo dõi, ta ưu tiên những ví dụ nhỏ trước khi chuyển sang các ứng dụng thực tế.

------------------------------------------------------------------------

## 1. Stack là gì?

### 1.1. Ý tưởng

**Stack (ngăn xếp)** là một cấu trúc dữ liệu tuyến tính hoạt động theo nguyên tắc:

$$
\boxed{\text{LIFO — Last In, First Out}}
$$

Có thể hiểu đơn giản: **phần tử được đưa vào sau cùng sẽ được lấy ra trước tiên**.

Hãy tưởng tượng một chồng đĩa được xếp lên nhau. Khi muốn lấy một chiếc đĩa, ta thường lấy chiếc ở trên cùng trước, chứ không thể tùy ý rút một chiếc ở giữa chồng đĩa.

Stack cũng hoạt động tương tự:

* Ta chỉ thêm phần tử vào **đỉnh (top)** của Stack.
* Ta chỉ lấy phần tử ở **đỉnh (top)** ra khỏi Stack.
* Không thể truy cập trực tiếp một phần tử bất kỳ ở giữa Stack như khi sử dụng mảng hoặc `vector`.

### 1.2. Cách hoạt động

Giả sử Stack ban đầu rỗng. Ta lần lượt thực hiện:

1. `push(10)`: thêm `10` vào Stack.
2. `push(20)`: thêm `20` lên trên `10`.
3. `push(30)`: thêm `30` lên trên cùng.
4. `pop()`: lấy `30` ra khỏi Stack.

Trạng thái của Stack sau từng thao tác:

```mermaid
flowchart TD
    A["Stack rỗng"] -->|"push(10)"| B["Top: 10"]
    B -->|"push(20)"| C["Top: 20, dưới: 10"]
    C -->|"push(30)"| D["Top: 30, dưới: 20, 10"]
    D -->|"pop()"| E["Top: 20, dưới: 10"]
```

Ta có thể minh họa Stack sau khi thêm ba phần tử như sau:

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

Sau khi gọi `pop()`, phần tử `30` bị loại bỏ và `20` trở thành phần tử ở đỉnh Stack.

### 1.3. Các thao tác cơ bản

Một Stack thường có những thao tác sau:

| Thao tác | Ý nghĩa |
|---|---|
| `push(x)` | Thêm phần tử `x` vào đỉnh Stack. |
| `pop()` | Xóa phần tử ở đỉnh Stack. |
| `top()` | Truy cập phần tử ở đỉnh Stack, không xóa nó. |
| `empty()` | Kiểm tra Stack có đang rỗng hay không. |
| `size()` | Trả về số lượng phần tử hiện có trong Stack. |

Ví dụ, với Stack đang chứa `10, 20, 30` (trong đó `30` nằm trên cùng):

| Thao tác | Kết quả | Stack sau thao tác (đáy → đỉnh) |
|---|---|---|
| `top()` | `30` | `10, 20, 30` |
| `pop()` | Không trả về giá trị | `10, 20` |
| `top()` | `20` | `10, 20` |
| `push(40)` | Thêm `40` | `10, 20, 40` |
| `size()` | `3` | `10, 20, 40` |

### 1.4. Độ phức tạp

| Thao tác | Độ phức tạp |
|---|---:|
| `push(x)` | $O(1)$ |
| `pop()` | $O(1)$ |
| `top()` | $O(1)$ |
| `empty()` | $O(1)$ |
| `size()` | $O(1)$ |

------------------------------------------------------------------------

## 2. Sử dụng Stack trong C++

### 2.1. Khai báo

Trong C++, Stack được cung cấp thông qua thư viện `<stack>`.

Cách khai báo cơ bản:

```cpp
#include <bits/stdc++.h>

using namespace std;

int main() {
    stack<int> st;

    return 0;
}
```

Trong đó:

* `stack<int>` là Stack lưu các phần tử có kiểu `int`.
* `st` là tên biến Stack.
* Stack ban đầu luôn rỗng sau khi được khai báo theo cách trên.

Ta cũng có thể sử dụng Stack để lưu các kiểu dữ liệu khác:

```cpp
stack<long long> st1;
stack<char> st2;
stack<string> st3;
```

**Lưu ý:** Trong C++, `std::stack` là một **container adaptor** (bộ điều hợp container). Nó cung cấp giao diện làm việc theo nguyên tắc LIFO, thay vì cho phép sử dụng mọi thao tác của cấu trúc dữ liệu bên dưới.

Mặc định, `std::stack<T>` sử dụng `deque<T>` làm container bên dưới. Trong hầu hết bài toán lập trình thi đấu, ta chỉ cần khai báo `stack<T>` như bình thường, không cần quan tâm đến chi tiết này.

### 2.2. Các hàm thường dùng

#### a. `push(x)` — Thêm phần tử

Thêm phần tử `x` vào đỉnh Stack.

```cpp
stack<int> st;

st.push(10);
st.push(20);
st.push(30);
```

Sau các lệnh trên, Stack có dạng:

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

#### b. `top()` — Lấy giá trị ở đỉnh

Trả về phần tử đang nằm ở đỉnh Stack, nhưng **không xóa phần tử đó**.

```cpp
cout << st.top(); // 30
```

Sau lệnh trên, Stack vẫn giữ nguyên ba phần tử.

#### c. `pop()` — Xóa phần tử ở đỉnh

Xóa phần tử đang nằm ở đỉnh Stack.

```cpp
st.pop();
```

Sau lệnh này, phần tử `30` bị xóa và `20` trở thành phần tử ở đỉnh.

**Lưu ý quan trọng:** `pop()` chỉ xóa phần tử, không trả về giá trị vừa bị xóa. Nếu muốn lấy giá trị trước khi xóa, ta phải gọi `top()` trước:

```cpp
int x = st.top();
st.pop();
```

#### d. `empty()` — Kiểm tra Stack rỗng

Trả về `true` nếu Stack không có phần tử nào, ngược lại trả về `false`.

```cpp
if (st.empty()) {
    cout << "Stack is empty";
}
```

#### e. `size()` — Lấy số lượng phần tử

Trả về số lượng phần tử hiện có trong Stack.

```cpp
cout << st.size();
```

#### f. `emplace()` — Thêm phần tử trực tiếp

`emplace()` có chức năng tương tự `push()`, nhưng tạo đối tượng trực tiếp ở đỉnh Stack thay vì phải tạo một đối tượng riêng rồi đưa vào.

Với các kiểu dữ liệu cơ bản như `int`, ta thường chỉ cần dùng `push()`. `emplace()` sẽ hữu ích hơn khi Stack lưu các đối tượng phức tạp.

```cpp
stack<pair<int, int>> st;

st.emplace(2, 5);
st.emplace(3, 7);
```

### 2.3. Ví dụ tổng hợp

Đoạn chương trình dưới đây minh họa cách khai báo Stack và sử dụng các thao tác cơ bản:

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

Kết quả:

```text
30
20
2
Not empty
```

### 2.4. Duyệt các phần tử trong Stack

Một điểm cần nhớ là `std::stack` **không hỗ trợ duyệt trực tiếp bằng vòng lặp `for-each`**, cũng không có chỉ số như mảng hoặc `vector`.

Nếu muốn lấy lần lượt tất cả phần tử, ta thường sử dụng `while` kết hợp với `top()` và `pop()`:

```cpp
while (!st.empty()) {
    cout << st.top() << ' ';
    st.pop();
}
```

Quá trình này sẽ lấy các phần tử theo thứ tự từ đỉnh xuống đáy, đồng thời làm Stack rỗng.

Nếu muốn duyệt mà vẫn giữ nguyên Stack ban đầu, ta có thể sao chép nó sang một Stack tạm:

```cpp
stack<int> temp = st;

while (!temp.empty()) {
    cout << temp.top() << ' ';
    temp.pop();
}
```

Khi đó, chỉ có `temp` bị thay đổi, còn `st` vẫn được giữ nguyên.

### 2.5. Một số lưu ý khi sử dụng

* **Không gọi `top()` hoặc `pop()` khi Stack đang rỗng.** Đây là thao tác không hợp lệ và có thể dẫn đến hành vi không xác định (undefined behavior).
* Muốn kiểm tra Stack có phần tử hay không, hãy dùng `empty()` trước khi gọi `top()` hoặc `pop()`.
* `pop()` không trả về phần tử bị xóa. Nếu cần sử dụng giá trị đó, hãy lưu `top()` vào một biến trước.
* Stack không hỗ trợ truy cập trực tiếp bằng chỉ số như `st[0]`, cũng không hỗ trợ `begin()` và `end()`.
* Stack cho phép lưu các giá trị trùng nhau. Nó không tự động sắp xếp hoặc loại bỏ phần tử trùng lặp.

------------------------------------------------------------------------

## 3. Một số ứng dụng của Stack

Stack xuất hiện trong rất nhiều bài toán. Dưới đây là một số ứng dụng quen thuộc và thường gặp trong lập trình thi đấu.

### 3.1. Đảo ngược thứ tự phần tử

Vì Stack hoạt động theo nguyên tắc LIFO, nếu ta đưa lần lượt các phần tử vào Stack rồi lấy chúng ra, thứ tự nhận được sẽ bị đảo ngược.

**Ví dụ:** Cho dãy:

```text
10 20 30 40
```

Sau khi đưa tất cả phần tử vào Stack, thứ tự lấy ra sẽ là:

```text
40 30 20 10
```

Cài đặt:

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

Với $n$ phần tử:

* Thời gian: $O(n)$.
* Bộ nhớ phụ: $O(n)$.

### 3.2. Kiểm tra dấu ngoặc hợp lệ

Đây là một ứng dụng rất quen thuộc của Stack.

**Bài toán:** Cho một xâu chỉ gồm các dấu ngoặc `(`, `)`, `[`, `]`, `{`, `}`. Hãy kiểm tra xem các dấu ngoặc có được đóng mở đúng thứ tự hay không.

Ví dụ:

| Xâu | Kết quả | Giải thích |
|---|---|---|
| `()[]{}` | Hợp lệ | Các cặp ngoặc được đóng đúng thứ tự. |
| `([{}])` | Hợp lệ | Các cặp ngoặc lồng nhau đúng cách. |
| `([)]` | Không hợp lệ | Thứ tự đóng ngoặc bị sai. |
| `((()` | Không hợp lệ | Còn dấu ngoặc mở chưa được đóng. |
| `())` | Không hợp lệ | Có dấu ngoặc đóng nhưng không có dấu mở tương ứng. |

**Ý tưởng:**

* Khi gặp dấu ngoặc mở `(`, `[` hoặc `{`, ta đưa nó vào Stack.
* Khi gặp dấu ngoặc đóng, ta kiểm tra Stack:
  * Nếu Stack đang rỗng, nghĩa là không có dấu ngoặc mở tương ứng, nên xâu không hợp lệ.
  * Nếu Stack không rỗng, lấy dấu ngoặc ở đỉnh ra và kiểm tra xem nó có khớp với dấu ngoặc đóng hiện tại hay không.
* Sau khi duyệt hết xâu, nếu Stack rỗng thì tất cả dấu ngoặc đã được ghép cặp hợp lệ. Ngược lại, vẫn còn dấu ngoặc mở chưa được đóng.

Cài đặt:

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

**Độ phức tạp:**

Với $n$ là độ dài xâu:

* Thời gian: $O(n)$, vì mỗi ký tự được duyệt đúng một lần.
* Bộ nhớ phụ: $O(n)$ trong trường hợp xấu nhất, khi tất cả ký tự đều là dấu ngoặc mở.

### 3.3. Tìm phần tử lớn hơn gần nhất bên phải (Next Greater Element)

Đây là một ứng dụng quan trọng của Stack, đặc biệt khi học đến **Stack đơn điệu (Monotonic Stack)**.

**Bài toán:** Cho một mảng gồm $n$ phần tử. Với mỗi phần tử, hãy tìm phần tử đầu tiên ở bên phải có giá trị lớn hơn nó. Nếu không tồn tại, kết quả là `-1`.

Ví dụ:

```text
Input:
5
2 1 5 3 4

Output:
5 5 -1 4 -1
```

Giải thích:

* Với `2`, phần tử lớn hơn đầu tiên ở bên phải là `5`.
* Với `1`, phần tử lớn hơn đầu tiên ở bên phải cũng là `5`.
* Với `5`, không có phần tử nào bên phải lớn hơn `5`, nên kết quả là `-1`.
* Với `3`, phần tử lớn hơn đầu tiên ở bên phải là `4`.
* Với `4`, không có phần tử nào bên phải lớn hơn `4`, nên kết quả là `-1`.

**Ý tưởng:**

Ta duyệt mảng từ trái sang phải và sử dụng Stack để lưu **chỉ số** của những phần tử chưa tìm được phần tử lớn hơn ở bên phải.

Với mỗi phần tử hiện tại `a[i]`:

1. Trong khi Stack không rỗng và phần tử ở đỉnh Stack nhỏ hơn `a[i]`, ta đã tìm được đáp án cho chỉ số ở đỉnh. Gán đáp án đó bằng `a[i]`, sau đó loại chỉ số vừa xử lý khỏi Stack.
2. Sau khi xử lý xong các phần tử nhỏ hơn, đưa chỉ số `i` hiện tại vào Stack.
3. Sau khi duyệt hết mảng, những chỉ số còn lại trong Stack không có phần tử lớn hơn ở bên phải, nên đáp án của chúng giữ nguyên là `-1`.

Cài đặt:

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

**Vì sao thuật toán chỉ cần $O(n)$?**

Mặc dù bên trong có vòng `while`, ta không cần xét lại một phần tử nhiều lần:

* Mỗi chỉ số được đưa vào Stack đúng một lần.
* Mỗi chỉ số bị lấy ra khỏi Stack nhiều nhất một lần.
* Vì vậy, tổng số lần `push()` và `pop()` không vượt quá một hằng số nhân với $n$.

Do đó:

* Thời gian: $O(n)$.
* Bộ nhớ phụ: $O(n)$.

Đây chính là ý tưởng quan trọng của Stack đơn điệu: tận dụng thứ tự của các phần tử trong Stack để loại bỏ những ứng viên không còn cần thiết.

### 3.4. Một số ứng dụng khác

Ngoài các ví dụ trên, Stack còn được sử dụng trong nhiều bài toán:

* **Duyệt đồ thị DFS (Depth-First Search):** Có thể sử dụng Stack để triển khai DFS không đệ quy.
* **Xử lý biểu thức:** Hỗ trợ kiểm tra ngoặc, chuyển đổi hoặc tính toán biểu thức trung tố, hậu tố.
* **Quay lui và hoàn tác:** Lưu các trạng thái hoặc thao tác trước đó để có thể quay lại khi cần.
* **Ngăn xếp lời gọi hàm (Call Stack):** Chương trình sử dụng cơ chế ngăn xếp để quản lý các lời gọi hàm, đặc biệt là khi sử dụng đệ quy.

------------------------------------------------------------------------

## 4. Tổng kết và một số lưu ý

### 4.1. Phân biệt Stack và Queue

Stack và Queue đều là cấu trúc dữ liệu tuyến tính, nhưng khác nhau ở thứ tự lấy phần tử ra.

| Tiêu chí     | Stack                    | Queue                      |
| ------------ | ------------------------ | -------------------------- |
| Nguyên tắc   | LIFO — Vào sau, ra trước | FIFO — Vào trước, ra trước |
| Thêm phần tử | `push()` ở đỉnh          | `push()` ở cuối            |
| Lấy phần tử  | `pop()` ở đỉnh           | `pop()` ở đầu              |
| Truy cập     | `top()`                  | `front()` và `back()`      |

Có thể hiểu đơn giản:

* **Stack:** Phần tử vào sau cùng sẽ được lấy ra trước.
* **Queue:** Phần tử vào trước sẽ được lấy ra trước.

### 4.2. Những điều cần nhớ

* Stack hoạt động theo nguyên tắc **LIFO (Last In, First Out)**.
* Trong C++, khai báo bằng `stack<T>`.
* `push()` thêm phần tử, `top()` truy cập phần tử ở đỉnh, `pop()` xóa phần tử ở đỉnh.
* `pop()` không trả về giá trị; muốn lấy giá trị trước khi xóa, hãy gọi `top()` trước.
* Luôn kiểm tra `empty()` trước khi gọi `top()` hoặc `pop()` nếu Stack có thể đang rỗng.
* Các thao tác cơ bản của Stack có độ phức tạp $O(1)$ khi sử dụng container mặc định.
* Stack đặc biệt hữu ích trong các bài toán ngoặc hợp lệ, DFS, xử lý biểu thức và Stack đơn điệu.

------------------------------------------------------------------------

## 5. Bài tập áp dụng

1. [Valid Parentheses - LeetCode 20](https://leetcode.com/problems/valid-parentheses/)

2. [Longest Regular Bracket Sequence - Codeforces 5C](https://codeforces.com/problemset/problem/5/C)

3. [Nearest Smaller Values - CSES 1645](https://cses.fi/problemset/task/1645/)

4. [Advertisement - CSES 1142](https://cses.fi/problemset/task/1142/)

5. [Smallest on the Stack - SPOJ MINSTACK](https://spoj.com/problems/MINSTACK/) 

6. [Largest Rectangle in a Histogram - SPOJ HISTOGRA](https://spoj.com/problems/HISTOGRA/)
