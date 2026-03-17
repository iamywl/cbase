/*
 * if_else.c - 성적 등급 판별 프로그램
 *
 * 설명: 점수를 입력받아 등급(A~F)을 판별하고 출력한다.
 * 컴파일: gcc if_else.c -o if_else
 * 실행: ./if_else
 */

#include <stdio.h>

int main(void)
{
    int score;

    /* 점수 입력 */
    printf("점수를 입력하세요 (0~100): ");
    scanf("%d", &score);

    /* === 입력값 유효성 검사 === */
    if (score < 0 || score > 100) {
        printf("오류: 0~100 사이의 점수를 입력해 주세요.\n");
        return 1;  /* 오류 코드 반환 후 종료 */
    }

    /* === 등급 판별 (if-else if-else) === */
    printf("\n===== 성적 판정 결과 =====\n");
    printf("점수: %d점\n", score);

    if (score >= 90) {
        printf("등급: A");
        if (score >= 95) {
            printf("+\n");       /* 95 이상이면 A+ */
        } else {
            printf("0\n");      /* 90~94는 A0 */
        }
        printf("평가: 매우 우수합니다!\n");
    } else if (score >= 80) {
        printf("등급: B");
        if (score >= 85) {
            printf("+\n");
        } else {
            printf("0\n");
        }
        printf("평가: 우수합니다.\n");
    } else if (score >= 70) {
        printf("등급: C");
        if (score >= 75) {
            printf("+\n");
        } else {
            printf("0\n");
        }
        printf("평가: 보통입니다.\n");
    } else if (score >= 60) {
        printf("등급: D");
        if (score >= 65) {
            printf("+\n");
        } else {
            printf("0\n");
        }
        printf("평가: 노력이 필요합니다.\n");
    } else {
        printf("등급: F\n");
        printf("평가: 재수강이 필요합니다.\n");
    }

    /* === 합격/불합격 판정 === */
    printf("\n");
    if (score >= 60) {
        printf("결과: 합격\n");
    } else {
        printf("결과: 불합격\n");
    }

    /* === 장학금 대상 여부 (논리 연산자 활용) === */
    if (score >= 90 && score <= 100) {
        printf("장학금 대상: 해당\n");
    } else {
        printf("장학금 대상: 해당 없음\n");
    }

    return 0;
}
