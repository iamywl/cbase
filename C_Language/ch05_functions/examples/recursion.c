/*
 * recursion.c - 재귀함수 예제 (팩토리얼, 피보나치)
 *
 * 설명: 재귀함수의 개념과 동작 원리를 보여준다.
 * 컴파일: gcc recursion.c -o recursion
 * 실행: ./recursion
 */

#include <stdio.h>

/* 함수 선언 */
long long factorial(int n);
int fibonacci(int n);
void print_countdown(int n);
int sum_recursive(int n);

int main(void)
{
    /* === 1. 팩토리얼 === */
    printf("===== 1. 팩토리얼 (n!) =====\n\n");

    /* 팩토리얼 정의:
     * 0! = 1 (기저 조건)
     * n! = n * (n-1)! (재귀 단계)
     */
    for (int i = 0; i <= 12; i++) {
        printf("%2d! = %lld\n", i, factorial(i));
    }
    printf("\n");

    /* 재귀 호출 과정 추적 */
    printf("[재귀 호출 과정: 5!]\n");
    printf("factorial(5)\n");
    printf("= 5 * factorial(4)\n");
    printf("= 5 * 4 * factorial(3)\n");
    printf("= 5 * 4 * 3 * factorial(2)\n");
    printf("= 5 * 4 * 3 * 2 * factorial(1)\n");
    printf("= 5 * 4 * 3 * 2 * 1\n");
    printf("= %lld\n\n", factorial(5));

    /* === 2. 피보나치 수열 === */
    printf("===== 2. 피보나치 수열 =====\n\n");

    /* 피보나치 정의:
     * F(0) = 0, F(1) = 1 (기저 조건)
     * F(n) = F(n-1) + F(n-2) (재귀 단계)
     */
    printf("피보나치 수열 (처음 15항):\n");
    for (int i = 0; i < 15; i++) {
        printf("F(%2d) = %d\n", i, fibonacci(i));
    }
    printf("\n");

    /* 재귀 피보나치의 문제점 설명 */
    printf("[주의: 재귀 피보나치의 비효율성]\n");
    printf("F(5)를 구하려면:\n");
    printf("  F(5) = F(4) + F(3)\n");
    printf("  F(4) = F(3) + F(2)     ← F(3)이 중복 계산됨!\n");
    printf("  F(3) = F(2) + F(1)     ← F(2)도 중복 계산됨!\n");
    printf("→ n이 커지면 같은 값을 수없이 다시 계산하므로 매우 느려진다.\n");
    printf("→ 반복문 또는 메모이제이션으로 해결할 수 있다.\n\n");

    /* 반복문으로 구현한 피보나치 (비교용) */
    printf("[반복문 피보나치 (효율적)]\n");
    int n = 20;
    int fib_prev = 0, fib_curr = 1, fib_next;
    printf("F(0) = 0\n");
    printf("F(1) = 1\n");
    for (int i = 2; i <= n; i++) {
        fib_next = fib_prev + fib_curr;
        fib_prev = fib_curr;
        fib_curr = fib_next;
        printf("F(%d) = %d\n", i, fib_curr);
    }
    printf("\n");

    /* === 3. 카운트다운 (void 재귀) === */
    printf("===== 3. 카운트다운 =====\n");
    print_countdown(5);
    printf("발사!\n\n");

    /* === 4. 1~n 합 (재귀) === */
    printf("===== 4. 1~n 합 (재귀) =====\n");
    int target = 10;
    printf("1 + 2 + ... + %d = %d\n", target, sum_recursive(target));
    printf("\n");

    return 0;
}

/*
 * factorial - n의 팩토리얼을 재귀적으로 계산한다
 * 기저 조건: n <= 1이면 1 반환
 * 재귀 단계: n * factorial(n - 1)
 */
long long factorial(int n)
{
    /* 기저 조건: 재귀를 멈추는 조건 */
    if (n <= 1) {
        return 1;
    }
    /* 재귀 단계: 자기 자신을 호출 */
    return (long long)n * factorial(n - 1);
}

/*
 * fibonacci - n번째 피보나치 수를 재귀적으로 계산한다
 * 기저 조건: n == 0이면 0, n == 1이면 1
 * 재귀 단계: fibonacci(n-1) + fibonacci(n-2)
 *
 * 주의: 이 구현은 이해를 위한 것으로, 효율적이지 않다.
 *       n이 30 이상이면 매우 느려진다.
 */
int fibonacci(int n)
{
    if (n == 0) return 0;   /* 기저 조건 1 */
    if (n == 1) return 1;   /* 기저 조건 2 */
    return fibonacci(n - 1) + fibonacci(n - 2);  /* 재귀 호출 */
}

/*
 * print_countdown - n부터 1까지 카운트다운을 출력한다
 * 기저 조건: n <= 0이면 종료
 */
void print_countdown(int n)
{
    if (n <= 0) {
        return;  /* 기저 조건: 아무것도 하지 않고 돌아감 */
    }
    printf("%d... ", n);
    print_countdown(n - 1);  /* n-1로 재귀 호출 */
}

/*
 * sum_recursive - 1부터 n까지의 합을 재귀적으로 계산한다
 * 기저 조건: n == 1이면 1 반환
 * 재귀 단계: n + sum_recursive(n - 1)
 */
int sum_recursive(int n)
{
    if (n == 1) return 1;
    return n + sum_recursive(n - 1);
}
