# Đệ quy và Quay lui

> **Chủ đề:** Đệ quy · Quay lui · Vét cạn · Sinh cấu hình  
> **Phiên bản tiếng Anh:** [Recursion and Backtracking](../../en/algorithms/recursion-and-backtracking.md)

**Nội dung chính:**
* Đệ quy: giải một bài toán bằng cách gọi lại chính bài toán đó ở dạng nhỏ hơn.
* Quay lui: thử từng lựa chọn, đi tiếp và quay lại để thử những lựa chọn khác.

**Quy ước:**
* Để dễ theo dõi, ta ưu tiên những giá trị `n` nhỏ khi minh họa và in tất cả kết quả.

------------------------------------------------------------------------

## 1. Đệ quy

### 1.1. Ý tưởng

Ta gọi một đối tượng là **đệ quy** nếu có thể định nghĩa nó thông qua chính nó, hoặc thông qua một đối tượng **cùng dạng** nhưng đơn giản hơn.

Ví dụ quen thuộc:

* **Giai thừa:** $n!=n\cdot(n-1)!$ với $n\ge 1$.
* **Ước chung lớn nhất:** $\gcd(a,b)=\gcd(b,a\bmod b)$ với $b\ne0$.
* **Fibonacci:** $F_n=F_{n-1}+F_{n-2}$ với $n\ge2$.

Trong lập trình, **hàm đệ quy** là hàm có thể gọi lại chính nó. Điểm quan trọng là mỗi lần gọi phải đưa bài toán tiến gần hơn đến trường hợp có thể giải trực tiếp.

### 1.2. Hai thành phần của lời giải đệ quy

Một lời giải đệ quy thường có hai phần:

1. **Phần neo / trường hợp cơ sở (base case):** Trường hợp có thể trả lời ngay mà không cần gọi tiếp hàm đệ quy. Đây là điểm dừng của quá trình gọi hàm.
2. **Phần đệ quy (recursive case):** Đưa bài toán hiện tại về một hoặc nhiều bài toán con, sau đó gọi hàm để giải các bài toán con đó.

Ví dụ với giai thừa:

$$
n!=
\begin{cases}
1, & \text{nếu }n=0,\\
n\cdot(n-1)!, & \text{nếu }n>0.
\end{cases}
$$

Ở đây:

* `n == 0` là **trường hợp cơ sở**.
* `factorial(n - 1)` là **lời gọi đệ quy**.

### 1.3. Ngăn xếp lời gọi và cách đệ quy kết thúc

Mỗi khi một hàm được gọi, chương trình cần lưu lại thông tin của lời gọi đó, chẳng hạn tham số và vị trí sẽ tiếp tục thực hiện sau khi hàm con kết thúc. Những thông tin này được quản lý bởi **ngăn xếp lời gọi hàm (Call Stack)**.

Với `factorial(4)`, các lời gọi được xếp chồng lên nhau:

1. `factorial(4)` gọi `factorial(3)` và chờ kết quả.
2. `factorial(3)` gọi `factorial(2)` và chờ kết quả.
3. Quá trình tiếp tục cho đến `factorial(0)`.
4. `factorial(0)` trả về `1`.
5. Các lời gọi trước đó lần lượt nhận kết quả và hoàn thành.

Đây là lý do ta thường nói quá trình đệ quy có hai chiều:

- **Đi xuống:** liên tục tạo ra các lời gọi đệ quy nhỏ hơn.
- **Quay trở lại:** khi gặp trường hợp cơ sở, các lời gọi lần lượt kết thúc và trả kết quả về cho lời gọi trước đó.

### 1.4. Ví dụ 1 — Giai thừa

Giai thừa của một số nguyên không âm $n$ được định nghĩa bởi:

$$
n!=1\cdot2\cdot\ldots\cdot n,\qquad 0!=1.
$$

Đầu tiên, chương trình **gọi xuống** cho đến `factorial(0)`. Sau đó, các lời gọi lần lượt **trả kết quả ngược lên**:

| Lời gọi        | Trả về trong hàm   | Kết quả trả về |
| -------------- | ------------------ | -------------- |
| `factorial(0)` | `1`                | `1`            |
| `factorial(1)` | `1 × factorial(0)` | `1 × 1 = 1`    |
| `factorial(2)` | `2 × factorial(1)` | `2 × 1 = 2`    |
| `factorial(3)` | `3 × factorial(2)` | `3 × 2 = 6`    |
| `factorial(4)` | `4 × factorial(3)` | `4 × 6 = 24`   |

![Minh họa thuật toán đệ quy](../../assets/recursion-stack-call.jpg)

Cài đặt:

```cpp
long long factorial(long long n) {
    if (n == 0) {
        return 1; // Trường hợp cơ sở
    }

    return n * factorial(n - 1); // Phần đệ quy
}
```

### 1.5. Ví dụ 2 — Ước chung lớn nhất (GCD)

Từ thuật toán Euclid, ta có:

$$
\gcd(a,b)=
\begin{cases}
a, & \text{nếu } b=0,\\
\gcd(b,a\bmod b), & \text{nếu } b\ne0.
\end{cases}
$$

Cài đặt với $a,b$ không âm và không cùng bằng 0:

```cpp
long long gcdRecursive(long long a, long long b) {
    if (b == 0) {
        return a; // Trường hợp cơ sở
    }

    return gcdRecursive(b, a % b); // Phần đệ quy
}
```

### 1.6. Ví dụ 3 — Dãy Fibonacci

Dãy Fibonacci được định nghĩa như sau:

$$
F_n=
\begin{cases}
0, & \text{nếu }n=0,\\
1, & \text{nếu }n=1,\\
F_{n-1}+F_{n-2}, & \text{nếu }n>1.
\end{cases}
$$

Ví dụ với `fibonacci(4)`, cây lời gọi có dạng:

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

Cài đặt đệ quy trực tiếp:

```cpp
long long fibonacci(int n) {
    if (n == 0) {
        return 0; // Trường hợp cơ sở
    }

    if (n == 1) {
        return 1; // Trường hợp cơ sở
    }

    return fibonacci(n - 1) + fibonacci(n - 2); // Phần đệ quy
}
```

### 1.7. Độ phức tạp và một số lưu ý

Độ phức tạp của đệ quy phụ thuộc vào số lượng lời gọi được tạo ra và lượng công việc ở mỗi lời gọi. Với hàm ƯCLN, công thức dưới đây xét trường hợp $a,b>0$; nếu một số bằng 0, thuật toán kết thúc sau một bước.

| Ví dụ                           |            Thời gian | Bộ nhớ phụ do đệ quy |
| ------------------------------- | -------------------: | -------------------: |
| `factorial(n)`                  |               $O(n)$ |               $O(n)$ |
| `gcdRecursive(a, b)`            | $O(\log(\min(a,b)))$ | $O(\log(\min(a,b)))$ |
| `fibonacci(n)` đệ quy trực tiếp |             $O(2^n)$ |               $O(n)$ |

Một số lỗi thường gặp khi viết đệ quy:

- Quên trường hợp cơ sở, khiến hàm không có điểm dừng.
- Trường hợp đệ quy không làm bài toán nhỏ hơn hoặc tiến gần đến điểm dừng.
- Quên `return` kết quả của lời gọi đệ quy.
- Gọi quá sâu, dẫn đến tràn ngăn xếp lời gọi.
- Không để ý các lời gọi lặp lại, như ví dụ Fibonacci, khiến chương trình chạy rất chậm.

------------------------------------------------------------------------

## 2. Quay lui

### 2.1. Ý tưởng

**Quay lui (backtracking)** là phương pháp xây dựng lời giải từng bước bằng cách thử các lựa chọn có thể có tại mỗi vị trí.

Với mỗi lựa chọn, ta đi sâu hơn để xét bước tiếp theo. Khi đã xử lý xong nhánh hiện tại, ta **quay trở lại trạng thái trước khi chọn** để thử lựa chọn khác.

Quay lui thường dùng đệ quy để triển khai. Nó có liên quan đến **duyệt vét cạn (brute force)**, nhưng có thêm một điểm rất hữu ích: ta có thể **cắt bỏ nhánh không còn khả năng tạo ra lời giải hợp lệ** mà không cần thử đến cùng.

### 2.2. Ba bước quan trọng

Một lời giải quay lui thường đi theo ba bước:

1. **Chọn (choose):** Thêm một giá trị vào lời giải đang xây dựng.
2. **Đi tiếp (explore):** Gọi đệ quy để xét vị trí tiếp theo.
3. **Hoàn tác (undo):** Bỏ lựa chọn vừa thêm, đưa trạng thái về như cũ để thử giá trị khác.

```mermaid
flowchart TD
    A["Chọn một giá trị"] --> B["Gọi đệ quy để đi tiếp"]
    B --> C["Hoàn tác lựa chọn vừa rồi"]
    C --> D{"Còn giá trị khác để thử?"}
    D -- "Có" --> A
    D -- "Không" --> E["Quay về lời gọi trước"]
```

### 2.3. Khuôn mẫu chung của quay lui

Hầu hết các bài toán quay lui đều có thể triển khai theo một khuôn mẫu chung. Đây là **mã giả (pseudocode)** để mô tả ý tưởng; tên trạng thái và các thao tác cụ thể sẽ thay đổi tùy bài toán:

```text
void backtrack(int pos) {
    if (/* Da hoan thanh loi giai */) {
        // Luu hoac in loi giai
        return;
    }

    for (/* Moi lua chon co the */) {
        if (/* Lua chon hop le */) {
            // Chon: cap nhat trang thai

            backtrack(pos + 1);

            // Hoan tac: khoi phuc trang thai
        }
    }
}
```

Điều thay đổi giữa các bài toán thường là:

- Trạng thái hiện tại cần lưu những gì?
- Ở mỗi bước có những lựa chọn nào?
- Khi nào một lời giải được xem là hoàn chỉnh?
- Điều kiện nào khiến một lựa chọn không hợp lệ?
- Cần hoàn tác những thay đổi nào sau lời gọi đệ quy?

### 2.4. Ví dụ 1 — Sinh tất cả dãy nhị phân độ dài n

**Bài toán:** Cho số nguyên $n\ge1$. Hãy in ra tất cả các dãy nhị phân có đúng $n$ ký tự, mỗi ký tự là `0` hoặc `1`.

Với $n=3$, ta lần lượt xét:

* Ký tự thứ nhất: chọn `0` hoặc `1`.
* Với mỗi lựa chọn ở trên, ký tự thứ hai tiếp tục chọn `0` hoặc `1`.
* Tương tự với ký tự thứ ba.

Cây lựa chọn:

```mermaid
flowchart TD
    R["Chuỗi rỗng"] --> A["0"]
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

Kết quả gồm $2^3=8$ dãy:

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

Cài đặt (C++23):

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
        curString.push_back(bit); // Chọn ký tự
        genString(pos + 1);       // Đi tiếp
        curString.pop_back();     // Hoàn tác
    }
}

int main() {
    cin >> n;
    genString(1);
    return 0;
}
```

**Giải thích:**
* `curString` lưu dãy đang được xây dựng.
* `pos` là vị trí cần chọn tiếp theo, bắt đầu từ `1`.
* Khi `pos > n`, dãy đã đủ $n$ ký tự nên được in ra.
* `push_back()` thêm ký tự; `pop_back()` xóa chính ký tự vừa thêm để thử nhánh khác.

### 2.5. Ví dụ 2 — Sinh tất cả hoán vị của 1, 2, ..., n

**Bài toán:** Cho số nguyên $n\ge1$. Hãy in ra tất cả các hoán vị của các số từ $1$ đến $n$, mỗi số xuất hiện **đúng một lần** trong mỗi hoán vị.

Ví dụ với $n=3$:

```text
1 2 3
1 3 2
2 1 3
2 3 1
3 1 2
3 2 1
```

Ở ví dụ dãy nhị phân, một giá trị `0` hoặc `1` có thể xuất hiện nhiều lần. Nhưng khi sinh hoán vị, **một số đã chọn không được chọn lại trong cùng một nhánh**.

Ta cần hai thành phần:

* `permutation`: lưu các số đã chọn theo thứ tự.
* `used[i]`: đánh dấu số `i` đã xuất hiện trong hoán vị hiện tại hay chưa.

Cài đặt (C++23):

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 1e1 + 5;

int n;
int permutation[N];
bool used[N];

void genPermutation(int pos) {
    if (pos > n) {
        for (int i = 1; i <= n; i++) cout << permutation[i] << " ";
        cout << '\n';
        return;
    }

    for (int i = 1; i <= n; i++) {
        if (used[i]) continue;

        permutation[pos] = i;    // Chọn số i
        used[i] = true;          // Đánh dấu đã dùng i

        genPermutation(pos + 1); // Đi tiếp

        permutation[pos] = 0;    // Bỏ chọn số i
        used[i] = false;         // Đánh dấu không dùng i
    }
}

int main() {
    cin >> n;
    genPermutation(1);
    return 0;
}
```

**Vì sao phải hoàn tác cả hai thao tác?**

Giả sử ta vừa sinh xong nhánh bắt đầu bằng `1 2`. Khi quay lại vị trí thứ hai, nếu không xóa `2` khỏi `permutation` và không đặt `used[2] = false`, chương trình sẽ không thể xét đúng nhánh `1 3`.

### 2.6. Cắt tỉa trong quay lui

Khi số lượng lựa chọn quá lớn, ta có thể kiểm tra xem một trạng thái hiện tại còn khả năng tạo ra lời giải hợp lệ hay không.

Nếu chắc chắn nhánh hiện tại không thể dẫn đến lời giải, ta có thể dừng nhánh đó ngay mà không cần thử tiếp. Kỹ thuật này được gọi là **cắt tỉa (Pruning)**.

Ví dụ: Nếu bài toán yêu cầu chọn các số không âm sao cho tổng bằng `target`, và tổng hiện tại đã lớn hơn `target`, ta có thể dừng nhánh đó vì việc chọn thêm số không âm không thể làm tổng giảm xuống.

Cắt tỉa giúp giảm số trạng thái phải xét, nhưng cần chứng minh điều kiện cắt là an toàn để không bỏ sót lời giải hợp lệ.

### 2.7. Độ phức tạp và một số lưu ý

Quay lui thường phải xét nhiều khả năng, vì vậy độ phức tạp có thể tăng rất nhanh theo kích thước đầu vào.

| Bài toán                          | Số lời giải cần sinh | Thời gian (tính cả việc in kết quả) |
| --------------------------------- | -------------------: | ----------------------------------: |
| Dãy nhị phân độ dài `n`           |                $2^n$ |                      $O(n\cdot2^n)$ |
| Hoán vị của `n` phần tử phân biệt |                 $n!$ |                      $O(n\cdot n!)$ |

Một số lỗi thường gặp:

- Quên hoàn tác trạng thái sau lời gọi đệ quy, ví dụ quên `pop_back()` hoặc quên đặt lại `used[i] = false`.
- Thiếu điều kiện cơ sở hoặc kiểm tra sai vị trí đã hoàn thành.
- Không kiểm tra một lựa chọn đã được sử dụng hay chưa, dẫn đến cấu hình không hợp lệ.
- Cắt tỉa không đúng điều kiện, vô tình loại bỏ cả những lời giải hợp lệ.

------------------------------------------------------------------------

## 3. Phân biệt đệ quy và quay lui

| Tiêu chí         | Đệ quy (Recursion)                                         | Quay lui (Backtracking)                                              |
| ---------------- | ---------------------------------------------------------- | -------------------------------------------------------------------- |
| Ý tưởng chính    | Là kỹ thuật một hàm gọi lại chính nó để giải bài toán con. | Là kỹ thuật tìm kiếm bằng cách thử các lựa chọn và quay lại khi cần. |
| Trường hợp cơ sở | Trả kết quả trực tiếp                                      | Xử lý cấu hình đã hoàn thành                                         |
| Trạng thái       | Thường trả giá trị hoặc cập nhật kết quả                   | Thường lưu cấu hình đang xây dựng và đánh dấu lựa chọn               |
| Điểm cần chú ý   | Điều kiện dừng, độ sâu lời gọi                             | Chọn đúng, kiểm tra điều kiện, **hoàn tác đầy đủ**                   |
| Ví dụ            | Giai thừa, ƯCLN, Fibonacci.                                | Sinh dãy nhị phân, sinh hoán vị, giải mê cung.                       |

Có thể hiểu đơn giản:

- **Đệ quy** trả lời câu hỏi: Làm thế nào để một hàm giải bài toán bằng cách gọi lại chính nó?
- **Quay lui** trả lời câu hỏi: Làm thế nào để thử lần lượt các lựa chọn, xây dựng lời giải và quay lại khi cần thử hướng khác?

Quay lui thường được cài đặt bằng đệ quy, nhưng không phải mọi hàm đệ quy đều là quay lui.

------------------------------------------------------------------------

## 4. Bài tập áp dụng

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

