/*
 * pointer_array.c
 * 포인터를 이용한 배열 순회 예제
 *
 * 컴파일: gcc -o pointer_array pointer_array.c
 * 실행: ./pointer_array
 */

#include <stdio.h>

/* 포인터를 사용하여 배열의 합계를 구하는 함수 */
int sumArray(int *arr, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += *(arr + i);  /* arr[i]와 동일 */
    }
    return sum;
}

/* 포인터 증감으로 배열을 출력하는 함수 */
void printWithPointer(int *start, int *end) {
    /* start부터 end 직전까지 순회 */
    int *p = start;
    while (p < end) {
        printf("%d ", *p);
        p++;  /* 다음 원소로 이동 */
    }
    printf("\n");
}

/* 포인터를 이용하여 배열의 최댓값을 찾는 함수 */
/* 최댓값의 주소를 반환한다 */
int *findMax(int *arr, int size) {
    int *maxPtr = arr;  /* 첫 번째 원소를 최댓값으로 가정 */
    for (int i = 1; i < size; i++) {
        if (*(arr + i) > *maxPtr) {
            maxPtr = arr + i;  /* 더 큰 값의 주소를 저장 */
        }
    }
    return maxPtr;
}

int main(void) {
    int arr[] = {30, 10, 50, 20, 40};
    int size = sizeof(arr) / sizeof(arr[0]);

    /* ===== 1. 인덱스 vs 포인터로 배열 순회 ===== */
    printf("=== 인덱스를 이용한 순회 ===\n");
    for (int i = 0; i < size; i++) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    printf("\n=== 포인터를 이용한 순회 ===\n");
    int *p = arr;  /* 배열의 시작 주소 */
    for (int i = 0; i < size; i++) {
        printf("*(p+%d) = %d  (주소: %p)\n", i, *(p + i), (void *)(p + i));
    }

    /* ===== 2. 포인터 증감으로 순회 ===== */
    printf("\n=== 포인터 증감으로 순회 ===\n");
    printf("배열 원소: ");
    printWithPointer(arr, arr + size);  /* 시작 주소와 끝 주소 전달 */

    /* ===== 3. 배열 이름과 포인터의 관계 확인 ===== */
    printf("\n=== 배열 이름과 포인터 ===\n");
    printf("arr      = %p\n", (void *)arr);
    printf("&arr[0]  = %p\n", (void *)&arr[0]);
    printf("arr == &arr[0] ? %s\n", (arr == &arr[0]) ? "같다" : "다르다");

    /* ===== 4. 포인터로 합계 구하기 ===== */
    printf("\n=== 포인터로 합계 구하기 ===\n");
    int sum = sumArray(arr, size);
    printf("합계: %d\n", sum);

    /* ===== 5. 포인터로 최댓값 찾기 ===== */
    printf("\n=== 포인터로 최댓값 찾기 ===\n");
    int *maxPtr = findMax(arr, size);
    printf("최댓값: %d\n", *maxPtr);
    printf("최댓값의 주소: %p\n", (void *)maxPtr);
    printf("최댓값의 인덱스: %ld\n", maxPtr - arr);  /* 포인터 뺄셈으로 인덱스 계산 */

    /* ===== 6. 포인터로 배열 원소 변경 ===== */
    printf("\n=== 포인터로 배열 원소 변경 ===\n");
    printf("변경 전: ");
    printWithPointer(arr, arr + size);

    /* 모든 원소를 2배로 */
    for (int *q = arr; q < arr + size; q++) {
        *q *= 2;
    }

    printf("변경 후 (2배): ");
    printWithPointer(arr, arr + size);

    return 0;
}
