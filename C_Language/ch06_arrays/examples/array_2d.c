/*
 * array_2d.c
 * 2차원 배열을 이용한 행렬 덧셈 예제
 *
 * 컴파일: gcc -o array_2d array_2d.c
 * 실행: ./array_2d
 */

#include <stdio.h>

/* 행렬의 크기를 매크로로 정의 */
#define ROWS 3
#define COLS 3

/* 행렬 출력 함수 */
/* 2차원 배열을 함수로 전달할 때 열의 크기는 반드시 명시해야 한다 */
void printMatrix(int matrix[][COLS], int rows, const char *name) {
    printf("%s:\n", name);
    for (int i = 0; i < rows; i++) {
        printf("  [ ");
        for (int j = 0; j < COLS; j++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("]\n");
    }
    printf("\n");
}

/* 두 행렬의 덧셈을 수행하는 함수 */
/* result = a + b */
void addMatrix(int a[][COLS], int b[][COLS], int result[][COLS], int rows) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < COLS; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

int main(void) {
    /* ===== 1. 2차원 배열 선언과 초기화 ===== */
    int matA[ROWS][COLS] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    int matB[ROWS][COLS] = {
        {9, 8, 7},
        {6, 5, 4},
        {3, 2, 1}
    };

    int result[ROWS][COLS] = {0};  /* 결과 행렬을 0으로 초기화 */

    /* ===== 2. 행렬 출력 ===== */
    printf("=== 행렬 덧셈 프로그램 ===\n\n");
    printMatrix(matA, ROWS, "행렬 A");
    printMatrix(matB, ROWS, "행렬 B");

    /* ===== 3. 행렬 덧셈 수행 ===== */
    addMatrix(matA, matB, result, ROWS);

    /* ===== 4. 결과 출력 ===== */
    printMatrix(result, ROWS, "A + B 결과");

    /* ===== 5. 2차원 배열의 원소 접근 ===== */
    printf("=== 개별 원소 접근 ===\n");
    printf("matA[0][0] = %d (0행 0열)\n", matA[0][0]);
    printf("matA[1][2] = %d (1행 2열)\n", matA[1][2]);
    printf("matA[2][1] = %d (2행 1열)\n", matA[2][1]);

    /* ===== 6. 2차원 배열의 크기 정보 ===== */
    printf("\n=== 배열 크기 정보 ===\n");
    printf("matA 전체 크기: %zu 바이트\n", sizeof(matA));
    printf("matA 행의 수: %zu\n", sizeof(matA) / sizeof(matA[0]));
    printf("matA 열의 수: %zu\n", sizeof(matA[0]) / sizeof(matA[0][0]));

    return 0;
}
