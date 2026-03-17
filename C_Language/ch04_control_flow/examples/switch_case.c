/*
 * switch_case.c - 메뉴 선택 프로그램
 *
 * 설명: switch-case를 사용한 간단한 계산기 메뉴 프로그램
 * 컴파일: gcc switch_case.c -o switch_case
 * 실행: ./switch_case
 */

#include <stdio.h>

int main(void)
{
    int choice;       /* 메뉴 선택 번호 */
    double a, b;      /* 피연산자 */
    double result;    /* 계산 결과 */
    int running = 1;  /* 프로그램 실행 플래그 */

    printf("===== 간단한 계산기 =====\n\n");

    while (running) {
        /* 메뉴 출력 */
        printf("┌─────────────────────┐\n");
        printf("│  1. 덧셈            │\n");
        printf("│  2. 뺄셈            │\n");
        printf("│  3. 곱셈            │\n");
        printf("│  4. 나눗셈          │\n");
        printf("│  5. 나머지          │\n");
        printf("│  0. 종료            │\n");
        printf("└─────────────────────┘\n");
        printf("메뉴를 선택하세요: ");
        scanf("%d", &choice);

        /* 종료 선택 시 바로 빠져나감 */
        if (choice == 0) {
            printf("프로그램을 종료합니다.\n");
            break;
        }

        /* 유효한 메뉴인 경우 숫자 두 개 입력 */
        if (choice >= 1 && choice <= 5) {
            printf("두 수를 입력하세요 (공백으로 구분): ");
            scanf("%lf %lf", &a, &b);
        }

        /* switch-case로 연산 수행 */
        switch (choice) {
            case 1:  /* 덧셈 */
                result = a + b;
                printf("%.2f + %.2f = %.2f\n", a, b, result);
                break;

            case 2:  /* 뺄셈 */
                result = a - b;
                printf("%.2f - %.2f = %.2f\n", a, b, result);
                break;

            case 3:  /* 곱셈 */
                result = a * b;
                printf("%.2f * %.2f = %.2f\n", a, b, result);
                break;

            case 4:  /* 나눗셈 */
                if (b == 0) {
                    printf("오류: 0으로 나눌 수 없습니다!\n");
                } else {
                    result = a / b;
                    printf("%.2f / %.2f = %.2f\n", a, b, result);
                }
                break;

            case 5:  /* 나머지 (정수 변환 후 계산) */
                if ((int)b == 0) {
                    printf("오류: 0으로 나눌 수 없습니다!\n");
                } else {
                    printf("%d %% %d = %d\n",
                           (int)a, (int)b, (int)a % (int)b);
                }
                break;

            default:  /* 잘못된 입력 */
                printf("잘못된 선택입니다. 0~5 사이의 번호를 입력하세요.\n");
                break;
        }
        printf("\n");
    }

    /* === switch-case 추가 예제: 요일 판별 === */
    printf("\n===== 요일 판별 =====\n");
    int day;
    printf("요일 번호를 입력하세요 (1=월 ~ 7=일): ");
    scanf("%d", &day);

    switch (day) {
        case 1:
            printf("월요일입니다.\n");
            break;
        case 2:
            printf("화요일입니다.\n");
            break;
        case 3:
            printf("수요일입니다.\n");
            break;
        case 4:
            printf("목요일입니다.\n");
            break;
        case 5:
            printf("금요일입니다.\n");
            break;
        case 6:
        case 7:
            /* case 6과 7을 묶어서 처리 (fall-through 활용) */
            printf("주말입니다! 쉬세요.\n");
            break;
        default:
            printf("잘못된 입력입니다.\n");
            break;
    }

    return 0;
}
