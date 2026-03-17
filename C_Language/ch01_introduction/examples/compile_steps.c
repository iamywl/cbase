/*
 * compile_steps.c - 전처리기와 매크로를 이해하기 위한 예제
 *
 * 설명: 전처리기 지시문(#include, #define, #ifdef 등)의 동작을 보여준다.
 *
 * 컴파일 단계별 확인 방법:
 *   gcc -E compile_steps.c -o compile_steps.i   (전처리 결과 확인)
 *   gcc -S compile_steps.c -o compile_steps.s   (어셈블리 코드 확인)
 *   gcc -c compile_steps.c -o compile_steps.o   (오브젝트 파일 생성)
 *   gcc compile_steps.c -o compile_steps         (실행 파일 생성)
 */

/* === 1. 헤더 파일 포함 (#include) === */
/* <> : 시스템 헤더 파일 경로에서 검색 */
#include <stdio.h>

/* === 2. 매크로 상수 정의 (#define) === */
/* 전처리 단계에서 PI가 3.14159로 치환된다 */
#define PI 3.14159

/* 문자열 매크로 */
#define PROGRAM_NAME "컴파일 단계 데모"
#define VERSION "1.0"

/* === 3. 매크로 함수 정의 === */
/* 주의: 매크로 함수는 단순 텍스트 치환이므로 괄호를 잘 사용해야 한다 */
#define SQUARE(x) ((x) * (x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* === 4. 조건부 컴파일 (#ifdef, #ifndef, #endif) === */
/* DEBUG가 정의되어 있으면 디버그 메시지를 출력한다 */
/* 컴파일 시 -DDEBUG 옵션으로 활성화: gcc -DDEBUG compile_steps.c -o compile_steps */
#ifdef DEBUG
    #define DEBUG_PRINT(msg) printf("[디버그] %s\n", msg)
#else
    #define DEBUG_PRINT(msg)  /* DEBUG가 정의되지 않으면 아무것도 하지 않음 */
#endif

/* === 5. 헤더 중복 포함 방지 (보통 헤더 파일에서 사용) === */
/* #ifndef MY_HEADER_H */
/* #define MY_HEADER_H */
/* ... 헤더 내용 ... */
/* #endif */

/* === 6. 미리 정의된 매크로 (Predefined Macros) === */
/* __FILE__, __LINE__, __DATE__, __TIME__ 등은 컴파일러가 자동으로 정의한다 */

int main(void)
{
    /* 프로그램 정보 출력 */
    printf("프로그램: %s (버전 %s)\n", PROGRAM_NAME, VERSION);
    printf("========================================\n\n");

    /* 매크로 상수 사용 */
    double radius = 5.0;  /* 원의 반지름 */
    double area = PI * SQUARE(radius);  /* 원의 넓이 계산 */
    printf("[매크로 상수와 매크로 함수]\n");
    printf("원의 반지름: %.1f\n", radius);
    printf("PI = %f\n", PI);
    printf("원의 넓이 = PI * r^2 = %.2f\n", area);
    printf("\n");

    /* 매크로 함수 사용 */
    int a = 10, b = 20;
    printf("[매크로 함수 MAX]\n");
    printf("MAX(%d, %d) = %d\n", a, b, MAX(a, b));
    printf("SQUARE(%d) = %d\n", a, SQUARE(a));
    printf("\n");

    /* 매크로 함수의 주의점 */
    /* SQUARE(a+1)은 ((a+1) * (a+1))로 치환된다 (괄호 덕분에 올바름) */
    /* 만약 #define SQUARE(x) x*x 로 정의했다면 a+1*a+1 = 21이 되어 오류 */
    printf("[매크로 함수 주의점]\n");
    printf("SQUARE(%d + 1) = %d (올바른 결과)\n", a, SQUARE(a + 1));
    printf("\n");

    /* 조건부 컴파일 확인 */
    printf("[조건부 컴파일]\n");
    DEBUG_PRINT("이 메시지는 -DDEBUG 옵션으로 컴파일해야 보입니다.");
#ifdef DEBUG
    printf("DEBUG 모드가 활성화되어 있습니다.\n");
#else
    printf("DEBUG 모드가 비활성화되어 있습니다.\n");
    printf("활성화하려면: gcc -DDEBUG compile_steps.c -o compile_steps\n");
#endif
    printf("\n");

    /* 미리 정의된 매크로 출력 */
    printf("[미리 정의된 매크로]\n");
    printf("파일명:    %s\n", __FILE__);
    printf("현재 줄:   %d\n", __LINE__);
    printf("컴파일 날짜: %s\n", __DATE__);
    printf("컴파일 시간: %s\n", __TIME__);
    printf("함수명:    %s\n", __func__);  /* C99부터 지원 */

    return 0;
}
