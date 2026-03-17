# Chapter 5: 연습문제

## 연습문제 1: 기본 함수 작성

다음 함수들을 작성하고 `main`에서 테스트하시오.

1. `int power(int base, int exp)` - 거듭제곱을 계산한다 (예: power(2, 10) = 1024)
2. `int gcd(int a, int b)` - 두 수의 최대공약수를 구한다 (유클리드 호제법 사용)
3. `int lcm(int a, int b)` - 두 수의 최소공배수를 구한다 (lcm = a * b / gcd)

**출력 예시:**
```
power(2, 10) = 1024
power(3, 5) = 243
gcd(12, 8) = 4
gcd(21, 14) = 7
lcm(4, 6) = 12
lcm(15, 20) = 60
```

---

## 연습문제 2: 소수 판별 함수

`int is_prime(int n)` 함수를 작성하시오. n이 소수이면 1, 아니면 0을 반환한다. 이 함수를 활용하여 1~200 사이의 모든 소수를 출력하시오.

**추가 과제:** 쌍둥이 소수(차이가 2인 소수 쌍, 예: 11과 13)도 함께 출력하시오.

---

## 연습문제 3: 재귀함수 연습

다음을 재귀함수로 구현하시오.

1. `int sum_digits(int n)` - 각 자릿수의 합을 구한다 (예: sum_digits(1234) = 10)
2. `void print_binary(int n)` - 정수를 2진수로 출력한다
3. `int power_recursive(int base, int exp)` - 거듭제곱을 재귀로 구한다

**출력 예시:**
```
sum_digits(1234) = 10
sum_digits(9999) = 36
print_binary(13) = 1101
power_recursive(2, 8) = 256
```

---

## 연습문제 4: static 변수 활용

함수 호출 횟수를 기록하고, 호출할 때마다 누적 합계를 계산하는 함수를 작성하시오.

```c
double running_average(int new_value);
```

이 함수는 새로운 값을 받아 **지금까지 입력된 모든 값의 평균**을 반환한다. (static 변수로 합계와 호출 횟수를 유지)

**출력 예시:**
```
입력: 10 → 평균: 10.00
입력: 20 → 평균: 15.00
입력: 30 → 평균: 20.00
입력: 40 → 평균: 25.00
```

---

## 연습문제 5: 하노이의 탑

재귀함수를 이용하여 **하노이의 탑** 문제를 해결하시오.

n개의 원반을 기둥 A에서 기둥 C로 옮기되, 기둥 B를 보조로 사용한다.

**규칙:**
1. 한 번에 하나의 원반만 옮길 수 있다
2. 큰 원반 위에 작은 원반만 올릴 수 있다

**출력 예시 (n=3):**
```
원반 3개의 하노이의 탑:
원반 1: A → C
원반 2: A → B
원반 1: C → B
원반 3: A → C
원반 1: B → A
원반 2: B → C
원반 1: A → C
총 이동 횟수: 7
```

**힌트:**
```c
void hanoi(int n, char from, char to, char via) {
    if (n == 1) {
        printf("원반 1: %c → %c\n", from, to);
        return;
    }
    hanoi(n - 1, from, via, to);     /* n-1개를 보조 기둥으로 */
    printf("원반 %d: %c → %c\n", n, from, to);
    hanoi(n - 1, via, to, from);     /* n-1개를 목표 기둥으로 */
}
```

---

## 연습문제 6: 간이 계산기 (함수 분리)

Chapter 4의 계산기 프로그램을 함수를 사용하여 다시 작성하시오. 다음 함수들을 구현할 것:

```c
void print_menu(void);           /* 메뉴 출력 */
double add(double a, double b);  /* 덧셈 */
double sub(double a, double b);  /* 뺄셈 */
double mul(double a, double b);  /* 곱셈 */
double divide(double a, double b); /* 나눗셈 (0 체크 포함) */
```

`main`에서는 메뉴 출력, 입력, 함수 호출만 담당하도록 구조화하시오.
