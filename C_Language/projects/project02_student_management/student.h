/*
 * ============================================
 *  student.h - 학생 성적 관리 헤더 파일
 * ============================================
 *
 *  헤더 파일이란?
 *   - 구조체 정의, 상수, 함수 선언을 모아놓은 "설계도"이다.
 *   - 여러 .c 파일에서 #include로 포함하여 공유한다.
 *   - 실제 구현(코드)은 들어가지 않고, "이런 것이 있다"는 선언만 한다.
 *
 *  #ifndef ~ #endif (인클루드 가드):
 *   - 헤더 파일이 여러 번 포함되는 것을 방지한다.
 *   - 만약 이 파일이 이미 포함되었다면 다시 포함하지 않는다.
 */

#ifndef STUDENT_H    /* 아직 정의되지 않았다면 */
#define STUDENT_H    /* 정의하고 아래 내용을 포함 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ── 상수 정의 ── */
#define MAX_STUDENTS  100   /* 최대 학생 수 */
#define MAX_NAME_LEN   50   /* 이름 최대 길이 */
#define DATA_FILE     "students.dat"  /* 저장 파일명 */

/* ──────────────────────────────────────────────
 *  학생 구조체 (Student)
 *
 *  구조체란?
 *   - 서로 다른 자료형의 변수들을 하나로 묶는 사용자 정의 자료형
 *   - 학생 한 명의 정보(이름, 학번, 성적)를 하나의 단위로 관리
 * ────────────────────────────────────────────── */
typedef struct {
    char   이름[MAX_NAME_LEN];  /* 학생 이름 */
    int    학번;                /* 학번 (고유 번호) */
    int    국어;                /* 국어 점수 (0~100) */
    int    영어;                /* 영어 점수 (0~100) */
    int    수학;                /* 수학 점수 (0~100) */
    double 평균;                /* 세 과목 평균 */
    int    총점;                /* 세 과목 총점 */
} Student;

/* ──────────────────────────────────────────────
 *  함수 선언 (프로토타입)
 *
 *  - 함수의 이름, 매개변수, 반환형만 적는다.
 *  - 실제 구현은 student.c에 있다.
 * ────────────────────────────────────────────── */

/* 학생 추가: 배열에 새 학생을 추가하고 현재 인원수를 갱신 */
void 학생_추가(Student students[], int *count);

/* 학생 삭제: 학번으로 찾아서 삭제 */
void 학생_삭제(Student students[], int *count);

/* 학생 검색: 학번 또는 이름으로 검색 */
void 학생_검색(const Student students[], int count);

/* 전체 출력: 모든 학생 정보를 표 형태로 출력 */
void 전체_출력(const Student students[], int count);

/* 성적 통계: 평균, 최고, 최저 성적 출력 */
void 성적_통계(const Student students[], int count);

/* 파일 저장: 현재 데이터를 파일에 저장 */
void 파일_저장(const Student students[], int count);

/* 파일 불러오기: 파일에서 데이터를 불러옴 */
int  파일_불러오기(Student students[], int *count);

/* 평균 계산: 학생의 총점과 평균을 계산하여 저장 */
void 성적_계산(Student *s);

#endif /* STUDENT_H */
