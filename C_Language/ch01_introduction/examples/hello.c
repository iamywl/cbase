/*
 * hello.c - 첫 번째 C 프로그램
 *
 * 설명: Hello World 출력과 여러 줄 출력 예제
 * 컴파일: gcc hello.c -o hello
 * 실행: ./hello
 */

#include <stdio.h>  /* printf 함수를 사용하기 위한 헤더 파일 */

int main(void)
{
    /* === 기본 Hello World === */
    printf("Hello, World!\n");

    /* === 여러 줄 출력 예제 === */
    printf("\n");
    printf("=== 자기소개 ===\n");
    printf("이름: 홍길동\n");
    printf("학교: OO대학교\n");
    printf("학과: 컴퓨터공학과\n");
    printf("학번: 2026001\n");

    /* === 이스케이프 시퀀스 활용 === */
    printf("\n");
    printf("=== 이스케이프 시퀀스 예제 ===\n");
    printf("탭 문자:\t첫 번째\t두 번째\t세 번째\n");
    printf("큰따옴표 출력: \"Hello\"\n");
    printf("역슬래시 출력: C:\\Users\\Documents\n");

    /* === printf로 여러 줄을 한 번에 출력 === */
    printf("\n");
    printf("=== 간단한 그림 ===\n"
           "    *\n"
           "   ***\n"
           "  *****\n"
           " *******\n"
           "*********\n"
           "    |\n");

    return 0;  /* 프로그램 정상 종료 */
}
