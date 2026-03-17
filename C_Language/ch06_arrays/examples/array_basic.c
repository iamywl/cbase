/*
 * array_basic.c
 * 배열의 선언, 초기화, 순회 예제
 *
 * 컴파일: gcc -o array_basic array_basic.c
 * 실행: ./array_basic
 */

#include <stdio.h>

int main(void) {
    /* ===== 1. 배열 선언과 초기화 ===== */

    /* 방법 1: 선언과 동시에 모든 원소 초기화 */
    int scores[5] = {95, 88, 76, 100, 82};

    /* 방법 2: 일부만 초기화 (나머지는 0) */
    int partial[5] = {10, 20};

    /* 방법 3: 모든 원소를 0으로 초기화 */
    int zeros[5] = {0};
    printf("zeros[0] = %d (모두 0으로 초기화됨)\n", zeros[0]);

    /* 방법 4: 크기 생략 (컴파일러가 자동으로 크기 결정) */
    int auto_size[] = {1, 2, 3, 4};

    /* ===== 2. 배열 원소 접근 ===== */
    printf("=== 배열 원소 접근 ===\n");
    printf("scores[0] = %d\n", scores[0]);  /* 첫 번째 원소 */
    printf("scores[4] = %d\n", scores[4]);  /* 마지막 원소 */

    /* 배열 원소 값 변경 */
    scores[2] = 90;  /* 76 -> 90으로 변경 */
    printf("scores[2] (변경 후) = %d\n", scores[2]);

    /* ===== 3. for 반복문으로 배열 순회 ===== */
    printf("\n=== 배열 순회 (scores) ===\n");
    int size = sizeof(scores) / sizeof(scores[0]);  /* 배열 원소 개수 계산 */

    for (int i = 0; i < size; i++) {
        printf("scores[%d] = %d\n", i, scores[i]);
    }

    /* ===== 4. 일부만 초기화한 배열 확인 ===== */
    printf("\n=== 일부만 초기화한 배열 (partial) ===\n");
    for (int i = 0; i < 5; i++) {
        printf("partial[%d] = %d\n", i, partial[i]);
    }

    /* ===== 5. 배열의 합계와 평균 구하기 ===== */
    printf("\n=== 합계와 평균 ===\n");
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += scores[i];
    }
    double average = (double)sum / size;  /* 정수 나눗셈 방지를 위해 캐스팅 */
    printf("합계: %d\n", sum);
    printf("평균: %.2f\n", average);

    /* ===== 6. 배열에서 최댓값, 최솟값 찾기 ===== */
    printf("\n=== 최댓값, 최솟값 ===\n");
    int max = scores[0];  /* 첫 번째 원소를 초기 최댓값으로 설정 */
    int min = scores[0];  /* 첫 번째 원소를 초기 최솟값으로 설정 */

    for (int i = 1; i < size; i++) {
        if (scores[i] > max) {
            max = scores[i];
        }
        if (scores[i] < min) {
            min = scores[i];
        }
    }
    printf("최댓값: %d\n", max);
    printf("최솟값: %d\n", min);

    /* ===== 7. 배열 크기 정보 ===== */
    printf("\n=== 배열 크기 정보 ===\n");
    printf("auto_size 배열의 원소 개수: %zu\n",
           sizeof(auto_size) / sizeof(auto_size[0]));
    printf("scores 배열의 전체 바이트: %zu\n", sizeof(scores));

    return 0;
}
