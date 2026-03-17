/*
 * sizeof_demo.c - sizeof 연산자로 각 자료형의 크기를 확인하는 예제
 *
 * 설명: sizeof 연산자를 사용하여 자료형별 바이트 크기를 출력한다.
 *       자료형의 크기는 시스템(32비트/64비트)에 따라 다를 수 있다.
 * 컴파일: gcc sizeof_demo.c -o sizeof_demo
 * 실행: ./sizeof_demo
 */

#include <stdio.h>

int main(void)
{
    printf("===== 각 자료형의 크기 (바이트) =====\n\n");

    /* 정수형 크기 */
    printf("[정수형]\n");
    printf("char        : %zu 바이트\n", sizeof(char));
    printf("short       : %zu 바이트\n", sizeof(short));
    printf("int         : %zu 바이트\n", sizeof(int));
    printf("long        : %zu 바이트\n", sizeof(long));
    printf("long long   : %zu 바이트\n", sizeof(long long));
    printf("\n");

    /* 부호 없는 정수형 크기 */
    printf("[부호 없는 정수형]\n");
    printf("unsigned char      : %zu 바이트\n", sizeof(unsigned char));
    printf("unsigned short     : %zu 바이트\n", sizeof(unsigned short));
    printf("unsigned int       : %zu 바이트\n", sizeof(unsigned int));
    printf("unsigned long      : %zu 바이트\n", sizeof(unsigned long));
    printf("unsigned long long : %zu 바이트\n", sizeof(unsigned long long));
    printf("\n");

    /* 실수형 크기 */
    printf("[실수형]\n");
    printf("float       : %zu 바이트\n", sizeof(float));
    printf("double      : %zu 바이트\n", sizeof(double));
    printf("long double : %zu 바이트\n", sizeof(long double));
    printf("\n");

    /* 변수에 대한 sizeof */
    int num = 100;
    double pi = 3.14;
    char ch = 'A';

    printf("[변수에 대한 sizeof]\n");
    printf("int num     : %zu 바이트 (값: %d)\n", sizeof(num), num);
    printf("double pi   : %zu 바이트 (값: %f)\n", sizeof(pi), pi);
    printf("char ch     : %zu 바이트 (값: '%c')\n", sizeof(ch), ch);
    printf("\n");

    /* 배열에 대한 sizeof */
    int arr[10];                     /* int 10개짜리 배열 */
    char str[] = "Hello";           /* 문자열 (널 문자 포함) */

    printf("[배열에 대한 sizeof]\n");
    printf("int arr[10] : %zu 바이트 (int %zu바이트 x 10개)\n",
           sizeof(arr), sizeof(int));
    printf("char str[]  : %zu 바이트 (\"Hello\" + 널문자)\n", sizeof(str));
    printf("배열 원소 개수 구하기: sizeof(arr)/sizeof(arr[0]) = %zu\n",
           sizeof(arr) / sizeof(arr[0]));
    printf("\n");

    /* 수식에서의 sizeof */
    printf("[수식에서의 sizeof]\n");
    printf("sizeof(1 + 1.0) = %zu 바이트 (int + double → double)\n",
           sizeof(1 + 1.0));
    printf("sizeof('A')     = %zu 바이트 (문자 리터럴은 int로 취급)\n",
           sizeof('A'));

    return 0;
}
