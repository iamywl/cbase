/*
 * struct_pointer.c
 * 구조체 포인터와 -> 연산자 예제
 *
 * 컴파일: gcc -o struct_pointer struct_pointer.c
 * 실행: ./struct_pointer
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 좌표 구조체 */
typedef struct {
    double x;
    double y;
} Point;

/* 학생 구조체 */
typedef struct {
    char name[20];
    int age;
    double gpa;
} Student;

/* 구조체 포인터를 매개변수로 받는 함수 */
/* const를 붙여 함수 내에서 수정하지 않음을 보장 */
void printPoint(const Point *p) {
    printf("(%.1f, %.1f)\n", p->x, p->y);
}

/* 구조체 포인터로 값을 변경하는 함수 */
void movePoint(Point *p, double dx, double dy) {
    p->x += dx;  /* p가 가리키는 구조체의 x에 dx를 더함 */
    p->y += dy;
}

/* 구조체 포인터를 이용하여 학생 정보를 초기화하는 함수 */
void initStudent(Student *s, const char *name, int age, double gpa) {
    strcpy(s->name, name);
    s->age = age;
    s->gpa = gpa;
}

/* 학생 정보 출력 (포인터 매개변수) */
void printStudent(const Student *s) {
    printf("이름: %s, 나이: %d, 학점: %.2f\n", s->name, s->age, s->gpa);
}

/* 학점을 수정하는 함수 */
void updateGpa(Student *s, double newGpa) {
    printf("  %s의 학점 변경: %.2f -> %.2f\n", s->name, s->gpa, newGpa);
    s->gpa = newGpa;
}

int main(void) {
    /* ===== 1. 구조체 포인터 기본 ===== */
    printf("=== 구조체 포인터 기본 ===\n");

    Point pt = {3.0, 4.0};
    Point *pp = &pt;  /* 구조체 포인터 */

    /* 점(.) 연산자 vs 화살표(->) 연산자 */
    printf("pt.x = %.1f (점 연산자)\n", pt.x);
    printf("pp->x = %.1f (화살표 연산자)\n", pp->x);
    printf("(*pp).x = %.1f (역참조 후 점 연산자)\n", (*pp).x);

    /* ===== 2. 포인터로 구조체 수정 ===== */
    printf("\n=== 포인터로 구조체 수정 ===\n");
    printf("이동 전: ");
    printPoint(&pt);

    movePoint(&pt, 2.0, -1.0);  /* 주소를 전달하여 원본 수정 */
    printf("이동 후 (+2, -1): ");
    printPoint(&pt);

    /* ===== 3. 구조체 배열과 포인터 ===== */
    printf("\n=== 구조체 배열과 포인터 ===\n");

    Student students[3];
    initStudent(&students[0], "Kim CS", 20, 3.8);
    initStudent(&students[1], "Lee YH", 21, 4.0);
    initStudent(&students[2], "Park MS", 19, 3.5);

    /* 포인터로 배열 순회 */
    Student *sp = students;  /* 배열의 시작 주소 */
    for (int i = 0; i < 3; i++) {
        printf("  학생 %d: ", i + 1);
        printStudent(sp + i);  /* 또는 &students[i] */
    }

    /* ===== 4. 포인터를 이용한 값 변경 ===== */
    printf("\n=== 포인터로 학점 변경 ===\n");
    updateGpa(&students[0], 4.2);
    updateGpa(&students[2], 3.9);

    printf("\n변경 후 전체 목록:\n");
    for (int i = 0; i < 3; i++) {
        printf("  ");
        printStudent(&students[i]);
    }

    /* ===== 5. 동적 할당된 구조체 ===== */
    printf("\n=== 동적 할당된 구조체 ===\n");

    /* malloc으로 구조체 하나 할당 */
    Student *dynStudent = (Student *)malloc(sizeof(Student));
    if (dynStudent == NULL) {
        printf("메모리 할당 실패!\n");
        return 1;
    }

    /* -> 연산자로 멤버 접근 */
    strcpy(dynStudent->name, "Choi DH");
    dynStudent->age = 22;
    dynStudent->gpa = 3.7;

    printf("동적 할당 학생: ");
    printStudent(dynStudent);

    free(dynStudent);  /* 사용 후 반드시 해제 */
    dynStudent = NULL;

    /* ===== 6. 동적 구조체 배열 ===== */
    printf("\n=== 동적 구조체 배열 ===\n");

    int n = 3;
    Student *dynArr = (Student *)malloc(sizeof(Student) * n);
    if (dynArr == NULL) {
        printf("메모리 할당 실패!\n");
        return 1;
    }

    /* 인덱스 또는 포인터로 접근 가능 */
    initStudent(&dynArr[0], "A", 20, 3.0);
    initStudent(dynArr + 1, "B", 21, 3.5);   /* 포인터 산술 사용 */
    initStudent(dynArr + 2, "C", 22, 4.0);

    for (int i = 0; i < n; i++) {
        printf("  dynArr[%d]: ", i);
        printStudent(dynArr + i);
    }

    free(dynArr);
    dynArr = NULL;

    printf("\n모든 메모리가 정상적으로 해제되었습니다.\n");

    return 0;
}
