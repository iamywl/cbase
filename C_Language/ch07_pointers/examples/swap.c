/*
 * swap.c
 * 포인터를 이용한 값 교환 (swap) 예제
 *
 * call by value vs call by reference 비교
 *
 * 컴파일: gcc -o swap swap.c
 * 실행: ./swap
 */

#include <stdio.h>

/* 잘못된 swap: call by value (값만 복사됨) */
void swap_wrong(int a, int b) {
    printf("  [swap_wrong 내부] 교환 전: a=%d, b=%d\n", a, b);
    int temp = a;
    a = b;
    b = temp;
    printf("  [swap_wrong 내부] 교환 후: a=%d, b=%d\n", a, b);
    /* 함수가 끝나면 a, b는 사라짐 (복사본이므로 원본에 영향 없음) */
}

/* 올바른 swap: call by reference (포인터로 원본 접근) */
void swap(int *a, int *b) {
    printf("  [swap 내부] 교환 전: *a=%d, *b=%d\n", *a, *b);
    int temp = *a;  /* a가 가리키는 값을 temp에 저장 */
    *a = *b;        /* b가 가리키는 값을 a가 가리키는 곳에 저장 */
    *b = temp;      /* temp 값을 b가 가리키는 곳에 저장 */
    printf("  [swap 내부] 교환 후: *a=%d, *b=%d\n", *a, *b);
}

/* double형 swap 함수 */
void swap_double(double *a, double *b) {
    double temp = *a;
    *a = *b;
    *b = temp;
}

/* 세 변수의 값을 순환 교환하는 함수 */
/* a -> b -> c -> a (값이 한 칸씩 이동) */
void rotate3(int *a, int *b, int *c) {
    int temp = *a;
    *a = *b;
    *b = *c;
    *c = temp;
}

int main(void) {
    /* ===== 1. 잘못된 swap (call by value) ===== */
    printf("=== 잘못된 swap (call by value) ===\n");
    int x = 10, y = 20;
    printf("호출 전: x=%d, y=%d\n", x, y);
    swap_wrong(x, y);
    printf("호출 후: x=%d, y=%d  <-- 변하지 않음!\n", x, y);

    /* ===== 2. 올바른 swap (call by reference) ===== */
    printf("\n=== 올바른 swap (call by reference) ===\n");
    x = 10;
    y = 20;
    printf("호출 전: x=%d, y=%d\n", x, y);
    swap(&x, &y);  /* 주소를 전달 */
    printf("호출 후: x=%d, y=%d  <-- 정상적으로 교환됨!\n", x, y);

    /* ===== 3. double형 swap ===== */
    printf("\n=== double형 swap ===\n");
    double a = 3.14, b = 2.71;
    printf("교환 전: a=%.2f, b=%.2f\n", a, b);
    swap_double(&a, &b);
    printf("교환 후: a=%.2f, b=%.2f\n", a, b);

    /* ===== 4. 세 변수 순환 교환 ===== */
    printf("\n=== 세 변수 순환 교환 ===\n");
    int p = 1, q = 2, r = 3;
    printf("교환 전: p=%d, q=%d, r=%d\n", p, q, r);
    rotate3(&p, &q, &r);
    printf("교환 후: p=%d, q=%d, r=%d\n", p, q, r);

    /* ===== 5. 배열의 두 원소 교환 ===== */
    printf("\n=== 배열의 두 원소 교환 ===\n");
    int arr[] = {10, 20, 30, 40, 50};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("교환 전: ");
    for (int i = 0; i < size; i++) printf("%d ", arr[i]);
    printf("\n");

    /* arr[1]과 arr[3]을 교환 */
    swap(&arr[1], &arr[3]);

    printf("arr[1]과 arr[3] 교환 후: ");
    for (int i = 0; i < size; i++) printf("%d ", arr[i]);
    printf("\n");

    return 0;
}
