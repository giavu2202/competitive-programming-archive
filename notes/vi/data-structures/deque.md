# Cấu trúc dữ liệu Hàng đợi hai đầu (Deque)

> **Chủ đề:** Deque · Monotonic Deque · STL            
> **Phiên bản tiếng Anh:** [Deque Data Structure](../../en/data-structures/deque.md)

**Nội dung chính:**
* Deque là gì và điểm khác biệt so với Queue thông thường.
* Cách sử dụng `std::deque` trong C++.
* Một số ứng dụng quan trọng của Deque, đặc biệt là cửa sổ trượt và 0-1 BFS.

**Quy ước:**
* Các ví dụ sử dụng C++23 và thư viện chuẩn của C++.
* Để dễ theo dõi, ta ưu tiên những ví dụ nhỏ trước khi chuyển sang các ứng dụng thực tế.

------------------------------------------------------------------------

## 1. Deque là gì?

### 1.1. Ý tưởng

**Deque (Double-Ended Queue — hàng đợi hai đầu)** là một cấu trúc dữ liệu cho phép thêm và xóa phần tử ở **cả đầu lẫn cuối**.

Nếu Queue thông thường chỉ thêm ở cuối và lấy ở đầu, thì Deque linh hoạt hơn:

* Thêm phần tử vào đầu hoặc cuối.
* Xóa phần tử ở đầu hoặc cuối.
* Truy cập phần tử ở hai đầu.
* Với `std::deque` trong C++, ta còn có thể truy cập phần tử bằng chỉ số.

Có thể hình dung Deque như một hàng đợi mà ta có thể thao tác ở cả hai phía:

```text
 FRONT                    BACK
   |                       |
   v                       v
+------+    +------+    +------+
|  10  | -> |  20  | -> |  30  |
+------+    +------+    +------+
```

### 1.2. Cách hoạt động

Giả sử Deque ban đầu rỗng. Ta lần lượt thực hiện:

1. `push_back(20)`: thêm `20` vào cuối.
2. `push_front(10)`: thêm `10` vào đầu.
3. `push_back(30)`: thêm `30` vào cuối.
4. `pop_front()`: xóa phần tử ở đầu.
5. `pop_back()`: xóa phần tử ở cuối.

Trạng thái của Deque sau từng thao tác:

```mermaid
flowchart TD
    A["Deque rỗng"] -->|"push_back(20)"| B["20"]
    B -->|"push_front(10)"| C["10 · 20"]
    C -->|"push_back(30)"| D["10 · 20 · 30"]
    D -->|"pop_front()"| E["20 · 30"]
    E -->|"pop_back()"| F["20"]
```

Điểm quan trọng là ta không bị giới hạn thứ tự thêm và xóa như Queue hay Stack. Tùy bài toán, ta có thể chọn thao tác ở đầu hoặc cuối cho phù hợp.

### 1.3. Các thao tác cơ bản

Một Deque thường có những thao tác sau:

| Thao tác | Ý nghĩa |
|---|---|
| `push_front(x)` | Thêm phần tử `x` vào đầu Deque. |
| `push_back(x)` | Thêm phần tử `x` vào cuối Deque. |
| `pop_front()` | Xóa phần tử ở đầu Deque. |
| `pop_back()` | Xóa phần tử ở cuối Deque. |
| `front()` | Truy cập phần tử ở đầu, không xóa nó. |
| `back()` | Truy cập phần tử ở cuối, không xóa nó. |
| `empty()` | Kiểm tra Deque có rỗng hay không. |
| `size()` | Trả về số lượng phần tử hiện có. |

Ngoài ra, `std::deque` còn hỗ trợ truy cập phần tử bằng chỉ số như mảng hoặc `vector`:

* `dq[i]`: truy cập phần tử ở vị trí `i`, không kiểm tra giới hạn.
* `dq.at(i)`: truy cập phần tử ở vị trí `i`, có kiểm tra giới hạn.

### 1.4. Độ phức tạp

| Thao tác | Độ phức tạp |
|---|---:|
| `push_front(x)` | $O(1)$ |
| `push_back(x)` | $O(1)$ |
| `pop_front()` | $O(1)$ |
| `pop_back()` | $O(1)$ |
| `front()`, `back()` | $O(1)$ |
| `dq[i]`, `dq.at(i)` | $O(1)$ |
| `empty()`, `size()` | $O(1)$ |
| Chèn hoặc xóa ở giữa | $O(n)$ |

------------------------------------------------------------------------

## 2. Sử dụng Deque trong C++

### 2.1. Khai báo

Cách khai báo cơ bản:

```cpp
#include <bits/stdc++.h>

using namespace std;

int main() {
    deque<int> dq;

    return 0;
}
```

Trong đó:

* `deque<int>` là Deque lưu các phần tử có kiểu `int`.
* `dq` là tên biến Deque.
* Deque ban đầu rỗng sau khi được khai báo theo cách trên.

Ta cũng có thể sử dụng Deque để lưu các kiểu dữ liệu khác:

```cpp
deque<long long> dq1;
deque<char> dq2;
deque<string> dq3;
deque<pair<int, int>> dq4;
```

**Lưu ý:** Khác với `std::queue`, `std::deque` là một **sequence container** (container tuần tự). Nó hỗ trợ truy cập ngẫu nhiên, iterator và nhiều thao tác trực tiếp trên các phần tử.

### 2.2. Các hàm thường dùng

#### a. `push_back(x)` — Thêm phần tử vào cuối

```cpp
deque<int> dq;

dq.push_back(10);
dq.push_back(20);
```

Deque lúc này chứa `10, 20`, trong đó `10` ở đầu và `20` ở cuối.

#### b. `push_front(x)` — Thêm phần tử vào đầu

```cpp
dq.push_front(5);
```

Deque lúc này chứa `5, 10, 20`.

#### c. `pop_front()` — Xóa phần tử ở đầu

```cpp
dq.pop_front();
```

Phần tử `5` bị xóa. Deque còn `10, 20`.

#### d. `pop_back()` — Xóa phần tử ở cuối

```cpp
dq.pop_back();
```

Phần tử `20` bị xóa. Deque còn `10`.

#### e. `front()` và `back()` — Truy cập hai đầu

Hai hàm này trả về phần tử ở đầu và cuối Deque, nhưng không xóa phần tử.

```cpp
cout << dq.front(); // 10
cout << dq.back();  // 10
```

Nếu Deque có nhiều hơn một phần tử, `front()` và `back()` có thể trả về hai giá trị khác nhau.

#### f. `size()` và `empty()` — Kiểm tra Deque

```cpp
cout << dq.size();

if (dq.empty()) {
    cout << "Deque is empty";
}
```

#### g. `operator[]` và `at()` — Truy cập bằng chỉ số

Deque hỗ trợ truy cập ngẫu nhiên:

```cpp
cout << dq[0];
cout << dq.at(1);
```

Trong đó:

* `dq[i]` không kiểm tra chỉ số có nằm trong phạm vi hợp lệ hay không.
* `dq.at(i)` có kiểm tra giới hạn và ném ngoại lệ `out_of_range` nếu chỉ số không hợp lệ.

#### h. `emplace_front()` và `emplace_back()` — Thêm đối tượng trực tiếp

Tương tự `emplace()` của Queue, hai hàm này tạo đối tượng trực tiếp ở đầu hoặc cuối Deque.

```cpp
deque<pair<int, int>> dq;

dq.emplace_front(1, 2);
dq.emplace_back(3, 4);
```

### 2.3. Ví dụ tổng hợp

Đoạn chương trình dưới đây minh họa cách thêm, xóa và truy cập phần tử ở cả hai đầu:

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

Kết quả:

```text
10
30
5
3
5 20 30
```

### 2.4. Duyệt các phần tử trong Deque

Khác với `std::queue` và `std::stack`, `std::deque` hỗ trợ iterator nên ta có thể duyệt trực tiếp bằng vòng lặp `for-each`:

```cpp
for (int x : dq) {
    cout << x << ' ';
}
```

Ta cũng có thể duyệt bằng chỉ số:

```cpp
for (int i = 0; i < (int)dq.size(); ++i) {
    cout << dq[i] << ' ';
}
```

Nếu muốn duyệt từ cuối về đầu:

```cpp
for (auto it = dq.rbegin(); it != dq.rend(); ++it) {
    cout << *it << ' ';
}
```

Các cách duyệt trên không làm thay đổi nội dung của Deque.

### 2.5. Một số lưu ý khi sử dụng

* **Không gọi `front()`, `back()`, `pop_front()` hoặc `pop_back()` khi Deque đang rỗng.** Đây là thao tác không hợp lệ và có thể dẫn đến hành vi không xác định (undefined behavior).
* `std::deque` hỗ trợ truy cập bằng chỉ số, nhưng không đảm bảo các phần tử nằm liên tiếp trong bộ nhớ như `std::vector`.
* `push_front()` và `push_back()` đều có độ phức tạp $O(1)$; không cần dịch chuyển toàn bộ phần tử như khi chèn vào đầu một `vector`.
* Chèn hoặc xóa ở giữa Deque thường có độ phức tạp $O(n)$.
* `std::deque` không phải là `std::queue`. Queue là container adaptor có thể sử dụng Deque làm container bên dưới, còn Deque là container có giao diện phong phú hơn.

------------------------------------------------------------------------

## 3. Một số ứng dụng của Deque

Deque đặc biệt hữu ích trong những bài toán cần thao tác ở cả hai đầu. Trong lập trình thi đấu, hai ứng dụng đáng chú ý là **Monotonic Deque** và **0-1 BFS**.

### 3.1. Kiểm tra xâu đối xứng

Deque cho phép lấy phần tử ở cả đầu và cuối, vì vậy ta có thể sử dụng nó để kiểm tra một xâu có đối xứng hay không.

**Bài toán:** Cho một xâu, kiểm tra xem xâu đó có đọc xuôi và đọc ngược giống nhau hay không.

**Ý tưởng:**

1. Đưa từng ký tự của xâu vào Deque.
2. So sánh ký tự ở đầu và cuối.
3. Nếu hai ký tự khác nhau, xâu không đối xứng.
4. Nếu giống nhau, loại bỏ cả hai ký tự ở hai đầu và tiếp tục.
5. Nếu Deque còn không quá một ký tự, xâu là đối xứng.

Cài đặt:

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

Với $n$ là độ dài xâu:

* Thời gian: $O(n)$.
* Bộ nhớ phụ: $O(n)$ để lưu các ký tự trong Deque.

### 3.2. Tìm giá trị lớn nhất trong mỗi cửa sổ trượt (Sliding Window Maximum)

Đây là một ứng dụng quan trọng của Deque, thường được giải bằng kỹ thuật **Monotonic Deque (Deque đơn điệu)**.

**Bài toán:** Cho mảng gồm $n$ phần tử và số nguyên $k$. Với mỗi đoạn liên tiếp có đúng $k$ phần tử, hãy tìm giá trị lớn nhất trong đoạn đó.

Ví dụ:

```text
Input:
8 3
1 3 -1 -3 5 3 6 7

Output:
3 3 5 5 6 7
```

Giải thích:

| Cửa sổ | Giá trị lớn nhất |
|---|---:|
| `[1, 3, -1]` | `3` |
| `[3, -1, -3]` | `3` |
| `[-1, -3, 5]` | `5` |
| `[-3, 5, 3]` | `5` |
| `[5, 3, 6]` | `6` |
| `[3, 6, 7]` | `7` |

**Ý tưởng:**

Ta sử dụng Deque để lưu **chỉ số** của các phần tử trong mảng, thay vì lưu trực tiếp giá trị.

Deque được duy trì sao cho:

* Các chỉ số trong Deque luôn tăng dần từ đầu đến cuối.
* Giá trị tương ứng với các chỉ số trong Deque giảm dần từ đầu đến cuối.
* Phần tử ở đầu Deque luôn là chỉ số của giá trị lớn nhất trong cửa sổ hiện tại.

Khi xét phần tử `a[i]`, ta thực hiện:

1. **Loại phần tử đã nằm ngoài cửa sổ:** Nếu chỉ số ở đầu Deque không còn thuộc cửa sổ hiện tại, loại bỏ nó bằng `pop_front()`.
2. **Loại ứng viên không còn cần thiết:** Trong khi giá trị ở cuối Deque nhỏ hơn hoặc bằng `a[i]`, loại bỏ chỉ số đó bằng `pop_back()`. Vì `a[i]` mới hơn và lớn hơn hoặc bằng ứng viên cũ, ứng viên cũ sẽ không thể trở thành đáp án ở các cửa sổ tiếp theo.
3. Đưa chỉ số `i` vào cuối Deque.
4. Khi đã có đủ `k` phần tử, giá trị tại chỉ số ở đầu Deque chính là giá trị lớn nhất của cửa sổ hiện tại.

Cài đặt:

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

**Vì sao thuật toán chỉ cần $O(n)$?**

Mặc dù có vòng `while` bên trong vòng `for`, mỗi chỉ số:

* Chỉ được đưa vào Deque đúng một lần.
* Chỉ bị loại khỏi Deque nhiều nhất một lần.

Do đó, tổng số thao tác thêm và xóa không vượt quá một hằng số nhân với $n$.

Vì vậy:

* Thời gian: $O(n)$.
* Bộ nhớ phụ: $O(k)$, vì Deque chỉ cần lưu các chỉ số thuộc cửa sổ hiện tại và các ứng viên còn cần thiết.

### 3.3. BFS với trọng số 0 và 1 (0-1 BFS)

BFS thông thường tìm đường đi ngắn nhất trên đồ thị không trọng số, hoặc đồ thị có mọi cạnh cùng trọng số.

Nếu trọng số mỗi cạnh chỉ có thể là `0` hoặc `1`, ta có thể sử dụng một biến thể của BFS gọi là **0-1 BFS**, với Deque thay cho Queue thông thường.

**Ý tưởng:**

Khi đang ở đỉnh `u`, xét cạnh đi đến `v` có trọng số `w`:

* Nếu `w = 0`, khoảng cách không tăng. Ta đưa trạng thái mới lên **đầu Deque** bằng `push_front()`.
* Nếu `w = 1`, khoảng cách tăng thêm 1. Ta đưa trạng thái mới vào **cuối Deque** bằng `push_back()`.

Nhờ cách đưa các trạng thái có chi phí nhỏ hơn lên trước, thuật toán có thể xử lý các đỉnh theo thứ tự khoảng cách phù hợp mà không cần sử dụng Priority Queue như Dijkstra.

Cài đặt dưới đây tìm khoảng cách ngắn nhất từ đỉnh `s` đến đỉnh `t` trên đồ thị có hướng, trong đó trọng số mỗi cạnh chỉ là `0` hoặc `1`.

**Input:**
* Dòng đầu gồm `n, m`: số đỉnh và số cạnh.
* `m` dòng tiếp theo, mỗi dòng gồm `u, v, w`, biểu diễn cạnh có hướng từ `u` đến `v` với trọng số `w`.
* Dòng cuối gồm hai số `s, t`: đỉnh bắt đầu và đỉnh đích.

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

**Lưu ý:**

* Trọng số cạnh bắt buộc chỉ được là `0` hoặc `1`. Nếu có trọng số lớn hơn, không thể áp dụng 0-1 BFS theo cách trên.
* Code đang xét đồ thị có hướng. Nếu đề bài cho đồ thị vô hướng, cần thêm cạnh ngược `adj[v].push_back({u, w})`.
* Điều kiện `if (d != dist[u]) continue;` giúp bỏ qua những trạng thái cũ không còn là khoảng cách tốt nhất của đỉnh `u`.

**Độ phức tạp:**

Với đồ thị có $n$ đỉnh và $m$ cạnh:

* Thời gian: $O(n+m)$.
* Bộ nhớ phụ: $O(n)$ cho Deque và mảng khoảng cách, chưa tính phần lưu đồ thị.

------------------------------------------------------------------------

## 4. Phân biệt Stack, Queue và Deque

Ba cấu trúc dữ liệu này có cách sử dụng khá gần nhau, nhưng khác biệt ở vị trí được phép thêm và xóa phần tử.

| Tiêu chí | Stack | Queue | Deque |
|---|---|---|---|
| Nguyên tắc | LIFO | FIFO | Thao tác ở cả hai đầu |
| Thêm phần tử | Đỉnh | Cuối | Đầu hoặc cuối |
| Xóa phần tử | Đỉnh | Đầu | Đầu hoặc cuối |
| Truy cập hai đầu | `top()` | `front()`, `back()` | `front()`, `back()` |
| Truy cập bằng chỉ số | Không | Không | Có |
| C++ | `stack<T>` | `queue<T>` | `deque<T>` |

Có thể lựa chọn nhanh:

* **Stack:** Khi cần xử lý phần tử vào sau trước, chẳng hạn kiểm tra ngoặc hoặc DFS.
* **Queue:** Khi cần xử lý phần tử theo thứ tự đến trước – ra trước, chẳng hạn BFS.
* **Deque:** Khi cần thêm, xóa ở cả hai đầu hoặc cần truy cập ngẫu nhiên, chẳng hạn Sliding Window Maximum và 0-1 BFS.

------------------------------------------------------------------------

## 5. Bài tập áp dụng

1. [Design Circular Deque — LeetCode 641](https://leetcode.com/problems/design-circular-deque/)

2. [Sliding Window Maximum — LeetCode 239](https://leetcode.com/problems/sliding-window-maximum/)

3. [Minimum Cost to Make at Least One Valid Path in a Grid — LeetCode 1368](https://leetcode.com/problems/minimum-cost-to-make-at-least-one-valid-path-in-a-grid/)

4. [Sliding Window Sum - CSES 3220](https://cses.fi/problemset/task/3220)

5. [Shortest Subarray with Sum at Least K - LeetCode 862](https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/description/)

6. [Jump Game VI - LeetCode 1696](https://leetcode.com/problems/jump-game-vi/description/)
