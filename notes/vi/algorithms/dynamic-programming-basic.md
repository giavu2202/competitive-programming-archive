# Quy hoạch động cơ bản (Basic Dynamic Programming)

> **Chủ đề:** Quy hoạch động · Trạng thái · Công thức chuyển · Ghi nhớ kết quả · DP một chiều và hai chiều  
> **Phiên bản tiếng Anh:** [Basic Dynamic Programming](../../en/algorithms/dynamic-programming-basic.md)

**Nội dung chính:**
* Quy hoạch động là gì, và vì sao nó có thể giúp một lời giải chạy nhanh hơn.
* Cách xác định trạng thái, công thức chuyển, trường hợp cơ sở và thứ tự tính toán.
* Hai cách cài đặt phổ biến: đệ quy có nhớ và quy hoạch động từ dưới lên.
* Một số bài toán cơ bản: Fibonacci, đổi tiền, bước nhảy của ếch và đếm đường đi trên lưới.

**Quy ước:**
* Các ví dụ sử dụng C++23 và thư viện chuẩn của C++.
* Mỗi bài toán sẽ nêu rõ ý nghĩa của `dp` trước khi viết công thức hoặc code.
* Để dễ theo dõi, các bài toán có vị trí sẽ ưu tiên đánh chỉ số từ `1`, trừ khi được ghi rõ khác đi.

------------------------------------------------------------------------

## 1. Quy hoạch động là gì?

### 1.1. Ý tưởng

**Quy hoạch động (Dynamic Programming — DP)** là một kỹ thuật giải bài toán bằng cách chia nó thành những bài toán con, lưu lại kết quả đã tính và sử dụng những kết quả đó để giải bài toán lớn hơn.

Nói đơn giản: **nếu một bài toán con đã được giải, ta không muốn phải giải lại nó từ đầu**.

Hãy nhớ lại cách tính Fibonacci bằng đệ quy trong bài [Đệ quy và Quay lui](recursion-and-backtracking.md):

$$
F_n =
\begin{cases}
0, & \text{nếu } n=0,\\
1, & \text{nếu } n=1,\\
F_{n-1}+F_{n-2}, & \text{nếu } n\ge 2.
\end{cases}
$$

Để tính $F_5$, ta cần $F_4$ và $F_3$. Nhưng khi tính $F_4$, ta lại phải tính $F_3$ thêm một lần nữa.

Một phần cây lời gọi đệ quy có dạng:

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

Có thể thấy cùng một giá trị như $F_3$ hay $F_2$ xuất hiện ở nhiều nhánh. Khi $n$ lớn, số lời gọi bị lặp lại tăng rất nhanh.

**Ý tưởng của DP:** Thay vì tính lại $F_3$ mỗi khi cần đến, ta tính nó một lần, lưu kết quả vào `dp[3]`, rồi dùng lại ở những lần sau.

### 1.2. Khi nào nên nghĩ đến DP?

Quy hoạch động thường phù hợp khi bài toán có những đặc điểm sau:

* **Các bài toán con bị lặp lại (Overlapping Subproblems):** Nhiều cách giải hoặc nhiều nhánh cùng cần kết quả của một bài toán nhỏ hơn.
* **Có thể xây dựng kết quả lớn từ kết quả nhỏ:** Ví dụ, kết quả ở vị trí `i` được tính từ một số vị trí trước đó.
* **Trạng thái chứa đủ thông tin:** Khi biết kết quả và thông tin của trạng thái hiện tại, ta có thể tiếp tục giải mà không cần nhớ lại toàn bộ những bước đã đi qua.

Với các bài toán tìm giá trị nhỏ nhất hoặc lớn nhất, ta thường còn dựa vào tính chất: một lời giải tối ưu có thể được xây dựng từ những lời giải tối ưu của các bài toán con phù hợp.

**Lưu ý:** Không phải bài toán nào cũng cần DP, và cũng không phải mọi thuật toán DP đều có độ phức tạp đa thức. Tốc độ của lời giải phụ thuộc vào **số trạng thái** và **số phép chuyển** được xét.

### 1.3. DP khác gì so với đệ quy?

Đệ quy là cách một hàm gọi lại chính nó. Quy hoạch động là cách tổ chức việc giải và lưu kết quả của các bài toán con.

Vì vậy:

* Một hàm đệ quy **không nhất thiết** là quy hoạch động.
* Quy hoạch động **có thể dùng đệ quy**, nhưng cũng có thể chỉ sử dụng vòng lặp.
* Điểm quan trọng của DP không phải tên mảng `dp`, mà là **tránh tính toán lại những trạng thái đã có kết quả**.

------------------------------------------------------------------------

## 2. Các thành phần của một lời giải quy hoạch động

Trước khi viết code, ta nên trả lời được năm câu hỏi sau.

### 2.1. Trạng thái (State)

**Trạng thái** là một bài toán con mà ta muốn lưu kết quả.

Ví dụ:

* `dp[i]` là số Fibonacci thứ `i`.
* `dp[x]` là số đồng xu ít nhất cần dùng để tạo ra tổng `x`.
* `dp[i]` là chi phí nhỏ nhất để đến được hòn đá thứ `i`.
* `dp[i][j]` là số cách đi đến ô `(i, j)` trên một bảng ô vuông.

Điều quan trọng nhất là phải giải thích được **một phần tử `dp` đang đại diện cho điều gì**. Nếu định nghĩa trạng thái mơ hồ, ta rất dễ viết sai công thức chuyển.

### 2.2. Công thức chuyển (Transition / Recurrence)

Sau khi xác định trạng thái, ta tìm mối liên hệ giữa trạng thái hiện tại và những trạng thái nhỏ hơn.

Ví dụ, với Fibonacci:

$$
\boxed{dp[i]=dp[i-1]+dp[i-2]\quad(i\ge2)}
$$

Nghĩa là muốn tính `dp[i]`, ta phải biết `dp[i - 1]` và `dp[i - 2]` trước.

Với các bài toán tối ưu, công thức chuyển thường sử dụng `min()` hoặc `max()`. Với bài toán đếm, ta thường cộng số cách từ những trạng thái có thể chuyển đến trạng thái hiện tại.

### 2.3. Trường hợp cơ sở (Base Case)

Đây là những trạng thái có thể biết ngay kết quả mà không cần suy từ trạng thái khác.

Ví dụ với Fibonacci:

$$
\boxed{dp[0]=0,\qquad dp[1]=1}
$$

Nếu khởi tạo sai, những giá trị tính sau đó cũng có thể sai theo.

Với bài toán tìm giá trị nhỏ nhất, đôi khi ta còn cần một giá trị rất lớn, thường gọi là `INF`, để biểu diễn trạng thái **chưa thể đạt tới**. Không nên nhầm giá trị này với đáp án thực sự.

### 2.4. Thứ tự tính toán và đáp án

Ta chỉ nên tính một trạng thái khi những trạng thái mà nó phụ thuộc vào đã có kết quả.

Ví dụ, nếu `dp[i]` phụ thuộc vào `dp[i - 1]` và `dp[i - 2]`, ta có thể tính lần lượt từ `0` đến `n`.

Cuối cùng, phải xác định rõ **đáp án nằm ở đâu**:

* Có bài trả lời bằng `dp[n]`.
* Có bài cần tìm `min(dp[i])` hoặc `max(dp[i])` trên nhiều trạng thái.
* Có bài cần truy vết các lựa chọn để khôi phục một phương án cụ thể.

### 2.5. Các bước xây dựng lời giải

Khi gặp một bài toán DP, hãy thử làm theo trình tự:

1. **Định nghĩa trạng thái:** `dp[...]` là gì?
2. **Tìm công thức chuyển:** Trạng thái này có thể được tạo ra từ những trạng thái nào?
3. **Khởi tạo:** Những trạng thái nào đã biết sẵn kết quả? Có trạng thái nào không thể đạt tới không?
4. **Chọn thứ tự tính:** Dùng đệ quy có nhớ hay vòng lặp? Tính trạng thái nào trước?
5. **Lấy đáp án và phân tích độ phức tạp:** Cần trả về giá trị nào, và có bao nhiêu trạng thái/phép chuyển?

------------------------------------------------------------------------

## 3. Ví dụ 1 — Fibonacci: Từ đệ quy đến quy hoạch động

### 3.1. Bài toán

Cho số nguyên không âm `n`, hãy tính số Fibonacci thứ `n`.

Ta đã có công thức:

$$
F_n=F_{n-1}+F_{n-2}\quad(n\ge2)
$$

và hai giá trị cơ sở $F_0=0$, $F_1=1$.

Nếu viết đệ quy trực tiếp, cùng một trạng thái sẽ bị tính lại nhiều lần. Độ phức tạp thời gian có thể được chặn trên bởi $O(2^n)$.

Ta sẽ cải thiện bằng hai cách triển khai DP phổ biến.

### 3.2. Cách 1 — Đệ quy có nhớ (Top-down / Memoization)

Vẫn sử dụng đệ quy như cũ, nhưng mỗi khi tính xong `F(i)`, ta lưu kết quả vào `memo[i]`.

Khi hàm được gọi lại với cùng giá trị `i`, nếu kết quả đã có, ta chỉ cần trả về giá trị được lưu mà không tính lại các lời gọi con.

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 1e2 + 5;

int n;
long long memo[N];

long long fibonacci(int n) {
    if (n <= 1) return n;
    
    if (memo[n] != -1) {
        return memo[n]; // Trạng thái đã được tính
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

Ở đây, `-1` được dùng để đánh dấu trạng thái chưa tính vì mọi số Fibonacci đều không âm. Nếu đáp án hợp lệ có thể bằng `-1`, ta cần một cách đánh dấu khác, chẳng hạn mảng `visited[]`.

**Độ phức tạp:**

* Thời gian: $O(n)$, vì mỗi trạng thái cần công thức chuyển chỉ được tính một lần, còn trường hợp cơ sở có thể trả lời ngay.
* Bộ nhớ phụ: $O(n)$ cho mảng nhớ và ngăn xếp lời gọi đệ quy.

### 3.3. Cách 2 — Quy hoạch động từ dưới lên (Bottom-up / Tabulation)

Thay vì bắt đầu từ `F(n)` rồi gọi ngược về các trạng thái nhỏ, ta tính `dp[0]`, `dp[1]`, `dp[2]`, ... cho đến `dp[n]`.

Bảng kết quả với `n = 6`:

| `i` | `dp[i]` |
|---:|---:|
| 0 | 0 |
| 1 | 1 |
| 2 | 1 |
| 3 | 2 |
| 4 | 3 |
| 5 | 5 |
| 6 | 8 |

Cài đặt (giả sử $0\le n\le92$):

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

**Độ phức tạp:**

* Thời gian: $O(n)$.
* Bộ nhớ phụ: $O(n)$ cho mảng `dp`.

### 3.4. Tối ưu bộ nhớ

Quan sát công thức, ta thấy muốn tính `dp[i]` chỉ cần hai giá trị `dp[i - 1]` và `dp[i - 2]`.

Vì vậy, ta không nhất thiết phải lưu toàn bộ mảng. Chỉ cần hai biến giữ hai kết quả gần nhất:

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

Lúc này, thời gian vẫn là $O(n)$ nhưng bộ nhớ phụ chỉ còn $O(1)$.

**Lưu ý:** Kiểu `long long` chỉ lưu được chính xác Fibonacci đến $F_{92}$. Nếu đề bài cho `n` rất lớn, ta cần xét đến phép lấy modulo hoặc một cách biểu diễn số lớn phù hợp.

------------------------------------------------------------------------

## 4. Ví dụ 2 — Đổi tiền với số đồng xu ít nhất

### 4.1. Bài toán

Cho `n` loại đồng xu có mệnh giá nguyên dương $c_1,c_2,\ldots,c_n$ và một tổng tiền `S`.

Ta được phép dùng **không giới hạn số đồng của mỗi loại**. Hãy tìm số đồng xu ít nhất để tạo ra đúng tổng `S`. Nếu không thể tạo được, trả về `-1`.

Ví dụ với các mệnh giá `1, 3, 5` và `S = 11`, ta có thể chọn:

$$
11=5+5+1
$$

Vậy cần ít nhất `3` đồng xu.

### 4.2. Xác định trạng thái

Ta gọi:

$$
\boxed{dp[x]=\text{số đồng xu ít nhất để tạo được tổng }x}
$$

Trong đó $0\le x\le S$.

Trạng thái cơ sở:

$$
\boxed{dp[0]=0}
$$

Vì để tạo tổng bằng 0, ta không cần lấy đồng xu nào.

Ban đầu, với các tổng dương chưa biết có tạo được hay không, ta gán `dp[x] = INF`.

### 4.3. Xây dựng công thức chuyển

Giả sử đồng xu cuối cùng được chọn có mệnh giá `c`.

Trước khi lấy đồng xu này, ta phải tạo được tổng `x - c`. Nếu có thể tạo tổng đó bằng `dp[x - c]` đồng xu, thì tổng `x` cần thêm đúng một đồng:

$$
dp[x-c]+1
$$

Ta thử tất cả mệnh giá $c\le x$ và chọn cách dùng ít đồng xu nhất:

$$
\boxed{dp[x]=\min_{c\in C,\ c\le x}\big(dp[x-c]+1\big)}
$$

Công thức trên chỉ xét các `dp[x - c]` **có thể đạt tới**. Nếu không có cách nào, `dp[x]` tiếp tục bằng `INF`.

Ví dụ với các mệnh giá `1, 3, 5`, bảng kết quả là:

| Tổng `x` | `dp[x]` | Một cách chọn đồng xu tối ưu |
|---:|---:|---|
| 0 | 0 | Không chọn đồng nào |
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

### 4.4. Cài đặt (Bottom-up)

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

**Độ phức tạp:**

Với `n` mệnh giá và tổng cần tạo là `S`:

* Thời gian: $O(n\cdot S)$.
* Bộ nhớ phụ: $O(S)$.

Nếu không có đồng xu mệnh giá `1`, một số tổng có thể không tạo được. Ví dụ, với các mệnh giá `4, 6`, ta không thể tạo tổng `5`, nên kết quả phải là `-1`.

### 4.5. Vì sao không phải lúc nào tham lam cũng đúng?

Có thể bạn sẽ nghĩ: cứ chọn đồng xu có mệnh giá lớn nhất mà không vượt quá số tiền còn lại thì sẽ dùng ít đồng nhất.

Tuy nhiên, với các mệnh giá `1, 3, 4` và `S = 6`:

* **Tham lam:** Chọn `4 + 1 + 1`, tổng cộng `3` đồng.
* **Tối ưu:** Chọn `3 + 3`, chỉ cần `2` đồng.

Quy hoạch động xét các khả năng cần thiết thông qua những trạng thái đã lưu, nên không bị phụ thuộc vào một lựa chọn tốt nhất ở thời điểm hiện tại.

------------------------------------------------------------------------

## 5. Ví dụ 3 — Bài toán bước nhảy của ếch (Frog 1)

### 5.1. Bài toán

Có `n` hòn đá, được đánh số từ `1` đến `n`. Hòn đá thứ `i` có độ cao `h[i]`.

Một chú ếch bắt đầu ở hòn đá thứ nhất. Tại mỗi bước, ếch có thể nhảy sang hòn đá kế tiếp hoặc hòn đá cách đó hai vị trí.

Nếu nhảy từ hòn đá `i` sang hòn đá `j`, chi phí là:

$$
|h[i]-h[j]|
$$

Hãy tìm tổng chi phí nhỏ nhất để ếch đến được hòn đá thứ `n`.

### 5.2. Xác định trạng thái và công thức chuyển

Gọi:

$$
\boxed{dp[i]=\text{chi phí nhỏ nhất để đến hòn đá thứ }i}
$$

Vì ếch bắt đầu ở hòn đá thứ nhất nên:

$$
\boxed{dp[1]=0}
$$

Muốn đến hòn đá `i`, bước nhảy cuối cùng chỉ có thể xuất phát từ:

* Hòn đá `i - 1`, với chi phí nhảy $|h[i]-h[i-1]|$.
* Hòn đá `i - 2`, với chi phí nhảy $|h[i]-h[i-2]|$, nếu $i\ge3$.

Riêng `i = 2`, ếch chỉ có thể nhảy từ hòn đá thứ nhất:

$$
dp[2]=dp[1]+|h[2]-h[1]|.
$$

Với $i\ge3$, ta chọn cách có tổng chi phí nhỏ hơn:

$$
\boxed{dp[i]=\min\left(
    dp[i-1]+|h[i]-h[i-1]|,
    \ dp[i-2]+|h[i]-h[i-2]|
\right)}
$$

### 5.3. Ví dụ

Với bốn hòn đá có độ cao:

```text
10 30 40 20
```

Ta lần lượt tính:

| Hòn đá `i` | Độ cao `h[i]` | `dp[i]` |
|---:|---:|---:|
| 1 | 10 | 0 |
| 2 | 30 | 20 |
| 3 | 40 | 30 |
| 4 | 20 | 30 |

Một đường đi có chi phí nhỏ nhất là:

$$
1\rightarrow2\rightarrow4
$$

với tổng chi phí:

$$
|10-30|+|30-20|=20+10=30.
$$

### 5.4. Cài đặt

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

**Độ phức tạp:**

* Thời gian: $O(n)$, vì mỗi hòn đá chỉ xét tối đa hai cách nhảy đến.
* Bộ nhớ phụ: $O(n)$ cho mảng `dp` và độ cao `h`.

Đây cũng là một ví dụ cho thấy: ta không cần biết chính xác ếch đã nhảy qua những hòn đá nào để tính chi phí tối ưu đến hòn đá hiện tại. Chỉ cần lưu chi phí nhỏ nhất tương ứng với từng vị trí.

------------------------------------------------------------------------

## 6. Ví dụ 4 — Quy hoạch động hai chiều: Đếm đường đi trên lưới

### 6.1. Bài toán

Cho một bảng có `n` hàng và `m` cột:

* `.` là ô trống, có thể đi qua.
* `#` là ô bị chặn, không thể đi qua.

Ta bắt đầu từ ô góc trên bên trái `(1, 1)` và muốn đến ô góc dưới bên phải `(n, m)`. Mỗi bước chỉ được đi **sang phải** hoặc **xuống dưới**.

Hãy đếm số đường đi hợp lệ. Vì đáp án có thể rất lớn, ta lấy kết quả theo modulo $10^9+7$.

### 6.2. Xác định trạng thái

Gọi:

$$
\boxed{dp[i][j]=\text{số đường đi từ }(1,1)\text{ đến }(i,j)}
$$

Nếu ô `(i, j)` bị chặn thì không thể đi đến ô đó, nên:

$$
dp[i][j]=0.
$$

Nếu ô xuất phát là ô trống, ta có:

$$
\boxed{dp[1][1]=1}
$$

Ta đếm một cách đứng tại ô xuất phát mà chưa cần thực hiện bước đi nào.

### 6.3. Công thức chuyển

Để đi đến một ô trống `(i, j)`, bước cuối cùng chỉ có thể đến từ:

* Ô phía trên `(i - 1, j)`.
* Ô bên trái `(i, j - 1)`.

```mermaid
flowchart TD
    A["Ô phía trên: dp[i-1][j]"] --> C["Ô hiện tại: dp[i][j]"]
    B["Ô bên trái: dp[i][j-1]"] --> C
```

Vì hai nhóm đường đi này không trùng nhau, số cách đến ô hiện tại bằng tổng của chúng:

$$
\boxed{dp[i][j]=(dp[i-1][j]+dp[i][j-1])\bmod(10^9+7)}
$$

Công thức chỉ áp dụng với **ô trống không phải ô xuất phát**. Các vị trí nằm ngoài bảng được coi là có `0` đường đi.

### 6.4. Minh họa

Ví dụ bảng `3 × 3`:

```text
...
.#.
...
```

Ô ở giữa bị chặn. Nếu ghi số đường đi tương ứng vào từng ô, ta được:

```text
1 1 1
1 # 1
1 1 2
```

Vậy có tất cả `2` đường đi hợp lệ từ `(1, 1)` đến `(3, 3)`.

### 6.5. Cài đặt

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

**Độ phức tạp:**

Với bảng có `n` hàng và `m` cột:

* Thời gian: $O(n\cdot m)$.
* Bộ nhớ phụ: $O(n\cdot m)$ cho bảng `dp` và dữ liệu đầu vào.

------------------------------------------------------------------------

## 7. Tổng kết và một số lưu ý

### 7.1. Hai cách triển khai DP

| Tiêu chí | Top-down (Đệ quy có nhớ) | Bottom-up (Dùng vòng lặp) |
|---|---|---|
| Cách tính | Bắt đầu từ trạng thái cần tìm và gọi đến các trạng thái phụ thuộc. | Tính những trạng thái nhỏ trước rồi xây dựng trạng thái lớn hơn. |
| Công cụ | Đệ quy, mảng nhớ hoặc cấu trúc lưu trạng thái. | Vòng lặp, mảng `dp`. |
| Ưu điểm | Gần với công thức đệ quy, có thể chỉ tính các trạng thái thật sự cần. | Thường dễ kiểm soát thứ tự và tránh ngăn xếp đệ quy quá sâu. |
| Lưu ý | Có thể tràn ngăn xếp nếu độ sâu lời gọi lớn. | Phải xác định đúng thứ tự để không dùng kết quả chưa tính. |

Cả hai đều có thể là lời giải quy hoạch động. Ta chọn cách nào tùy vào bài toán và cách triển khai thuận tiện hơn.

### 7.2. Một số dạng trạng thái quen thuộc

| Dạng bài toán | Ý nghĩa thường gặp của trạng thái | Phép chuyển phổ biến |
|---|---|---|
| Đếm số cách | Số cách tạo ra trạng thái hiện tại. | Cộng các số cách. |
| Tìm giá trị nhỏ nhất | Chi phí hoặc số bước tối thiểu. | `min()` trên những lựa chọn hợp lệ. |
| Tìm giá trị lớn nhất | Điểm số hoặc giá trị lớn nhất. | `max()` trên những lựa chọn hợp lệ. |
| DP hai chiều | Kết quả phụ thuộc vào hai tham số, ví dụ vị trí hàng và cột. | Kết hợp các trạng thái lân cận hoặc trước đó. |

**Lưu ý:** DP một chiều hay hai chiều được phân biệt theo số tham số cần thiết để mô tả trạng thái, không phải theo việc bài toán có một hay hai vòng lặp.

### 7.3. Những lỗi thường gặp

* **Không định nghĩa rõ `dp`:** Chỉ viết công thức mà không biết mỗi trạng thái biểu diễn điều gì.
* **Khởi tạo sai:** Quên trường hợp cơ sở, hoặc gán `0` cho một trạng thái thực ra chưa thể đạt tới.
* **Tính sai thứ tự:** Sử dụng `dp[j]` khi `dp[j]` chưa có giá trị đúng.
* **Quên kiểm tra trạng thái không thể đạt tới:** Ví dụ cộng `1` vào `INF` mà không kiểm tra trước.
* **Sai chỉ số:** Nhầm giữa mảng đánh số từ `0` và mảng đánh số từ `1`.
* **Tràn số:** Số cách hoặc chi phí có thể vượt giới hạn kiểu dữ liệu; nếu đề yêu cầu modulo, cần lấy modulo đúng chỗ.
* **Đệ quy quá sâu:** Top-down vẫn sử dụng ngăn xếp lời gọi và có thể gặp lỗi tràn ngăn xếp.
* **Ước lượng sai độ phức tạp:** Không chỉ đếm số phần tử `dp`, mà còn phải đếm số lựa chọn được thử để tính mỗi phần tử.

### 7.4. Những điều cần nhớ

Điểm mấu chốt của DP là **xây dựng bài toán lớn từ những bài toán con đã biết kết quả và tránh tính lại một trạng thái không cần thiết**.

Khi chưa tìm được lời giải, hãy bắt đầu bằng câu hỏi:

**"Nếu đã biết đáp án của một số bài toán nhỏ hơn, mình có thể dùng chúng để tính đáp án hiện tại không?"**

Sau đó thử xác định `dp`, công thức chuyển và trường hợp cơ sở. Đây thường là bước khó nhất, đồng thời cũng là kỹ năng quan trọng nhất khi học quy hoạch động.

------------------------------------------------------------------------

## 8. Bài tập áp dụng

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
