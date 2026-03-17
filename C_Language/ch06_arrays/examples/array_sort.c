/*
 * array_sort.c
 * 버블 정렬(Bubble Sort) 구현 예제
 *
 * 버블 정렬 원리:
 *   인접한 두 원소를 비교하여 순서가 잘못되었으면 교환한다.
 *   이 과정을 배열 전체에 대해 반복하면, 가장 큰 값이 끝으로 "떠오른다."
 *
 * 시간 복잡도: O(n^2)
 *
 * 컴파일: gcc -o array_sort array_sort.c
 * 실행: ./array_sort
 */

#include <stdio.h>

/* 배열 출력 함수 */
void printArray(int arr[], int size) {
    printf("[ ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("]\n");
}

/* 버블 정렬 함수 (오름차순) */
void bubbleSort(int arr[], int size) {
    /*
     * 바깥 루프: 총 (size - 1)번 반복
     * 매 반복마다 가장 큰 값이 뒤쪽으로 이동한다.
     */
    for (int i = 0; i < size - 1; i++) {
        int swapped = 0;  /* 교환 발생 여부를 추적 (최적화용) */

        /*
         * 안쪽 루프: 인접한 원소를 비교
         * 이미 정렬된 뒷부분(i개)은 비교하지 않는다.
         */
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                /* 두 원소 교환 (swap) */
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }

        /* 한 번도 교환이 일어나지 않았다면 이미 정렬된 상태 */
        if (!swapped) {
            printf("  -> %d번째 패스에서 조기 종료 (이미 정렬 완료)\n", i + 1);
            break;
        }

        /* 각 패스(pass) 후 배열 상태 출력 */
        printf("  패스 %d 결과: ", i + 1);
        printArray(arr, size);
    }
}

int main(void) {
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("=== 버블 정렬 (Bubble Sort) ===\n\n");

    /* 정렬 전 배열 출력 */
    printf("정렬 전: ");
    printArray(arr, size);
    printf("\n정렬 과정:\n");

    /* 버블 정렬 수행 */
    bubbleSort(arr, size);

    /* 정렬 후 배열 출력 */
    printf("\n정렬 후: ");
    printArray(arr, size);

    /* ===== 내림차순 정렬 예제 ===== */
    printf("\n=== 내림차순 정렬 ===\n");
    int arr2[] = {3, 7, 1, 9, 5};
    int size2 = sizeof(arr2) / sizeof(arr2[0]);

    printf("정렬 전: ");
    printArray(arr2, size2);

    /* 내림차순: 비교 조건만 반대로 */
    for (int i = 0; i < size2 - 1; i++) {
        for (int j = 0; j < size2 - 1 - i; j++) {
            if (arr2[j] < arr2[j + 1]) {  /* 부등호 방향만 변경 */
                int temp = arr2[j];
                arr2[j] = arr2[j + 1];
                arr2[j + 1] = temp;
            }
        }
    }

    printf("정렬 후: ");
    printArray(arr2, size2);

    return 0;
}
