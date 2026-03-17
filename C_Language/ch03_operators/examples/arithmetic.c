/*
 * arithmetic.c - 산술 연산자 예제
 *
 * 설명: 산술 연산자(+, -, *, /, %)와 나머지 연산의 활용을 보여준다.
 * 컴파일: gcc arithmetic.c -o arithmetic
 * 실행: ./arithmetic
 */

#include <stdio.h>

int main(void)
{
    int a = 17, b = 5;

    /* === 기본 산술 연산 === */
    printf("===== 기본 산술 연산 =====\n");
    printf("a = %d, b = %d\n\n", a, b);
    printf("a + b = %d\n", a + b);   /* 덧셈 */
    printf("a - b = %d\n", a - b);   /* 뺄셈 */
    printf("a * b = %d\n", a * b);   /* 곱셈 */
    printf("a / b = %d\n", a / b);   /* 정수 나눗셈 (소수점 버림) */
    printf("a %% b = %d\n", a % b);  /* 나머지 (%% → % 출력) */
    printf("\n");

    /* === 정수 나눗셈 vs 실수 나눗셈 === */
    printf("===== 정수 나눗셈 vs 실수 나눗셈 =====\n");
    printf("17 / 5   = %d (정수 나눗셈: 소수점 버림)\n", 17 / 5);
    printf("17.0 / 5 = %f (실수 나눗셈)\n", 17.0 / 5);
    printf("(double)17 / 5 = %f (캐스팅 활용)\n", (double)17 / 5);
    printf("\n");

    /* === 나머지 연산의 활용 === */
    printf("===== 나머지 연산 활용 =====\n\n");

    /* 1. 짝수/홀수 판별 */
    int num = 27;
    printf("[짝수/홀수 판별]\n");
    printf("%d %% 2 = %d → %s\n", num, num % 2,
           (num % 2 == 0) ? "짝수" : "홀수");
    printf("\n");

    /* 2. 배수 판별 */
    printf("[배수 판별]\n");
    for (int i = 1; i <= 20; i++) {
        if (i % 3 == 0) {
            printf("%d ", i);  /* 3의 배수만 출력 */
        }
    }
    printf(" ← 1~20 중 3의 배수\n\n");

    /* 3. 자릿수 분리 */
    int number = 1234;
    int ones = number % 10;            /* 1의 자리: 4 */
    int tens = (number / 10) % 10;     /* 10의 자리: 3 */
    int hundreds = (number / 100) % 10; /* 100의 자리: 2 */
    int thousands = number / 1000;      /* 1000의 자리: 1 */

    printf("[자릿수 분리] %d\n", number);
    printf("1000의 자리: %d\n", thousands);
    printf(" 100의 자리: %d\n", hundreds);
    printf("  10의 자리: %d\n", tens);
    printf("   1의 자리: %d\n", ones);
    printf("\n");

    /* 4. 시간 변환 */
    int total_seconds = 3725;  /* 총 초 */
    int hours = total_seconds / 3600;
    int minutes = (total_seconds % 3600) / 60;
    int seconds = total_seconds % 60;

    printf("[시간 변환] %d초\n", total_seconds);
    printf("= %d시간 %d분 %d초\n", hours, minutes, seconds);
    printf("\n");

    /* === 증감 연산자 === */
    printf("===== 증감 연산자 =====\n");
    int x = 5;
    printf("초기값: x = %d\n", x);
    printf("x++ = %d (사용 후 증가)\n", x++);  /* 5 출력, x는 6 */
    printf("현재 x = %d\n", x);
    printf("++x = %d (증가 후 사용)\n", ++x);  /* x가 7, 7 출력 */
    printf("현재 x = %d\n", x);
    printf("\n");

    /* === 복합 대입 연산자 === */
    printf("===== 복합 대입 연산자 =====\n");
    int val = 100;
    printf("초기값: val = %d\n", val);

    val += 10;   /* val = val + 10 */
    printf("val += 10 → %d\n", val);

    val -= 30;   /* val = val - 30 */
    printf("val -= 30 → %d\n", val);

    val *= 2;    /* val = val * 2 */
    printf("val *= 2  → %d\n", val);

    val /= 4;    /* val = val / 4 */
    printf("val /= 4  → %d\n", val);

    val %= 7;    /* val = val % 7 */
    printf("val %%= 7  → %d\n", val);

    return 0;
}
