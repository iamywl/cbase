/*
 * pointer_basic.c
 * 포인터의 기본 사용법 예제
 *
 * 컴파일: gcc -o pointer_basic pointer_basic.c
 * 실행: ./pointer_basic
 */

#include <stdio.h>

int main(void) {
    /* ===== 1. 포인터 선언과 초기화 ===== */
    int a = 10;
    int *p = &a;  /* p는 a의 주소를 저장하는 포인터 */

    printf("=== 포인터 기본 ===\n");
    printf("a의 값:       %d\n", a);
    printf("a의 주소 (&a): %p\n", (void *)&a);
    printf("p의 값 (주소): %p\n", (void *)p);
    printf("p가 가리키는 값 (*p): %d\n", *p);

    /* ===== 2. 포인터를 통한 값 변경 ===== */
    printf("\n=== 포인터를 통한 값 변경 ===\n");
    *p = 20;  /* p가 가리키는 곳(= a)에 20을 저장 */
    printf("*p = 20 실행 후\n");
    printf("a의 값: %d\n", a);     /* 20 출력 */
    printf("*p의 값: %d\n", *p);   /* 20 출력 */

    /* ===== 3. 다양한 자료형의 포인터 ===== */
    printf("\n=== 다양한 자료형의 포인터 ===\n");

    double d = 3.14;
    double *dp = &d;
    printf("double 변수 d = %.2f\n", d);
    printf("double 포인터 *dp = %.2f\n", *dp);

    char c = 'A';
    char *cp = &c;
    printf("char 변수 c = %c\n", c);
    printf("char 포인터 *cp = %c\n", *cp);

    /* ===== 4. 포인터 크기 ===== */
    printf("\n=== 포인터의 크기 ===\n");
    printf("int* 크기:    %zu 바이트\n", sizeof(int *));
    printf("double* 크기: %zu 바이트\n", sizeof(double *));
    printf("char* 크기:   %zu 바이트\n", sizeof(char *));
    /* 모든 포인터의 크기는 동일하다 (64비트 시스템에서 8바이트) */

    /* ===== 5. 포인터 연산 ===== */
    printf("\n=== 포인터 연산 ===\n");
    int arr[3] = {100, 200, 300};
    int *ptr = arr;  /* 배열의 시작 주소 */

    printf("ptr이 가리키는 값: %d (주소: %p)\n", *ptr, (void *)ptr);
    ptr++;  /* 다음 원소로 이동 (int 크기만큼 주소 증가) */
    printf("ptr++ 후 값:       %d (주소: %p)\n", *ptr, (void *)ptr);
    ptr++;
    printf("ptr++ 후 값:       %d (주소: %p)\n", *ptr, (void *)ptr);

    /* ===== 6. 포인터와 const ===== */
    printf("\n=== const와 포인터 ===\n");

    int x = 10, y = 20;

    /* (1) 가리키는 값을 변경할 수 없는 포인터 */
    const int *p1 = &x;
    /* *p1 = 30;  // 오류! 값 변경 불가 */
    p1 = &y;  /* 다른 주소를 가리키는 것은 가능 */
    printf("const int *p1 -> *p1 = %d\n", *p1);

    /* (2) 가리키는 대상을 변경할 수 없는 포인터 */
    int *const p2 = &x;
    *p2 = 30;  /* 값 변경은 가능 */
    /* p2 = &y;  // 오류! 다른 주소를 가리킬 수 없음 */
    printf("int *const p2 -> *p2 = %d\n", *p2);

    return 0;
}
