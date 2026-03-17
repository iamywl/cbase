/*
 * dynamic_memory.c
 * malloc, calloc, realloc, free 사용 예제
 *
 * 컴파일: gcc -o dynamic_memory dynamic_memory.c
 * 실행: ./dynamic_memory
 */

#include <stdio.h>
#include <stdlib.h>  /* malloc, calloc, realloc, free */

int main(void) {
    /* ===== 1. malloc 사용 ===== */
    printf("=== malloc 사용 ===\n");

    int n;
    printf("정수의 개수를 입력하세요: ");
    /* 데모를 위해 고정값 사용 */
    n = 5;
    printf("%d\n", n);

    /* n개의 int를 저장할 메모리를 동적 할당 */
    int *arr = (int *)malloc(sizeof(int) * n);

    /* 할당 실패 검사 (매우 중요!) */
    if (arr == NULL) {
        printf("메모리 할당 실패!\n");
        return 1;
    }

    /* 동적 배열에 값 저장 */
    for (int i = 0; i < n; i++) {
        arr[i] = (i + 1) * 10;  /* 10, 20, 30, 40, 50 */
    }

    /* 동적 배열 출력 */
    printf("malloc으로 할당한 배열: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    /* 메모리 해제 */
    free(arr);
    arr = NULL;  /* 해제 후 NULL로 설정 (dangling pointer 방지) */

    /* ===== 2. calloc 사용 ===== */
    printf("\n=== calloc 사용 ===\n");

    /* calloc은 할당된 메모리를 0으로 초기화한다 */
    int *arr2 = (int *)calloc(5, sizeof(int));
    if (arr2 == NULL) {
        printf("메모리 할당 실패!\n");
        return 1;
    }

    /* 0으로 초기화되었는지 확인 */
    printf("calloc으로 할당한 배열 (초기값): ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", arr2[i]);  /* 모두 0 출력 */
    }
    printf("\n");

    /* 값 대입 */
    for (int i = 0; i < 5; i++) {
        arr2[i] = i * 3;
    }

    printf("값 대입 후: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", arr2[i]);
    }
    printf("\n");

    free(arr2);
    arr2 = NULL;

    /* ===== 3. realloc 사용 ===== */
    printf("\n=== realloc 사용 ===\n");

    /* 처음에 3개의 int를 할당 */
    int *arr3 = (int *)malloc(sizeof(int) * 3);
    if (arr3 == NULL) {
        printf("메모리 할당 실패!\n");
        return 1;
    }

    arr3[0] = 100;
    arr3[1] = 200;
    arr3[2] = 300;

    printf("realloc 전 (3개): ");
    for (int i = 0; i < 3; i++) {
        printf("%d ", arr3[i]);
    }
    printf("\n");

    /* 크기를 5개로 확장 */
    int *temp = (int *)realloc(arr3, sizeof(int) * 5);
    if (temp == NULL) {
        printf("메모리 재할당 실패!\n");
        free(arr3);  /* 원래 메모리는 해제해야 한다 */
        return 1;
    }
    arr3 = temp;  /* realloc이 성공하면 새 주소를 저장 */

    /* 확장된 부분에 값 저장 */
    arr3[3] = 400;
    arr3[4] = 500;

    printf("realloc 후 (5개): ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", arr3[i]);
    }
    printf("\n");

    free(arr3);
    arr3 = NULL;

    /* ===== 4. 동적 2차원 배열 ===== */
    printf("\n=== 동적 2차원 배열 ===\n");

    int rows = 3, cols = 4;

    /* 행 포인터 배열 할당 */
    int **matrix = (int **)malloc(sizeof(int *) * rows);
    if (matrix == NULL) {
        printf("메모리 할당 실패!\n");
        return 1;
    }

    /* 각 행에 대해 열 배열 할당 */
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int *)calloc(cols, sizeof(int));
        if (matrix[i] == NULL) {
            printf("메모리 할당 실패!\n");
            /* 이미 할당된 메모리 해제 */
            for (int j = 0; j < i; j++) {
                free(matrix[j]);
            }
            free(matrix);
            return 1;
        }
    }

    /* 값 저장 */
    int value = 1;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = value++;
        }
    }

    /* 출력 */
    printf("%d x %d 동적 행렬:\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        printf("  ");
        for (int j = 0; j < cols; j++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }

    /* 메모리 해제 (할당의 역순으로!) */
    for (int i = 0; i < rows; i++) {
        free(matrix[i]);  /* 각 행 해제 */
    }
    free(matrix);  /* 행 포인터 배열 해제 */
    matrix = NULL;

    printf("\n모든 동적 메모리가 정상적으로 해제되었습니다.\n");

    return 0;
}
