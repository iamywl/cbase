/*
 * ============================================
 *  프로젝트 2: 학생 성적 관리 시스템
 * ============================================
 *  파일명  : main.c
 *  설명    : 메인 프로그램 (메뉴 및 흐름 제어)
 *  컴파일  : gcc -o student_mgr main.c student.c -Wall
 *  실행    : ./student_mgr
 * ============================================
 *
 *  이 파일은 프로그램의 "사령탑" 역할을 한다.
 *  실제 학생 관리 기능은 student.c에 구현되어 있고,
 *  여기서는 메뉴를 보여주고 사용자의 선택에 따라
 *  적절한 함수를 호출한다.
 */

#include "student.h"   /* student.h를 포함하면 구조체와 함수 선언을 사용할 수 있음 */

/* 메뉴 출력 함수 */
void 메뉴_출력(void);

/* ── main 함수 ── */
int main(void)
{
    /*
     * Student 배열 선언
     *  - MAX_STUDENTS(100)명까지 저장할 수 있는 배열
     *  - {0}으로 초기화하면 모든 멤버가 0으로 설정됨
     */
    Student students[MAX_STUDENTS] = {0};
    int 학생수 = 0;   /* 현재 등록된 학생 수 */
    int 선택;          /* 메뉴 선택 번호 */

    printf("\n");
    printf("  ╔══════════════════════════════════╗\n");
    printf("  ║    학생 성적 관리 시스템 v1.0    ║\n");
    printf("  ╚══════════════════════════════════╝\n");
    printf("\n");

    /* 프로그램 시작 시 기존 데이터 불러오기 시도 */
    파일_불러오기(students, &학생수);

    do {
        메뉴_출력();
        printf("메뉴를 선택하세요: ");
        scanf("%d", &선택);

        switch (선택) {
        case 1:
            학생_추가(students, &학생수);
            break;
        case 2:
            학생_삭제(students, &학생수);
            break;
        case 3:
            학생_검색(students, 학생수);
            break;
        case 4:
            전체_출력(students, 학생수);
            break;
        case 5:
            성적_통계(students, 학생수);
            break;
        case 6:
            파일_저장(students, 학생수);
            break;
        case 7:
            파일_불러오기(students, &학생수);
            break;
        case 0:
            /* 종료 전 저장 여부 확인 */
            {
                char 응답;
                printf("종료 전 데이터를 저장하시겠습니까? (y/n): ");
                scanf(" %c", &응답);
                if (응답 == 'y' || 응답 == 'Y') {
                    파일_저장(students, 학생수);
                }
            }
            printf("\n프로그램을 종료합니다. 공부 화이팅!\n\n");
            break;
        default:
            printf("[알림] 올바른 메뉴 번호를 입력해주세요.\n\n");
            break;
        }

    } while (선택 != 0);

    return 0;
}

/*
 * 메뉴_출력 - 메인 메뉴를 화면에 표시
 */
void 메뉴_출력(void)
{
    printf("┌──────────────────────────────┐\n");
    printf("│        메인 메뉴             │\n");
    printf("├──────────────────────────────┤\n");
    printf("│  [1] 학생 추가               │\n");
    printf("│  [2] 학생 삭제               │\n");
    printf("│  [3] 학생 검색               │\n");
    printf("│  [4] 전체 출력               │\n");
    printf("│  [5] 성적 통계               │\n");
    printf("│  [6] 파일 저장               │\n");
    printf("│  [7] 파일 불러오기           │\n");
    printf("│  [0] 종료                    │\n");
    printf("└──────────────────────────────┘\n");
}
