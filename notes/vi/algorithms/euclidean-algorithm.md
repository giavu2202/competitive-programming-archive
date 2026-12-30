# Thuật toán Euclid và các ứng dụng

> **Chủ đề:** Số học · Ước chung lớn nhất · Diophantine · Modulo      
> **Phiên bản tiếng Anh:** [Euclidean Algorithm and Its Applications](../../en/algorithms/euclidean-algorithm.md)

**Nội dung chính:**
* Thuật toán Euclid
* Thuật toán Euclid mở rộng
* Phương trình Diophantine tuyến tính hai ẩn
* Nghịch đảo modulo

**Quy ước:** 
* Trong phần trình bày và code dưới, coi $a,b$ là các số nguyên không âm và không cùng bằng 0
* Ở phần Diophantine, ta xét $a,b>0$.

------------------------------------------------------------------------

## 1. Thuật toán Euclid

### 1.1. Ý tưởng

Thuật toán Euclid tìm **ước chung lớn nhất** (GCD — Greatest Common Divisor) của hai số nguyên.

Ta có định nghĩa đệ quy:

$$
\gcd(a,b)=
\begin{cases}
a, & \text{nếu } b=0,\\
\gcd(b,\ a\bmod b), & \text{nếu } b\ne 0.
\end{cases}
$$

Nói đơn giản:

1. Nếu số thứ hai bằng 0, kết quả là số thứ nhất.
2. Nếu chưa bằng 0, thay cặp $(a,b)$ bằng $(b,a\bmod b)$.
3. Lặp lại cho đến khi số thứ hai bằng 0.

### 1.2. Vì sao thuật toán đúng?

Điểm mấu chốt là hai cặp số $(a,b)$ và $(b,a-b)$ có cùng tập ước chung, khi $a\ge b$.

**Chiều thứ nhất:** Nếu $d$ là ước chung của $a$ và $b$, thì:

$$
d\mid a,\quad d\mid b
\Rightarrow d\mid(a-b).
$$

Vì vậy, $d$ cũng là ước chung của $b$ và $a-b$.

**Chiều ngược lại:** Nếu $d'$ là ước chung của $b$ và $a-b$, thì:

$$
d'\mid b,\quad d'\mid(a-b)
$$

Suy ra:

$$
d'\mid\big((a-b)+b\big)
\Rightarrow d'\mid a.
$$

Vậy $d'$ cũng là ước chung của $a$ và $b$.

Từ hai chiều trên, ta có:

$$
\gcd(a,b)=\gcd(b,a-b).
$$

Áp dụng phép trừ liên tiếp, ta có thể trừ $b$ khỏi $a$ nhiều lần. 
Phần còn lại chính là số dư $a\bmod b$. 
Do đó:

$$
\boxed{\gcd(a,b)=\gcd(b,a\bmod b)}
$$

Đó chính là quy tắc chuyển trạng thái của thuật toán Euclid.

### 1.3. Minh họa

Tính $\gcd(85,55)$:

| $a$ | $b$ | $a\bmod b$ |
|----:|----:|-----------:|
|  85 |  55 |         30 |
|  55 |  30 |         25 |
|  30 |  25 |          5 |
|  25 |   5 |          0 |

Khi số dư bằng 0, GCD là số chia ở bước đó:

$$
\gcd(85,55)=5.
$$

Có thể hình dung quá trình lặp như sau:

``` mermaid
flowchart TD
    A["Bắt đầu với a, b"] --> B{"b = 0?"}
    B -- "Có" --> C["Trả về a"]
    B -- "Không" --> D["Thay (a, b) bằng (b, a mod b)"]
    D --> B
```

### 1.4. Cài đặt trong C++

Nếu chỉ cần tìm GCD trong bài thi, bạn thường không cần tự cài đặt thuật toán. 
C++17 trở lên đã có `std::gcd` trong thư viện `<numeric>`:

``` cpp
#include <bits/stdc++.h>

using namespace std;

int main() {
    long long a = 85, b = 55;

    cout << gcd(a, b) << '\n'; // 5
	cout << __gcd(a, b) << '\n'; // 5 
}
```

Cả 2 cách gọi hàm đều cho ra kết quả chính xác và có cùng độ phức tạp.

### 1.5. Độ phức tạp

Thuật toán Euclid dùng phép chia lấy dư có độ phức tạp:

$$
O(\log(\min(a,b))).
$$

------------------------------------------------------------------------

## 2. Thuật toán Euclid mở rộng

### 2.1. Bài toán cần giải

Với hai số nguyên $a,b$, đặt:

$$
d=\gcd(a,b).
$$

Thuật toán Euclid mở rộng tìm hai hệ số nguyên $x,y$ sao cho:

$$
\boxed{ax+by=d}
$$

Theo bổ đề Bézout, luôn tồn tại hai hệ số nguyên như vậy.

**Ví dụ:** Với $a=55,\ b=85$, ta có $d=5$. Một cặp hệ số đúng là:

$$
(x,y)=(-3,2)
$$

vì:

$$
55(-3)+85(2)=-165+170=5.
$$
### 2.2. Ý tưởng truy vết

Ta bắt đầu từ thuật toán Euclid. 
Khi thuật toán kết thúc, trạng thái cuối cùng là:

$$
a=d,\quad b=0.
$$

Khi đó, chọn:

$$
x=1,\quad y=0
$$

ta có ngay:

$$
ax+by=d\cdot1+0\cdot0=d.
$$

Đây là **điều kiện dừng**. Từ trạng thái cuối này, ta truy ngược các bước trước để tìm lại hệ số $x,y$.

### 2.3. Công thức truy vết

Xét một bước bất kỳ của thuật toán Euclid:

$$
a_0=qb_0+r,\qquad 0\le r<b_0
$$

Trong đó:

$$
q=\left\lfloor\frac{a_0}{b_0}\right\rfloor,\qquad
r=a_0\bmod b_0.
$$

Ở bước tiếp theo, thuật toán chuyển sang cặp:

$$
a_1=b_0,\qquad b_1=r.
$$

Giả sử ta đã biết hai hệ số $x_1,y_1$ của bước tiếp theo:

$$
d=a_1x_1+b_1y_1.
$$

Thay $a_1=b_0$, $b_1=r$ vào:

$$
\begin{aligned}
d &= b_0x_1+ry_1\\
  &= b_0x_1+(a_0-qb_0)y_1\\
  &= a_0y_1+b_0(x_1-qy_1).
\end{aligned}
$$

So sánh với dạng cần tìm:

$$
d=a_0x_0+b_0y_0,
$$

ta suy ra:

$$
\boxed{x_0=y_1,\qquad y_0=x_1-qy_1}
$$

Đây là công thức quan trọng nhất của Euclid mở rộng: biết hệ số ở bước sau thì tính ngược được hệ số ở bước hiện tại.

### 2.4. Cài đặt tham khảo (C++23)

``` cpp
#include <bits/stdc++.h>

using namespace std;

// Giả định: a, b không âm và không cùng bằng 0
long long extended_gcd(long long a, long long b,
                       long long& x, long long& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }

    long long x1, y1;
    long long d = extended_gcd(b, a % b, x1, y1);

    x = y1;
    y = x1 - (a / b) * y1;

    return d;
}

int main() {
    long long a = 55, b = 85;
    long long x, y;

    long long d = extended_gcd(a, b, x, y);

    cout << d << '\n';             // 5
    cout << x << ' ' << y << '\n'; // -3 2
    cout << a * x + b * y << '\n'; // 5
}
```

### 2.5. Độ phức tạp

Euclid mở rộng thực hiện cùng chuỗi bước chia lấy dư như Euclid cơ bản, đồng thời cập nhật thêm hai hệ số nên có độ phức tạp:

$$
O(\log(\min(a,b))).
$$

------------------------------------------------------------------------

## 3. Phương trình Diophantine tuyến tính hai ẩn

### 3.1. Dạng phương trình

Phương trình Diophantine tuyến tính hai ẩn có dạng:

$$
ax+by=c,\qquad a,b,c\in\mathbb Z.
$$

Trong phần này, ta xét $a,b>0$ và chỉ quan tâm đến **nghiệm nguyên** $x,y$.

Đặt:

$$
d=\gcd(a,b).
$$

Theo bổ đề Bézout, phương trình có nghiệm nguyên khi và chỉ khi:

$$
\boxed{d\mid c}
$$

- Nếu $c$ không chia hết cho $d$, phương trình không có nghiệm nguyên.
- Nếu $c$ chia hết cho $d$, phương trình có nghiệm nguyên; từ một nghiệm cơ sở, ta tìm được toàn bộ nghiệm còn lại.

### 3.2. Tìm một nghiệm cơ sở

Dùng Euclid mở rộng, tìm $x',y'$ sao cho:

$$
ax'+by'=d.
$$

Vì $d\mid c$, nhân hai vế với $\frac{c}{d}$:

$$
a\left(x'\frac{c}{d}\right)
+b\left(y'\frac{c}{d}\right)=c.
$$

Do đó, một nghiệm cơ sở là:

$$
\boxed{x_0=x'\frac{c}{d},\qquad
y_0=y'\frac{c}{d}}
$$

### 3.3. Tìm nghiệm tổng quát

Giả sử từ nghiệm cơ sở $(x_0,y_0)$, ta tăng $x_0$ thêm $k$ và giảm $y_0$ đi $g$:

$$
x=x_0+k,\qquad y=y_0-g.
$$

Thay vào phương trình:

$$
a(x_0+k)+b(y_0-g)=c.
$$

Vì $ax_0+by_0=c$, phần thay đổi phải thỏa mãn:

$$
ak-bg=0
$$

hay:

$$
\frac{a}{d}k=\frac{b}{d}g.
$$

Mà:

$$
\gcd\left(\frac{a}{d},\frac{b}{d}\right)=1.
$$

Vì hai hệ số đã nguyên tố cùng nhau, ta suy ra tồn tại $t\in\mathbb Z$ sao cho:

$$
k=t\frac{b}{d},\qquad
g=t\frac{a}{d}.
$$

Vậy toàn bộ nghiệm nguyên được biểu diễn bởi:

$$
\boxed{
\begin{aligned}
x &= x_0+t\frac{b}{d}\\
y &= y_0-t\frac{a}{d}
\end{aligned}
\quad (t\in\mathbb Z)
}
$$

### 3.4. Ví dụ

Giải phương trình:

$$
6x+9y=30.
$$

Ta có:

$$
d=\gcd(6,9)=3,\qquad 3\mid30.
$$

Một kết quả của Euclid mở rộng là:

$$
6(-1)+9(1)=3.
$$

Suy ra nghiệm cơ sở:

$$
x_0=-1\cdot\frac{30}{3}=-10,
\qquad
y_0=1\cdot\frac{30}{3}=10.
$$

Nghiệm tổng quát:

$$
\boxed{
x=-10+3t,\qquad y=10-2t,\quad t\in\mathbb Z
}
$$

Thay lại vào phương trình:

$$
6(-10+3t)+9(10-2t)=30.
$$

Hai phần chứa $t$ triệt tiêu, nên mọi $t$ nguyên đều cho một nghiệm.

### 3.5. Các bước giải cần nhớ

1.  Tính $d=\gcd(a,b)$.
2.  Kiểm tra $d\mid c$. Nếu không, kết luận vô nghiệm nguyên.
3.  Dùng Euclid mở rộng tìm $x',y'$ với $ax'+by'=d$.
4.  Tính nghiệm cơ sở $x_0,y_0$.
5.  Viết nghiệm tổng quát theo tham số nguyên $t$.

------------------------------------------------------------------------

## 4. Nghịch đảo modulo

### 4.1. Định nghĩa

Một số nguyên $g$ được gọi là **nghịch đảo modulo của $a$ theo modulo $m$** nếu:

$$
\boxed{ag\equiv1\pmod m}
$$

Có thể ký hiệu:

$$
g\equiv a^{-1}\pmod m.
$$

Hãy nhớ rằng $a^{-1}$ ở đây là nghịch đảo modulo, không phải phép chia thông thường trong số thực.

**Ví dụ:** Nghịch đảo modulo của $7$ theo modulo $10$ là $3$, vì:

$$
7\cdot3=21\equiv1\pmod{10}.
$$

### 4.2. Khi nào nghịch đảo modulo tồn tại?

Nghịch đảo modulo của $a$ theo modulo $m$ tồn tại khi và chỉ khi:

$$
\boxed{\gcd(a,m)=1}
$$

Nói cách khác, $a$ và $m$ phải nguyên tố cùng nhau.

### 4.3. Tìm nghịch đảo bằng Euclid mở rộng

Muốn tìm $g$, ta giải phương trình:

$$
ax+my=1.
$$

Đây chính là một phương trình Diophantine tuyến tính hai ẩn.

Nếu $\gcd(a,m)=1$, Euclid mở rộng tìm được $x,y$ sao cho:

$$
ax+my=1.
$$

Chuyển vế:

$$
ax-1=-my.
$$

Do đó:

$$
ax\equiv1\pmod m.
$$

Suy ra:

$$
\boxed{x\equiv a^{-1}\pmod m}
$$

Vì vậy, hệ số $x$ tìm được chính là nghịch đảo modulo. 
Khi cần kết quả trong đoạn $[0,m-1]$, chuẩn hóa bằng:

``` cpp
x = (x % m + m) % m;
```

### 4.4. Cài đặt tham khảo (C++23)

Đoạn code dưới đây dùng lại hàm `extended_gcd` ở phần trước:

``` cpp
#include <bits/stdc++.h>

using namespace std;

long long extended_gcd(long long a, long long b,
                       long long& x, long long& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }

    long long x1, y1;
    long long d = extended_gcd(b, a % b, x1, y1);

    x = y1;
    y = x1 - (a / b) * y1;

    return d;
}

long long mod_inverse(long long a, long long m) {
    if (m <= 1) return -1;

    long long x, y;
    long long d = extended_gcd(a, m, x, y);

    if (d != 1) return -1;

    x = (x % m + m) % m;
    return x;
}

int main() {
    long long a = 7, m = 10;
    long long inv = mod_inverse(a, m);

    if (inv != -1)
        cout << inv << '\n'; // 3
    else
        cout << "Inverse does not exist\n";
}
```

### 4.5. Ứng dụng: phép chia trong modulo

Trong các bài toán có số lớn hường yêu cầu tính kết quả sau khi chia lấy dư theo modulo $m$.

Ví dụ với tổ hợp:

$$
\binom nk=\frac{n!}{k!(n-k)!}.
$$

Trong modulo, ta không thể chia trực tiếp như số thực. Ta cần dùng nghịch đảo modulo:

$$
\binom nk
\equiv
n!\cdot\big(k!(n-k)!\big)^{-1}
\pmod m.
$$

Điều kiện quan trọng: mẫu số phải có nghịch đảo modulo $m$, tức phải nguyên tố cùng nhau với $m$.

**Trường hợp $m$ là số nguyên tố:** Theo định lý Fermat nhỏ, nếu $a\not\equiv0\pmod m$, ta có:

$$
\boxed{a^{-1}\equiv a^{m-2}\pmod m}
$$

Có thể tính lũy thừa này bằng thuật toán lũy thừa nhị phân (binary exponentiation).

**Trường hợp tổng quát:** Dùng Euclid mở rộng để giải:

$$
ax+my=1.
$$

Khi đó $x\bmod m$ là nghịch đảo modulo của $a$, nếu GCD bằng 1.

Đa số các bài tập tổ hợp sẽ cho $m$ là số nguyên tố cùng điều kiện $n < m$ nên ta có thể sử dụng modulo nghịch đảo cho mẫu số mà không cần kiểm tra các điều kiện để tồn tại modulo. 

------------------------------------------------------------------------

## 5. Bài tập áp dụng

1. [Beautiful Numbers - Codeforces 300C](https://codeforces.com/problemset/problem/300/C)

2. [Modular Multiplicative Inverse - DMOJ modinv](https://dmoj.ca/problem/modinv)

3. [Modular Arithmetic - Kattis modulararithmetic](https://open.kattis.com/problems/modulararithmetic)

4. [Expected Median - Codeforces 1999F](https://codeforces.com/problemset/problem/1999/F)

5. [Ebony and Ivory - Codeforces 633A](https://codeforces.com/problemset/problem/633/A)

6. [Số nguyên - VNOJ integer7](https://oj.vnoi.info/problem/integer7)

7. [Gift Dilemma - UVa 12775](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=4628)
