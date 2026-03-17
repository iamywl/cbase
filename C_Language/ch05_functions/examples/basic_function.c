/*
 * basic_function.c - 다양한 함수 예제
 *
 * 설명: 함수 선언, 정의, 호출, 값에 의한 전달을 보여준다.
 * 컴파일: gcc basic_function.c -o basic_function
 * 실행: ./basic_function
 */

#include <stdio.h>

/* === 함수 선언 (프로토타입) === */
/* main() 아래에 정의된 함수들을 미리 선언한다 */
int max(int a, int b);
int min(int a, int b);
int abs_val(int n);
double circle_area(double radius);
void print_line(char ch, int length);
void swap_wrong(int a, int b);

int main(void)
{
    /* === 1. 기본 함수 호출 === */
    printf("===== 1. max, min 함수 =====\n");
    int a = 15, b = 23;
    printf("a = %d, b = %d\n", a, b);
    printf("max(%d, %d) = %d\n", a, b, max(a, b));
    printf("min(%d, %d) = %d\n", a, b, min(a, b));
    printf("\n");

    /* === 2. 절댓값 함수 === */
    printf("===== 2. 절댓값 함수 =====\n");
    printf("abs_val(-7) = %d\n", abs_val(-7));
    printf("abs_val(3)  = %d\n", abs_val(3));
    printf("abs_val(0)  = %d\n", abs_val(0));
    printf("\n");

    /* === 3. 원의 넓이 계산 === */
    printf("===== 3. 원의 넓이 =====\n");
    double r = 5.0;
    printf("반지름 %.1f인 원의 넓이: %.2f\n", r, circle_area(r));
    printf("반지름 %.1f인 원의 넓이: %.2f\n", 10.0, circle_area(10.0));
    printf("\n");

    /* === 4. void 반환형 함수 === */
    printf("===== 4. void 함수 (구분선 출력) =====\n");
    print_line('=', 30);
    printf("  여기에 내용이 들어갑니다\n");
    print_line('=', 30);
    printf("\n");
    print_line('-', 20);
    printf("  다른 스타일 구분선\n");
    print_line('-', 20);
    printf("\n");

    /* === 5. 값에 의한 전달 (call by value) 확인 === */
    printf("===== 5. 값에 의한 전달 (swap 실패) =====\n");
    int x = 10, y = 20;
    printf("swap 호출 전: x = %d, y = %d\n", x, y);
    swap_wrong(x, y);  /* 값의 복사본만 전달됨 */
    printf("swap 호출 후: x = %d, y = %d\n", x, y);
    printf("→ 원본 값이 바뀌지 않음! (값에 의한 전달)\n");
    printf("→ 진짜 swap은 포인터(주소)를 사용해야 합니다.\n");
    printf("\n");

    /* === 6. 함수의 반환값을 다양하게 활용 === */
    printf("===== 6. 함수 반환값 활용 =====\n");

    /* 반환값을 변수에 저장 */
    int maximum = max(100, 200);
    printf("변수에 저장: max(100, 200) = %d\n", maximum);

    /* 반환값을 직접 수식에 사용 */
    int sum = max(3, 5) + min(3, 5);
    printf("수식에 사용: max(3,5) + min(3,5) = %d\n", sum);

    /* 함수의 반환값을 다른 함수의 인자로 전달 */
    printf("중첩 호출: max(min(10,20), min(30,5)) = %d\n",
           max(min(10, 20), min(30, 5)));

    return 0;
}

/* === 함수 정의 === */

/*
 * max - 두 정수 중 큰 값을 반환한다
 * 매개변수: a, b - 비교할 두 정수
 * 반환값: 더 큰 정수
 */
int max(int a, int b)
{
    return (a > b) ? a : b;
}

/*
 * min - 두 정수 중 작은 값을 반환한다
 */
int min(int a, int b)
{
    return (a < b) ? a : b;
}

/*
 * abs_val - 정수의 절댓값을 반환한다
 */
int abs_val(int n)
{
    if (n < 0) {
        return -n;
    }
    return n;
}

/*
 * circle_area - 원의 넓이를 계산한다
 * 매개변수: radius - 원의 반지름
 * 반환값: 원의 넓이 (PI * r * r)
 */
double circle_area(double radius)
{
    const double PI = 3.14159265358979;
    return PI * radius * radius;
}

/*
 * print_line - 지정한 문자로 구분선을 출력한다
 * 매개변수: ch - 구분선에 사용할 문자
 *          length - 구분선 길이
 * 반환값: 없음 (void)
 */
void print_line(char ch, int length)
{
    int i;
    for (i = 0; i < length; i++) {
        printf("%c", ch);
    }
    printf("\n");
}

/*
 * swap_wrong - 두 값의 교환을 시도한다 (실패하는 예제)
 * 설명: 값에 의한 전달이므로 복사본만 교환되고 원본은 변하지 않는다.
 */
void swap_wrong(int a, int b)
{
    int temp = a;
    a = b;
    b = temp;
    printf("  (함수 안) a = %d, b = %d ← 복사본은 교환됨\n", a, b);
}
