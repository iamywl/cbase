/*
 * loops.c - 반복문 예제 (구구단, 별 피라미드)
 *
 * 설명: for, while, do-while 반복문과 중첩 반복문을 활용한다.
 * 컴파일: gcc loops.c -o loops
 * 실행: ./loops
 */

#include <stdio.h>

int main(void)
{
    int i, j;

    /* === 1. 구구단 출력 (for 반복문) === */
    printf("===== 구구단 (2단 ~ 5단) =====\n\n");

    for (i = 2; i <= 5; i++) {          /* 바깥 루프: 단 */
        printf("[ %d단 ]\n", i);
        for (j = 1; j <= 9; j++) {      /* 안쪽 루프: 곱하는 수 */
            printf("%d x %d = %2d\n", i, j, i * j);
        }
        printf("\n");
    }

    /* === 2. 구구단 가로 출력 === */
    printf("===== 구구단 가로 출력 (2단 ~ 5단) =====\n\n");

    for (i = 1; i <= 9; i++) {          /* 행: 곱하는 수 */
        for (j = 2; j <= 5; j++) {      /* 열: 단 */
            printf("%d x %d = %2d    ", j, i, j * i);
        }
        printf("\n");
    }
    printf("\n");

    /* === 3. 직각삼각형 (왼쪽 정렬) === */
    int height = 5;
    printf("===== 직각삼각형 (왼쪽 정렬) =====\n");
    for (i = 1; i <= height; i++) {
        for (j = 1; j <= i; j++) {
            printf("*");
        }
        printf("\n");
    }
    printf("\n");

    /* === 4. 역삼각형 === */
    printf("===== 역삼각형 =====\n");
    for (i = height; i >= 1; i--) {
        for (j = 1; j <= i; j++) {
            printf("*");
        }
        printf("\n");
    }
    printf("\n");

    /* === 5. 정삼각형 (가운데 정렬 피라미드) === */
    printf("===== 별 피라미드 =====\n");
    for (i = 1; i <= height; i++) {
        /* 공백 출력 */
        for (j = 1; j <= height - i; j++) {
            printf(" ");
        }
        /* 별 출력 (2*i - 1개) */
        for (j = 1; j <= 2 * i - 1; j++) {
            printf("*");
        }
        printf("\n");
    }
    printf("\n");

    /* === 6. 다이아몬드 === */
    printf("===== 다이아몬드 =====\n");
    /* 윗부분 */
    for (i = 1; i <= height; i++) {
        for (j = 1; j <= height - i; j++) {
            printf(" ");
        }
        for (j = 1; j <= 2 * i - 1; j++) {
            printf("*");
        }
        printf("\n");
    }
    /* 아랫부분 */
    for (i = height - 1; i >= 1; i--) {
        for (j = 1; j <= height - i; j++) {
            printf(" ");
        }
        for (j = 1; j <= 2 * i - 1; j++) {
            printf("*");
        }
        printf("\n");
    }
    printf("\n");

    /* === 7. while 반복문: 1~100 합계 === */
    printf("===== while 반복문: 1~100 합 =====\n");
    int sum = 0;
    i = 1;
    while (i <= 100) {
        sum += i;
        i++;
    }
    printf("1 + 2 + ... + 100 = %d\n\n", sum);

    /* === 8. do-while 반복문: 입력 검증 === */
    printf("===== do-while 반복문 =====\n");
    int num;
    do {
        printf("1~10 사이의 숫자를 입력하세요: ");
        scanf("%d", &num);
        if (num < 1 || num > 10) {
            printf("잘못된 입력입니다. 다시 시도하세요.\n");
        }
    } while (num < 1 || num > 10);
    printf("입력한 숫자: %d\n\n", num);

    /* === 9. break와 continue === */
    printf("===== break 예제: 첫 번째 3의 배수 찾기 =====\n");
    for (i = 10; i <= 30; i++) {
        if (i % 3 == 0) {
            printf("10~30에서 첫 번째 3의 배수: %d\n", i);
            break;  /* 찾으면 즉시 반복 종료 */
        }
    }
    printf("\n");

    printf("===== continue 예제: 3의 배수 건너뛰기 =====\n");
    printf("1~20 중 3의 배수를 제외한 수: ");
    for (i = 1; i <= 20; i++) {
        if (i % 3 == 0) {
            continue;  /* 3의 배수이면 건너뛰기 */
        }
        printf("%d ", i);
    }
    printf("\n");

    return 0;
}
