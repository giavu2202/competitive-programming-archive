# Cấu trúc dữ liệu Hàng đợi (Queue)

> **Chủ đề:** Queue · FIFO · BFS · STL   
> **Phiên bản tiếng Anh:** [Queue Data Structure](../../en/data-structures/queue.md)

**Nội dung chính:**
* Queue là gì và nguyên tắc hoạt động của nó.
* Cách sử dụng `std::queue` trong C++.
* Một số ứng dụng quen thuộc của Queue, đặc biệt là duyệt BFS trên đồ thị.

**Quy ước:**
* Các ví dụ sử dụng C++23 và thư viện chuẩn của C++.
* Để dễ theo dõi, ta ưu tiên những ví dụ nhỏ trước khi chuyển sang các ứng dụng thực tế.

------------------------------------------------------------------------

## 1. Queue là gì?

### 1.1. Ý tưởng

**Queue (hàng đợi)** là một cấu trúc dữ liệu tuyến tính hoạt động theo nguyên tắc:

$$
\boxed{\text{FIFO — First In, First Out}}
$$

Có thể hiểu đơn giản: **phần tử được đưa vào trước sẽ được lấy ra trước**.

Hãy tưởng tượng một hàng người đang chờ mua vé. Người đến trước sẽ được phục vụ trước, còn người đến sau phải đứng ở cuối hàng và chờ đến lượt.

Queue cũng hoạt động tương tự:

* Ta thêm phần tử vào **cuối hàng đợi (back)**.
* Ta lấy phần tử ở **đầu hàng đợi (front)** ra trước.
* Không thể tùy ý lấy một phần tử ở giữa Queue.

### 1.2. Cách hoạt động

Giả sử Queue ban đầu rỗng. Ta lần lượt thực hiện:

1. `push(10)`: thêm `10` vào Queue.
2. `push(20)`: thêm `20` vào sau `10`.
3. `push(30)`: thêm `30` vào cuối hàng đợi.
4. `pop()`: lấy `10` ra khỏi Queue.

Trạng thái của Queue sau từng thao tác:

```mermaid
flowchart TD
    A["Queue rỗng"] -->|"push(10)"| B["Front: 10"]
    B -->|"push(20)"| C["Front: 10 · Back: 20"]
    C -->|"push(30)"| D["Front: 10 · Back: 30"]
    D -->|"pop()"| E["Front: 20 · Back: 30"]
```

Có thể hình dung Queue sau khi thêm ba phần tử như sau:

```text
 FRONT                    BACK
   |                       |
   v                       v
+------+    +------+    +------+
|  10  | -- |  20  | -- |  30  |
+------+    +------+    +------+
```

Sau khi gọi `pop()`, phần tử `10` bị loại bỏ. Phần tử `20` trở thành phần tử ở đầu Queue.

### 1.3. Các thao tác cơ bản

Một Queue thường có những thao tác sau:

| Thao tác | Ý nghĩa |
|---|---|
| `push(x)` | Thêm phần tử `x` vào cuối Queue. |
| `pop()` | Xóa phần tử ở đầu Queue. |
| `front()` | Truy cập phần tử ở đầu Queue, không xóa nó. |
| `back()` | Truy cập phần tử ở cuối Queue, không xóa nó. |
| `empty()` | Kiểm tra Queue có đang rỗng hay không. |
| `size()` | Trả về số lượng phần tử hiện có trong Queue. |

Ví dụ, với Queue đang chứa `10, 20, 30` theo thứ tự từ đầu đến cuối:

| Thao tác | Kết quả | Queue sau thao tác |
|---|---|---|
| `front()` | `10` | `10, 20, 30` |
| `back()` | `30` | `10, 20, 30` |
| `pop()` | Không trả về giá trị | `20, 30` |
| `push(40)` | Thêm `40` | `20, 30, 40` |
| `size()` | `3` | `20, 30, 40` |

### 1.4. Độ phức tạp

| Thao tác | Độ phức tạp |
|---|---:|
| `push(x)` | $O(1)$ |
| `pop()` | $O(1)$ |
| `front()` | $O(1)$ |
| `back()` | $O(1)$ |
| `empty()` | $O(1)$ |
| `size()` | $O(1)$ |

------------------------------------------------------------------------

## 2. Sử dụng Queue trong C++

### 2.1. Khai báo

Cách khai báo cơ bản:

```cpp
#include <bits/stdc++.h>

using namespace std;

int main() {
    queue<int> q;

    return 0;
}
```

Trong đó:

* `queue<int>` là Queue lưu các phần tử có kiểu `int`.
* `q` là tên biến Queue.
* Queue ban đầu rỗng sau khi được khai báo theo cách trên.

Ta cũng có thể sử dụng Queue để lưu các kiểu dữ liệu khác:

```cpp
queue<long long> q1;
queue<char> q2;
queue<string> q3;
queue<pair<int, int>> q4;
```

**Lưu ý:** Trong C++, `std::queue` là một **container adaptor** (bộ điều hợp container). Nó cung cấp giao diện làm việc theo nguyên tắc FIFO, thay vì cho phép sử dụng mọi thao tác của cấu trúc dữ liệu bên dưới.

Mặc định, `std::queue<T>` sử dụng `deque<T>` làm container bên dưới. Trong hầu hết bài toán lập trình thi đấu, ta chỉ cần khai báo `queue<T>` như bình thường, không cần quan tâm đến chi tiết này.

### 2.2. Các hàm thường dùng

#### a. `push(x)` — Thêm phần tử

Thêm phần tử `x` vào cuối Queue.

```cpp
queue<int> q;

q.push(10);
q.push(20);
q.push(30);
```

Sau các lệnh trên, phần tử `10` nằm ở đầu Queue, còn `30` nằm ở cuối Queue.

#### b. `front()` — Truy cập phần tử ở đầu

Trả về phần tử đang nằm ở đầu Queue, nhưng **không xóa phần tử đó**.

```cpp
cout << q.front(); // 10
```

Sau lệnh trên, Queue vẫn giữ nguyên ba phần tử.

#### c. `back()` — Truy cập phần tử ở cuối

Trả về phần tử đang nằm ở cuối Queue, nhưng **không xóa phần tử đó**.

```cpp
cout << q.back(); // 30
```

#### d. `pop()` — Xóa phần tử ở đầu

Xóa phần tử đang nằm ở đầu Queue.

```cpp
q.pop();
```

Sau lệnh này, phần tử `10` bị xóa và `20` trở thành phần tử ở đầu.

**Lưu ý quan trọng:** `pop()` chỉ xóa phần tử, không trả về giá trị vừa bị xóa. Nếu muốn lấy giá trị trước khi xóa, ta phải gọi `front()` trước:

```cpp
int x = q.front();
q.pop();
```

#### e. `empty()` — Kiểm tra Queue rỗng

Trả về `true` nếu Queue không có phần tử nào, ngược lại trả về `false`.

```cpp
if (q.empty()) {
    cout << "Queue is empty";
}
```

#### f. `size()` — Lấy số lượng phần tử

Trả về số lượng phần tử hiện có trong Queue.

```cpp
cout << q.size();
```

#### g. `emplace()` — Thêm phần tử trực tiếp

`emplace()` có chức năng tương tự `push()`, nhưng tạo đối tượng trực tiếp trong Queue thay vì phải tạo một đối tượng riêng rồi đưa vào.

Hàm này hữu ích khi Queue lưu các đối tượng phức tạp, chẳng hạn `pair`:

```cpp
queue<pair<int, int>> q;

q.emplace(2, 5);
q.emplace(3, 7);
```

### 2.3. Ví dụ tổng hợp

Đoạn chương trình dưới đây minh họa cách khai báo Queue và sử dụng các thao tác cơ bản:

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

Kết quả:

```text
10
30
20
2
Not empty
```

### 2.4. Duyệt các phần tử trong Queue

Một điểm cần nhớ là `std::queue` **không hỗ trợ duyệt trực tiếp bằng vòng lặp `for-each`**, cũng không có chỉ số như mảng hoặc `vector`.

Nếu muốn lấy lần lượt tất cả phần tử, ta thường sử dụng `while` kết hợp với `front()` và `pop()`:

```cpp
while (!q.empty()) {
    cout << q.front() << ' ';
    q.pop();
}
```

Quá trình này sẽ lấy các phần tử theo thứ tự từ đầu đến cuối, đồng thời làm Queue rỗng.

Nếu muốn duyệt mà vẫn giữ nguyên Queue ban đầu, ta có thể sao chép nó sang một Queue tạm:

```cpp
queue<int> temp = q;

while (!temp.empty()) {
    cout << temp.front() << ' ';
    temp.pop();
}
```

Khi đó, chỉ có `temp` bị thay đổi, còn `q` vẫn được giữ nguyên.

### 2.5. Một số lưu ý khi sử dụng

* **Không gọi `front()`, `back()` hoặc `pop()` khi Queue đang rỗng.** Đây là thao tác không hợp lệ và có thể dẫn đến hành vi không xác định (undefined behavior).
* Muốn kiểm tra Queue có phần tử hay không, hãy dùng `empty()` trước khi truy cập hoặc xóa phần tử.
* `pop()` không trả về giá trị; nếu cần sử dụng phần tử ở đầu, hãy gọi `front()` trước.
* Queue không hỗ trợ truy cập trực tiếp bằng chỉ số như `q[0]`, cũng không hỗ trợ `begin()` và `end()`.
* Queue cho phép lưu các giá trị trùng nhau. Nó không tự động sắp xếp hoặc loại bỏ phần tử trùng lặp.

------------------------------------------------------------------------

## 3. Một số ứng dụng của Queue

Queue xuất hiện trong nhiều bài toán cần xử lý theo thứ tự hoặc duyệt các trạng thái theo từng lớp. Một ứng dụng rất quan trọng của Queue trong lập trình thi đấu là **BFS (Breadth-First Search)**.

### 3.1. Mô phỏng hàng đợi

Queue phù hợp với những bài toán mô phỏng quá trình xử lý lần lượt các đối tượng.

Ví dụ, giả sử có một hàng người đang chờ được phục vụ. Mỗi người đến sẽ đứng ở cuối hàng. Khi một người được phục vụ, người ở đầu hàng sẽ rời đi.

Ta có thể mô phỏng quá trình này bằng:

* `push(x)`: người `x` đến và đứng vào cuối hàng.
* `front()`: xem người đang đứng đầu hàng.
* `pop()`: phục vụ người ở đầu hàng và đưa người đó ra khỏi hàng.

Nhờ nguyên tắc FIFO, thứ tự xử lý luôn được giữ đúng theo thứ tự đến.

### 3.2. Duyệt BFS trên đồ thị

**BFS (Breadth-First Search — Duyệt theo chiều rộng)** là thuật toán duyệt đồ thị theo từng lớp khoảng cách, bắt đầu từ một đỉnh nguồn.

Ý tưởng:

1. Đưa đỉnh bắt đầu vào Queue và đánh dấu đã thăm.
2. Lấy đỉnh ở đầu Queue ra để xử lý.
3. Duyệt các đỉnh kề chưa được thăm, đánh dấu chúng và đưa vào cuối Queue.
4. Tiếp tục cho đến khi Queue rỗng.

Vì các đỉnh được đưa vào Queue theo thứ tự phát hiện, BFS sẽ xử lý các đỉnh gần nguồn trước, sau đó mới đến các đỉnh xa hơn.

Có thể hình dung quá trình duyệt theo từng lớp như sau:

```mermaid
flowchart TD
    A["Nguồn: s<br/>Khoảng cách 0"] --> B["Các đỉnh cách s một cạnh<br/>Khoảng cách 1"]
    B --> C["Các đỉnh cách s hai cạnh<br/>Khoảng cách 2"]
    C --> D["Các đỉnh ở lớp tiếp theo<br/>Khoảng cách 3"]
```

**Ứng dụng quan trọng:** Với đồ thị không trọng số (hoặc mọi cạnh có cùng trọng số), BFS có thể tìm được số cạnh ít nhất từ đỉnh nguồn đến các đỉnh còn lại.

Cài đặt BFS tìm khoảng cách từ đỉnh nguồn `s` đến tất cả các đỉnh trong đồ thị vô hướng:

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

**Giải thích:**

* `adj[u]` lưu danh sách các đỉnh kề với đỉnh `u`.
* `dist[v] = -1` nghĩa là đỉnh `v` chưa được thăm.
* Khi tìm thấy một đỉnh mới `v`, ta đặt `dist[v] = dist[u] + 1` rồi đưa `v` vào Queue.
* Mỗi đỉnh chỉ được đưa vào Queue một lần vì ta đánh dấu nó ngay khi phát hiện.

Nếu một đỉnh không thể đi đến từ `s`, giá trị `dist` của đỉnh đó vẫn là `-1`.

**Độ phức tạp:**

Với đồ thị có $n$ đỉnh và $m$ cạnh:

* Thời gian: $O(n+m)$ khi sử dụng danh sách kề.
* Bộ nhớ phụ: $O(n)$ cho Queue và mảng khoảng cách, chưa tính phần lưu đồ thị.

### 3.3. Một số ứng dụng khác

Ngoài mô phỏng hàng đợi và BFS, Queue còn được sử dụng trong nhiều bài toán:

* **Duyệt cây theo từng mức (Level Order Traversal):** Xử lý các nút của cây theo thứ tự từ trên xuống dưới, từ trái sang phải.
* **Tìm đường đi ngắn nhất trên lưới:** BFS sử dụng Queue để duyệt các ô theo khoảng cách từ ô bắt đầu.
* **Lan truyền theo từng bước:** Ví dụ tìm thời gian để một trạng thái lan đến tất cả vị trí có thể tiếp cận.
* **Mô phỏng hệ thống:** Xử lý yêu cầu, tác vụ hoặc sự kiện theo thứ tự đến.

------------------------------------------------------------------------

## 4. Phân biệt Queue với một số cấu trúc dữ liệu khác

### 4.1. Queue và Stack

Stack và Queue đều là cấu trúc dữ liệu tuyến tính, nhưng khác nhau ở thứ tự lấy phần tử ra.

| Tiêu chí | Stack | Queue |
|---|---|---|
| Nguyên tắc | LIFO — Vào sau, ra trước | FIFO — Vào trước, ra trước |
| Thêm phần tử | `push()` ở đỉnh | `push()` ở cuối |
| Lấy phần tử | `pop()` ở đỉnh | `pop()` ở đầu |
| Truy cập | `top()` | `front()` và `back()` |

Có thể hiểu đơn giản:

* **Stack:** Phần tử vào sau cùng sẽ được lấy ra trước.
* **Queue:** Phần tử vào trước sẽ được lấy ra trước.

### 4.2. Queue và Priority Queue

Queue thông thường xử lý phần tử theo thứ tự đến trước – ra trước (FIFO).

Trong khi đó, `priority_queue` xử lý phần tử theo **độ ưu tiên**. Với `priority_queue` mặc định trong C++, phần tử lớn nhất nằm ở `top()` và được lấy ra trước.

Vì vậy, nếu bài toán yêu cầu xử lý theo thứ tự đến, hãy nghĩ đến Queue. Nếu bài toán yêu cầu luôn lấy phần tử có giá trị hoặc độ ưu tiên lớn nhất/nhỏ nhất, hãy cân nhắc `priority_queue`.

------------------------------------------------------------------------

## 5. Bài tập áp dụng

1. [Jzzhu and Children — Codeforces 450A](https://codeforces.com/problemset/problem/450/A)

2. [Labyrinth — CSES 1193](https://cses.fi/problemset/task/1193/)

3. [Message Route — CSES 1667](https://cses.fi/problemset/task/1667/)

4. [Number of Recent Calls - LeetCode 933](https://leetcode.com/problems/number-of-recent-calls/description/)

5. [Time Needed to Buy Tickets - LeetCode 2073](https://leetcode.com/problems/time-needed-to-buy-tickets/description/)

6. [Huyền thoại Lục Vân Tiên - VNOJ mink](https://oj.vnoi.info/problem/mink)
