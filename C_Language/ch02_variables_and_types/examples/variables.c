/*
 * variables.c - 각 자료형의 선언, 초기화, 출력 예제
 *
 * 설명: C언어의 기본 자료형을 선언하고 값을 출력하는 방법을 보여준다.
 * 컴파일: gcc variables.c -o variables
 * 실행: ./variables
 */

#include <stdio.h>

int main(void)
{
    /* === 정수형 변수 === */
    char c = 'A';                   /* 문자형 (1바이트) */
    short s = 100;                  /* 짧은 정수형 (2바이트) */
    int i = 42;                     /* 정수형 (4바이트) */
    long l = 1000000L;              /* 긴 정수형 (4 또는 8바이트) */
    long long ll = 9876543210LL;    /* 매우 긴 정수형 (8바이트) */

    printf("===== 정수형 =====\n");
    printf("char      c = '%c' (ASCII: %d)\n", c, c);
    printf("short     s = %hd\n", s);
    printf("int       i = %d\n", i);
    printf("long      l = %ld\n", l);
    printf("long long ll = %lld\n", ll);
    printf("\n");

    /* === 부호 없는 정수형 === */
    unsigned char uc = 255;         /* 0 ~ 255 */
    unsigned int ui = 4000000000U;  /* 0 ~ 약 42억 */

    printf("===== 부호 없는 정수형 =====\n");
    printf("unsigned char uc = %u\n", uc);
    printf("unsigned int  ui = %u\n", ui);
    printf("\n");

    /* === 실수형 변수 === */
    float f = 3.14f;               /* 단정밀도 실수 (4바이트), f 접미사 */
    double d = 3.141592653589793;  /* 배정밀도 실수 (8바이트) */

    printf("===== 실수형 =====\n");
    printf("float  f = %f\n", f);
    printf("float  f = %.2f (소수점 2자리)\n", f);
    printf("double d = %f\n", d);
    printf("double d = %.15f (소수점 15자리)\n", d);
    printf("\n");

    /* === 부동소수점 오차 확인 === */
    printf("===== 부동소수점 오차 =====\n");
    printf("0.1 + 0.2 = %.20f\n", 0.1 + 0.2);
    printf("(정확히 0.3이 아님에 주의!)\n");
    printf("\n");

    /* === 문자형과 ASCII === */
    printf("===== 문자와 ASCII =====\n");
    char letter = 'A';
    printf("문자 '%c'의 ASCII 코드: %d\n", letter, letter);
    printf("ASCII 코드 97에 해당하는 문자: %c\n", 97);
    printf("'0'의 ASCII 코드: %d\n", '0');
    printf("'9'의 ASCII 코드: %d\n", '9');
    printf("\n");

    /* === 정수 리터럴의 진법 표현 === */
    int dec = 100;      /* 10진수 */
    int oct = 0144;     /* 8진수 (0으로 시작) */
    int hex = 0x64;     /* 16진수 (0x로 시작) */

    printf("===== 진법 표현 =====\n");
    printf("10진수: %d\n", dec);
    printf("8진수 0144 → 10진수: %d\n", oct);
    printf("16진수 0x64 → 10진수: %d\n", hex);
    printf("100을 8진수로: %o\n", dec);
    printf("100을 16진수로: %x\n", dec);
    printf("\n");

    /* === 상수 (const) === */
    const double PI = 3.14159265358979;
    const int MAX_SCORE = 100;

    printf("===== 상수 =====\n");
    printf("PI = %.10f\n", PI);
    printf("MAX_SCORE = %d\n", MAX_SCORE);
    /* PI = 3.0;  ← 이 줄의 주석을 해제하면 컴파일 오류 발생 */

    return 0;
}
