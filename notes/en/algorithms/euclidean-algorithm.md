# Euclidean Algorithm and Its Applications

> **Topics:** Number Theory · Greatest Common Divisor · Diophantine Equations · Modular Arithmetic                
> **Vietnamese version:** [Thuật toán Euclid và các ứng dụng](../../vi/algorithms/euclidean-algorithm.md)

**Main contents:**
* Euclidean Algorithm
- The Extended Euclidean Algorithm
- Linear Diophantine Equations in Two Variables
- Modular Inverses

**Conventions:**
- In explanations and code, assume that $a,b$ are non-negative integers and are not both zero.
- In the Diophantine section, we consider $a,b>0$.

------------------------------------------------------------------------

## 1. The Euclidean Algorithm

### 1.1. Idea

The Euclidean algorithm finds the **greatest common divisor** (GCD) of two integers.

Its recursive definition is:

$$
\gcd(a,b)=
\begin{cases}
a, & \text{if } b=0,\\
\gcd(b,\ a\bmod b), & \text{if } b\ne 0.
\end{cases}
$$

In simple terms:

1. If the second number is 0, the result is the first number.
2. Otherwise, replace the pair $(a,b)$ with $(b,a\bmod b)$.
3. Repeat until the second number becomes 0.

### 1.2. Why is the algorithm correct?

The key observation is that the pairs $(a,b)$ and $(b,a-b)$ have the same set of common divisors, provided that $a\ge b$.

**First direction:** If $d$ divides both $a$ and $b$, then:

$$
d\mid a,\quad d\mid b
\Rightarrow d\mid(a-b).
$$

Therefore, $d$ is also a common divisor of $b$ and $a-b$.

**Reverse direction:** If $d'$ is a common divisor of $b$ and $a-b$, then:

$$
d'\mid b,\quad d'\mid(a-b)
$$

We obtain:

$$
d'\mid\big((a-b)+b\big)
\Rightarrow d'\mid a.
$$

Thus, $d'$ is also a common divisor of $a$ and $b$.

From these two directions, we have:

$$
\gcd(a,b)=\gcd(b,a-b).
$$

By repeatedly subtracting $b$ from $a$, we can subtract $b$ several times. The remaining value is exactly the remainder $a\bmod b$. Therefore:

$$
\boxed{\gcd(a,b)=\gcd(b,a\bmod b)}
$$

This is the transition rule used by the Euclidean algorithm.

### 1.3. Example

Find $\gcd(85,55)$:

| $a$ | $b$ | $a\bmod b$ |
|----:|----:|-----------:|
|  85 |  55 |         30 |
|  55 |  30 |         25 |
|  30 |  25 |          5 |
|  25 |   5 |          0 |

When the remainder becomes 0, the GCD is the divisor from that step:

$$
\gcd(85,55)=5.
$$

The repeated process can be visualized as follows:

``` mermaid
flowchart TD
    A["Start with a, b"] --> B{"b = 0?"}
    B -- "Yes" --> C["Return a"]
    B -- "No" --> D["Replace (a, b) with (b, a mod b)"]
    D --> B
```

### 1.4. C++ Implementation

If you only need to find the GCD in a contest, you usually do not need to implement the algorithm yourself. C++17 and later provide `std::gcd` in the `<numeric>` header:

``` cpp
#include <bits/stdc++.h>

using namespace std;

int main() {
    long long a = 85, b = 55;

    cout << gcd(a, b) << '\n'; // 5
	cout << __gcd(a, b) << '\n'; // 5 
}
```

Both function calls produce the correct result and have the same time complexity.

### 1.5. Complexity

The remainder-based Euclidean algorithm has a time complexity of:

$$
O(\log(\min(a,b))).
$$

------------------------------------------------------------------------

## 2. The Extended Euclidean Algorithm

### 2.1. The problem

Given two integers $a,b$, let:

$$
d=\gcd(a,b).
$$

The Extended Euclidean Algorithm finds two integer coefficients $x,y$ such that:

$$
\boxed{ax+by=d}
$$

According to Bézout's identity, such integer coefficients always exist.

**Example:** Let $a=55,\ b=85$, so $d=5$. One valid pair of coefficients is:

$$
(x,y)=(-3,2)
$$

because:

$$
55(-3)+85(2)=-165+170=5.
$$

### 2.2. The backtracking idea

We start with the Euclidean algorithm. When the algorithm terminates, the final state is:

$$
a=d,\quad b=0.
$$

At this point, choose:

$$
x=1,\quad y=0
$$

Then we immediately have:

$$
ax+by=d\cdot1+0\cdot0=d.
$$

This is the **base case**. Starting from this final state, we trace the previous steps backward to recover the coefficients $x,y$.

### 2.3. Deriving the back-substitution formula

Consider an arbitrary step of the Euclidean algorithm:

$$
a_0=qb_0+r,\qquad 0\le r<b_0
$$

where:

$$
q=\left\lfloor\frac{a_0}{b_0}\right\rfloor,\qquad
r=a_0\bmod b_0.
$$

At the next step, the algorithm moves to the pair:

$$
a_1=b_0,\qquad b_1=r.
$$

Assume that we already know the two coefficients $x_1,y_1$ for the next step:

$$
d=a_1x_1+b_1y_1.
$$

Substitute $a_1=b_0$ and $b_1=r$:

$$
\begin{aligned}
d &= b_0x_1+ry_1\\
  &= b_0x_1+(a_0-qb_0)y_1\\
  &= a_0y_1+b_0(x_1-qy_1).
\end{aligned}
$$

Compare this with the form we need:

$$
d=a_0x_0+b_0y_0,
$$

we obtain:

$$
\boxed{x_0=y_1,\qquad y_0=x_1-qy_1}
$$

This is the most important formula in the Extended Euclidean Algorithm: once we know the coefficients at the next step, we can calculate the coefficients at the current step.

### 2.4. Reference implementation (C++23)

``` cpp
#include <bits/stdc++.h>

using namespace std;

// Assumption: a, b are non-negatives and both are not equals 0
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

### 2.5. Complexity

The Extended Euclidean Algorithm follows the same sequence of remainder operations as the basic Euclidean algorithm, while also updating two coefficients. Therefore, its time complexity is:

$$
O(\log(\min(a,b))).
$$

------------------------------------------------------------------------

## 3. Linear Diophantine Equations in Two Variables

### 3.1. The equation

A linear Diophantine equation in two variables has the form:

$$
ax+by=c,\qquad a,b,c\in\mathbb Z.
$$

In this section, we consider $a,b>0$ and focus only on **integer solutions** $x,y$.

Let:

$$
d=\gcd(a,b).
$$

By Bézout's identity, the equation has an integer solution if and only if:

$$
\boxed{d\mid c}
$$

- If $c$ is not divisible by $d$, the equation has no integer solution.
- If $c$ is divisible by $d$, the equation has integer solutions; starting from one particular solution, we can find all the others.

### 3.2. Finding one particular solution

Use the Extended Euclidean Algorithm to find $x',y'$ such that:

$$
ax'+by'=d.
$$

Since $d\mid c$, multiply both sides by $\frac{c}{d}$:

$$
a\left(x'\frac{c}{d}\right)
+b\left(y'\frac{c}{d}\right)=c.
$$

Therefore, one particular solution is:

$$
\boxed{x_0=x'\frac{c}{d},\qquad
y_0=y'\frac{c}{d}}
$$

### 3.3. Finding the general solution

Suppose that, starting from a particular solution $(x_0,y_0)$, we increase $x_0$ by $k$ and decrease $y_0$ by $g$:

$$
x=x_0+k,\qquad y=y_0-g.
$$

Substitute these expressions into the equation:

$$
a(x_0+k)+b(y_0-g)=c.
$$

Since $ax_0+by_0=c$, the changes must satisfy:

$$
ak-bg=0
$$

or:

$$
\frac{a}{d}k=\frac{b}{d}g.
$$

We also know that:

$$
\gcd\left(\frac{a}{d},\frac{b}{d}\right)=1.
$$

Since the two coefficients are coprime, there must be an integer $t$ such that:

$$
k=t\frac{b}{d},\qquad
g=t\frac{a}{d}.
$$

Therefore, all integer solutions can be expressed as:

$$
\boxed{
\begin{aligned}
x &= x_0+t\frac{b}{d}\\
y &= y_0-t\frac{a}{d}
\end{aligned}
\quad (t\in\mathbb Z)
}
$$

### 3.4. Example

Solve the equation:

$$
6x+9y=30.
$$

We have:

$$
d=\gcd(6,9)=3,\qquad 3\mid30.
$$

One result from the Extended Euclidean Algorithm is:

$$
6(-1)+9(1)=3.
$$

This gives the particular solution:

$$
x_0=-1\cdot\frac{30}{3}=-10,
\qquad
y_0=1\cdot\frac{30}{3}=10.
$$

The general solution is:

$$
\boxed{
x=-10+3t,\qquad y=10-2t,\quad t\in\mathbb Z
}
$$

Substitute it back into the equation:

$$
6(-10+3t)+9(10-2t)=30.
$$

The terms containing $t$ cancel out, so every integer value of $t$ gives a valid solution.

### 3.5. Steps to remember

1.  Calculate $d=\gcd(a,b)$.
2.  Check whether $d\mid c$. If not, conclude that there is no integer solution.
3.  Use the Extended Euclidean Algorithm to find $x',y'$ such that $ax'+by'=d$.
4.  Calculate the particular solution $x_0,y_0$.
5.  Write the general solution using the integer parameter $t$.

------------------------------------------------------------------------

## 4. Modular Inverses

### 4.1. Definition

An integer $g$ is called the **modular inverse of $a$ modulo $m$** if:

$$
\boxed{ag\equiv1\pmod m}
$$

It can be written as:

$$
g\equiv a^{-1}\pmod m.
$$

Remember that $a^{-1}$ here means a modular inverse, not ordinary division over the real numbers.

**Example:** The modular inverse of $7$ modulo $10$ is $3$, because:

$$
7\cdot3=21\equiv1\pmod{10}.
$$

### 4.2. When does a modular inverse exist?

The modular inverse of $a$ modulo $m$ exists if and only if:

$$
\boxed{\gcd(a,m)=1}
$$

In other words, $a$ and $m$ must be coprime.

### 4.3. Finding an inverse using the Extended Euclidean Algorithm

To find $g$, solve the equation:

$$
ax+my=1.
$$

This is exactly a linear Diophantine equation in two variables.

If $\gcd(a,m)=1$, the Extended Euclidean Algorithm finds $x,y$ such that:

$$
ax+my=1.
$$

Rearranging gives:

$$
ax-1=-my.
$$

Therefore:

$$
ax\equiv1\pmod m.
$$

Hence:

$$
\boxed{x\equiv a^{-1}\pmod m}
$$

So the coefficient $x$ is the modular inverse. When the result is needed in the range $[0,m-1]$, normalize it as follows:

``` cpp
x = (x % m + m) % m;
```

### 4.4. Reference implementation (C++23)

The code below reuses the `extended_gcd` function from the previous section:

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

### 4.5. Application: division under modulo

In problems involving large numbers, we often calculate a result modulo $m$ after division.

For example, consider a problem that asks us to calculate a large binomial coefficient modulo $m$:

$$
\binom nk=\frac{n!}{k!(n-k)!}.
$$

Under modular arithmetic, we cannot perform ordinary division as we do with real numbers. Instead, we need to use a modular inverse:

$$
\binom nk
\equiv
n!\cdot\big(k!(n-k)!\big)^{-1}
\pmod m.
$$

An important condition is that the denominator must have a modular inverse modulo $m$, meaning it must be coprime to $m$.

**When $m$ is prime:** By Fermat's Little Theorem, if $a\not\equiv0\pmod m$, then:

$$
\boxed{a^{-1}\equiv a^{m-2}\pmod m}
$$

This power can be calculated using binary exponentiation.

**In the general case:** Use the Extended Euclidean Algorithm to solve:

$$
ax+my=1.
$$

Then $x\bmod m$ is the modular inverse of $a$, provided that the GCD is 1.

Most combination problems use a prime modulus $m$ together with the condition $n<m$. In that case, we can use modular inverses for the denominator without separately checking whether the inverse exists.

------------------------------------------------------------------------

## 5. Practice Problems

1. [Beautiful Numbers - Codeforces 300C](https://codeforces.com/problemset/problem/300/C)

2. [Modular Multiplicative Inverse - DMOJ modinv](https://dmoj.ca/problem/modinv)

3. [Modular Arithmetic - Kattis modulararithmetic](https://open.kattis.com/problems/modulararithmetic)

4. [Expected Median - Codeforces 1999F](https://codeforces.com/problemset/problem/1999/F)

5. [Ebony and Ivory - Codeforces 633A](https://codeforces.com/problemset/problem/633/A)

6. [Số nguyên - VNOJ integer7](https://oj.vnoi.info/problem/integer7)

7. [Gift Dilemma - UVa 12775](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=4628)
