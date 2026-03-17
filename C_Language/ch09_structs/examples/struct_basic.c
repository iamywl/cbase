/*
 * struct_basic.c
 * 학생 구조체 기본 예제
 *
 * 컴파일: gcc -o struct_basic struct_basic.c
 * 실행: ./struct_basic
 */

#include <stdio.h>
#include <string.h>

/* 학생 구조체 정의 */
typedef struct {
    char name[20];     /* 이름 */
    int studentId;     /* 학번 */
    int age;           /* 나이 */
    double gpa;        /* 학점 */
    char major[30];    /* 전공 */
} Student;

/* 학생 정보 출력 함수 */
void printStudent(Student s) {
    printf("┌──────────────────────────────┐\n");
    printf("│ 이름: %-22s │\n", s.name);
    printf("│ 학번: %-22d │\n", s.studentId);
    printf("│ 나이: %-22d │\n", s.age);
    printf("│ 학점: %-22.2f │\n", s.gpa);
    printf("│ 전공: %-22s │\n", s.major);
    printf("└──────────────────────────────┘\n");
}

int main(void) {
    /* ===== 1. 구조체 변수 선언과 초기화 ===== */
    printf("=== 구조체 선언과 초기화 ===\n\n");

    /* 방법 1: 중괄호로 초기화 */
    Student s1 = {"Kim Cheolsu", 20230001, 20, 3.8, "Computer Science"};

    /* 방법 2: 멤버별로 값 대입 */
    Student s2;
    strcpy(s2.name, "Lee Younghee");      /* 문자열은 strcpy로 복사 */
    s2.studentId = 20230002;
    s2.age = 21;
    s2.gpa = 4.0;
    strcpy(s2.major, "Electronics");

    /* 방법 3: 지정 초기화 (C99 이상) */
    Student s3 = {
        .name = "Park Minsu",
        .studentId = 20230003,
        .age = 19,
        .gpa = 3.5,
        .major = "Mathematics"
    };

    /* ===== 2. 구조체 멤버 접근 ===== */
    printf("학생 1 정보:\n");
    printStudent(s1);

    printf("\n학생 2 정보:\n");
    printStudent(s2);

    printf("\n학생 3 정보:\n");
    printStudent(s3);

    /* ===== 3. 멤버 값 변경 ===== */
    printf("\n=== 멤버 값 변경 ===\n");
    printf("변경 전 - %s의 학점: %.2f\n", s1.name, s1.gpa);
    s1.gpa = 4.2;  /* 학점 변경 */
    printf("변경 후 - %s의 학점: %.2f\n", s1.name, s1.gpa);

    /* ===== 4. 구조체 복사 ===== */
    printf("\n=== 구조체 복사 ===\n");
    Student s4 = s1;  /* 구조체는 대입 연산자로 복사 가능 */
    printf("s4 (s1을 복사): ");
    printf("%s, 학번 %d\n", s4.name, s4.studentId);

    /* 복사 후 독립적인지 확인 */
    s4.age = 25;  /* s4만 변경 */
    printf("s1.age = %d, s4.age = %d (독립적)\n", s1.age, s4.age);

    /* ===== 5. 구조체 크기 ===== */
    printf("\n=== 구조체 크기 ===\n");
    printf("Student 구조체 크기: %zu 바이트\n", sizeof(Student));
    printf("  name:      %zu 바이트\n", sizeof(s1.name));
    printf("  studentId: %zu 바이트\n", sizeof(s1.studentId));
    printf("  age:       %zu 바이트\n", sizeof(s1.age));
    printf("  gpa:       %zu 바이트\n", sizeof(s1.gpa));
    printf("  major:     %zu 바이트\n", sizeof(s1.major));
    printf("(패딩으로 인해 멤버 크기의 합보다 클 수 있음)\n");

    return 0;
}
