/*
 * type_casting.c - 형변환 예제
 *
 * 설명: 암시적 형변환과 명시적 형변환의 차이를 보여준다.
 * 컴파일: gcc type_casting.c -o type_casting
 * 실행: ./type_casting
 */

#include <stdio.h>

int main(void)
{
    /* === 1. 암시적 형변환 (자동 형변환) === */
    printf("===== 1. 암시적 형변환 =====\n\n");

    /* 작은 자료형 → 큰 자료형 (안전) */
    int int_val = 42;
    double double_val = int_val;  /* int → double 자동 변환 */
    printf("int %d → double %f (데이터 손실 없음)\n", int_val, double_val);

    /* 큰 자료형 → 작은 자료형 (위험! 데이터 손실 가능) */
    double pi = 3.14159;
    int truncated = pi;           /* double → int 자동 변환 (소수점 잘림) */
    printf("double %f → int %d (소수점 이하 손실!)\n", pi, truncated);

    /* char → int 자동 변환 */
    char ch = 'A';
    int ascii = ch;               /* char → int 자동 변환 */
    printf("char '%c' → int %d (ASCII 값)\n", ch, ascii);
    printf("\n");

    /* === 2. 산술 연산에서의 자동 형변환 === */
    printf("===== 2. 산술 연산에서의 자동 형변환 =====\n\n");

    int a = 7, b = 2;
    double result;

    /* 정수끼리 나눗셈: 결과도 정수 (소수점 버림) */
    result = a / b;
    printf("%d / %d = %f (정수 나눗셈 → 소수점 버림)\n", a, b, result);

    /* 하나라도 실수면 실수 나눗셈 */
    result = a / 2.0;
    printf("%d / 2.0 = %f (실수 나눗셈)\n", a, result);
    printf("\n");

    /* === 3. 명시적 형변환 (캐스팅) === */
    printf("===== 3. 명시적 형변환 (캐스팅) =====\n\n");

    /* 정수 나눗셈에서 실수 결과를 얻으려면 캐스팅 */
    result = (double)a / b;       /* a를 double로 변환 후 나눗셈 */
    printf("(double)%d / %d = %f\n", a, b, result);

    /* 주의: 괄호 위치에 따라 결과가 다르다 */
    result = (double)(a / b);     /* 먼저 정수 나눗셈 후 double로 변환 */
    printf("(double)(%d / %d) = %f (먼저 정수 나눗셈!)\n", a, b, result);
    printf("\n");

    /* === 4. 형변환 시 데이터 손실 사례 === */
    printf("===== 4. 데이터 손실 사례 =====\n\n");

    /* int → char 변환 시 오버플로우 */
    int big_num = 300;
    char small = (char)big_num;   /* 300은 char 범위(-128~127)를 초과 */
    printf("int %d → char %d (오버플로우 발생!)\n", big_num, small);

    /* double → float 변환 시 정밀도 손실 */
    double precise = 3.141592653589793;
    float less_precise = (float)precise;
    printf("double %.15f\n", precise);
    printf("float  %.15f (정밀도 손실)\n", less_precise);
    printf("\n");

    /* === 5. 실용적인 형변환 예제 === */
    printf("===== 5. 실용적인 형변환 예제 =====\n\n");

    /* 평균 점수 계산 */
    int score1 = 85, score2 = 92, score3 = 78;
    int total = score1 + score2 + score3;

    /* 잘못된 방법: 정수 나눗셈 */
    double avg_wrong = total / 3;
    printf("평균 (잘못된 계산): %d / 3 = %.2f\n", total, avg_wrong);

    /* 올바른 방법: 형변환 사용 */
    double avg_correct = (double)total / 3;
    printf("평균 (올바른 계산): (double)%d / 3 = %.2f\n", total, avg_correct);
    printf("\n");

    /* 문자 ↔ 숫자 변환 */
    printf("===== 6. 문자와 숫자 변환 =====\n\n");
    char digit_char = '7';
    int digit_num = digit_char - '0';  /* 문자 '7' → 숫자 7 */
    printf("문자 '%c' → 숫자 %d\n", digit_char, digit_num);

    int num = 3;
    char num_char = num + '0';         /* 숫자 3 → 문자 '3' */
    printf("숫자 %d → 문자 '%c'\n", num, num_char);

    /* 대문자 ↔ 소문자 변환 */
    char upper = 'A';
    char lower = upper + 32;           /* 대문자 → 소문자 (ASCII 차이: 32) */
    printf("대문자 '%c' → 소문자 '%c'\n", upper, lower);

    char lower2 = 'z';
    char upper2 = lower2 - 32;        /* 소문자 → 대문자 */
    printf("소문자 '%c' → 대문자 '%c'\n", lower2, upper2);

    return 0;
}
