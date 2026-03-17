/*
 * struct_array.c
 * 구조체 배열로 학생 명단 관리 예제
 *
 * 컴파일: gcc -o struct_array struct_array.c
 * 실행: ./struct_array
 */

#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 10

/* 학생 구조체 */
typedef struct {
    char name[20];
    int id;
    double score;
} Student;

/* 학생 정보를 출력하는 함수 */
void printStudentList(Student students[], int count) {
    printf("┌─────┬──────────────┬──────────┬────────┐\n");
    printf("│ No. │     이름     │   학번   │  점수  │\n");
    printf("├─────┼──────────────┼──────────┼────────┤\n");
    for (int i = 0; i < count; i++) {
        printf("│ %3d │ %-12s │ %8d │ %6.1f │\n",
               i + 1, students[i].name, students[i].id, students[i].score);
    }
    printf("└─────┴──────────────┴──────────┴────────┘\n");
}

/* 평균 점수를 계산하는 함수 */
double calcAverage(Student students[], int count) {
    double sum = 0;
    for (int i = 0; i < count; i++) {
        sum += students[i].score;
    }
    return (count > 0) ? sum / count : 0.0;
}

/* 최고 점수 학생을 찾는 함수 (인덱스 반환) */
int findTopStudent(Student students[], int count) {
    int topIdx = 0;
    for (int i = 1; i < count; i++) {
        if (students[i].score > students[topIdx].score) {
            topIdx = i;
        }
    }
    return topIdx;
}

/* 점수 기준 내림차순 정렬 (버블 정렬) */
void sortByScore(Student students[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (students[j].score < students[j + 1].score) {
                /* 구조체 전체를 교환 */
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

/* 이름으로 학생 검색 (인덱스 반환, 없으면 -1) */
int findByName(Student students[], int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main(void) {
    /* ===== 1. 구조체 배열 선언과 초기화 ===== */
    Student students[] = {
        {"Kim CS",     20230001, 92.5},
        {"Lee YH",     20230002, 98.0},
        {"Park MS",    20230003, 85.5},
        {"Jung SJ",    20230004, 91.0},
        {"Choi DH",    20230005, 88.5},
        {"Han JW",     20230006, 95.0},
        {"Yoon SH",    20230007, 79.5}
    };
    int count = sizeof(students) / sizeof(students[0]);

    /* ===== 2. 전체 학생 목록 출력 ===== */
    printf("=== 학생 명단 ===\n");
    printStudentList(students, count);

    /* ===== 3. 통계 출력 ===== */
    printf("\n=== 통계 ===\n");
    double avg = calcAverage(students, count);
    printf("전체 평균: %.2f\n", avg);

    int topIdx = findTopStudent(students, count);
    printf("최고 점수: %s (%.1f점)\n",
           students[topIdx].name, students[topIdx].score);

    /* ===== 4. 이름으로 검색 ===== */
    printf("\n=== 학생 검색 ===\n");
    const char *searchName = "Park MS";
    int idx = findByName(students, count, searchName);
    if (idx >= 0) {
        printf("\"%s\" 검색 결과: 학번 %d, 점수 %.1f\n",
               searchName, students[idx].id, students[idx].score);
    } else {
        printf("\"%s\"을(를) 찾을 수 없습니다.\n", searchName);
    }

    /* ===== 5. 점수 기준 정렬 ===== */
    printf("\n=== 점수 순 정렬 (내림차순) ===\n");
    sortByScore(students, count);
    printStudentList(students, count);

    /* ===== 6. 평균 이상인 학생 필터 ===== */
    printf("\n=== 평균(%.2f) 이상인 학생 ===\n", avg);
    for (int i = 0; i < count; i++) {
        if (students[i].score >= avg) {
            printf("  %s: %.1f점\n", students[i].name, students[i].score);
        }
    }

    return 0;
}
