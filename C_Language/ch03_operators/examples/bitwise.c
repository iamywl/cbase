/*
 * bitwise.c - 비트 연산자 예제
 *
 * 설명: 비트 AND, OR, XOR, NOT, 시프트 연산자의 동작을 보여준다.
 * 컴파일: gcc bitwise.c -o bitwise
 * 실행: ./bitwise
 */

#include <stdio.h>

/*
 * print_binary - 정수를 2진수로 출력하는 도우미 함수
 * bits: 출력할 비트 수
 */
void print_binary(unsigned int num, int bits)
{
    int i;
    for (i = bits - 1; i >= 0; i--) {
        /* 각 비트 위치를 검사하여 0 또는 1 출력 */
        printf("%d", (num >> i) & 1);
        if (i % 4 == 0 && i != 0) {
            printf(" ");  /* 4비트마다 공백으로 구분 */
        }
    }
}

int main(void)
{
    unsigned int a = 0x5A;  /* 0101 1010 (10진수: 90) */
    unsigned int b = 0x3C;  /* 0011 1100 (10진수: 60) */

    printf("===== 비트 연산자 기본 =====\n\n");
    printf("a = 0x%02X = ", a);
    print_binary(a, 8);
    printf(" = %u\n", a);

    printf("b = 0x%02X = ", b);
    print_binary(b, 8);
    printf(" = %u\n\n", b);

    /* === 비트 AND (&) === */
    printf("[AND] a & b  = ");
    print_binary(a & b, 8);
    printf(" = %u (0x%02X)\n", a & b, a & b);

    /* === 비트 OR (|) === */
    printf("[OR]  a | b  = ");
    print_binary(a | b, 8);
    printf(" = %u (0x%02X)\n", a | b, a | b);

    /* === 비트 XOR (^) === */
    printf("[XOR] a ^ b  = ");
    print_binary(a ^ b, 8);
    printf(" = %u (0x%02X)\n", a ^ b, a ^ b);

    /* === 비트 NOT (~) === */
    printf("[NOT] ~a     = ");
    print_binary((unsigned char)(~a), 8);
    printf(" = %u (8비트 기준)\n", (unsigned char)(~a));
    printf("\n");

    /* === 시프트 연산자 === */
    printf("===== 시프트 연산자 =====\n\n");
    unsigned int x = 12;  /* 0000 1100 */

    printf("x      = ");
    print_binary(x, 8);
    printf(" = %u\n", x);

    printf("x << 1 = ");
    print_binary(x << 1, 8);
    printf(" = %u (x * 2)\n", x << 1);

    printf("x << 2 = ");
    print_binary(x << 2, 8);
    printf(" = %u (x * 4)\n", x << 2);

    printf("x >> 1 = ");
    print_binary(x >> 1, 8);
    printf(" = %u (x / 2)\n", x >> 1);

    printf("x >> 2 = ");
    print_binary(x >> 2, 8);
    printf(" = %u (x / 4)\n", x >> 2);
    printf("\n");

    /* === 비트 연산의 실용적 활용 === */
    printf("===== 비트 연산 활용 =====\n\n");

    /* 1. 플래그 관리 */
    printf("[플래그 관리]\n");
    unsigned char flags = 0x00;  /* 모든 플래그 꺼짐: 0000 0000 */

    /* 비트 위치별 의미 정의 */
    #define FLAG_READ    0x01  /* 0000 0001 - 읽기 권한 */
    #define FLAG_WRITE   0x02  /* 0000 0010 - 쓰기 권한 */
    #define FLAG_EXECUTE 0x04  /* 0000 0100 - 실행 권한 */

    /* 플래그 켜기 (OR 사용) */
    flags |= FLAG_READ;       /* 읽기 권한 부여 */
    flags |= FLAG_EXECUTE;    /* 실행 권한 부여 */
    printf("읽기+실행 권한 설정: ");
    print_binary(flags, 8);
    printf("\n");

    /* 플래그 확인 (AND 사용) */
    printf("읽기 권한: %s\n", (flags & FLAG_READ) ? "있음" : "없음");
    printf("쓰기 권한: %s\n", (flags & FLAG_WRITE) ? "있음" : "없음");
    printf("실행 권한: %s\n", (flags & FLAG_EXECUTE) ? "있음" : "없음");

    /* 플래그 끄기 (AND + NOT 사용) */
    flags &= ~FLAG_EXECUTE;   /* 실행 권한 제거 */
    printf("실행 권한 제거 후: ");
    print_binary(flags, 8);
    printf("\n");

    /* 플래그 토글 (XOR 사용) */
    flags ^= FLAG_WRITE;      /* 쓰기 권한 토글 (꺼짐 → 켜짐) */
    printf("쓰기 권한 토글 후: ");
    print_binary(flags, 8);
    printf("\n\n");

    /* 2. XOR을 이용한 값 교환 (임시 변수 없이) */
    printf("[XOR 값 교환]\n");
    int p = 15, q = 27;
    printf("교환 전: p = %d, q = %d\n", p, q);
    p ^= q;   /* p = p ^ q */
    q ^= p;   /* q = q ^ (p ^ q) = 원래 p */
    p ^= q;   /* p = (p ^ q) ^ 원래 p = 원래 q */
    printf("교환 후: p = %d, q = %d\n", p, q);
    printf("\n");

    /* 3. 짝수/홀수 판별 (비트 AND 활용) */
    printf("[비트 AND로 짝수/홀수 판별]\n");
    for (int i = 1; i <= 10; i++) {
        /* 마지막 비트가 0이면 짝수, 1이면 홀수 */
        printf("%2d: %s\n", i, (i & 1) ? "홀수" : "짝수");
    }

    return 0;
}
