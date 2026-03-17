/*
 * file_binary.c
 * 구조체를 바이너리 파일로 저장하고 읽는 예제
 *
 * 텍스트 파일과 달리 바이너리 파일은 데이터를 있는 그대로 저장한다.
 * 구조체, 배열 등 복잡한 데이터를 효율적으로 저장할 수 있다.
 *
 * 컴파일: gcc -o file_binary file_binary.c
 * 실행: ./file_binary
 */

#include <stdio.h>
#include <string.h>

/* 학생 구조체 정의 */
typedef struct {
    char name[20];
    int id;
    double score;
} Student;

/* 학생 정보 출력 함수 */
void printStudent(const Student *s) {
    printf("  이름: %-10s | 학번: %d | 점수: %.1f\n",
           s->name, s->id, s->score);
}

int main(void) {
    const char *filename = "students.dat";

    /* ===== 1. 구조체를 바이너리 파일에 저장 ===== */
    printf("=== 바이너리 파일에 구조체 저장 ===\n");

    Student students[] = {
        {"Kim CS",  20230001, 92.5},
        {"Lee YH",  20230002, 98.0},
        {"Park MS", 20230003, 85.5},
        {"Jung SJ", 20230004, 91.0},
        {"Choi DH", 20230005, 88.5}
    };
    int count = sizeof(students) / sizeof(students[0]);

    /* 바이너리 쓰기 모드로 파일 열기 */
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    /* 먼저 학생 수를 저장 (나중에 읽을 때 필요) */
    fwrite(&count, sizeof(int), 1, fp);

    /* 구조체 배열을 한 번에 저장 */
    size_t written = fwrite(students, sizeof(Student), count, fp);
    printf("%zu명의 학생 데이터를 저장했습니다.\n", written);
    printf("파일 크기: %lu 바이트 (int: %lu + Student * %d: %lu)\n",
           sizeof(int) + sizeof(Student) * count,
           sizeof(int), count, sizeof(Student) * count);

    fclose(fp);

    /* ===== 2. 바이너리 파일에서 구조체 읽기 ===== */
    printf("\n=== 바이너리 파일에서 구조체 읽기 ===\n");

    /* 바이너리 읽기 모드로 파일 열기 */
    fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    /* 학생 수 읽기 */
    int loadedCount;
    fread(&loadedCount, sizeof(int), 1, fp);
    printf("저장된 학생 수: %d\n", loadedCount);

    /* 구조체 배열 읽기 */
    Student loaded[10];  /* 충분한 크기의 배열 */
    size_t readCount = fread(loaded, sizeof(Student), loadedCount, fp);
    printf("읽은 학생 수: %zu\n\n", readCount);

    /* 읽은 데이터 출력 */
    for (int i = 0; i < (int)readCount; i++) {
        printStudent(&loaded[i]);
    }

    fclose(fp);

    /* ===== 3. 특정 레코드만 읽기 (fseek 활용) ===== */
    printf("\n=== 특정 레코드 랜덤 접근 ===\n");

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    /* 3번째 학생(인덱스 2) 데이터만 읽기 */
    int targetIdx = 2;
    /* int(학생 수) + Student * targetIdx 만큼 건너뛰기 */
    long offset = sizeof(int) + sizeof(Student) * targetIdx;
    fseek(fp, offset, SEEK_SET);

    Student target;
    fread(&target, sizeof(Student), 1, fp);
    printf("  %d번째 학생 (인덱스 %d):\n", targetIdx + 1, targetIdx);
    printStudent(&target);

    fclose(fp);

    /* ===== 4. 특정 레코드 수정하기 ===== */
    printf("\n=== 특정 레코드 수정 ===\n");

    /* r+b 모드: 읽기/쓰기 모두 가능 */
    fp = fopen(filename, "r+b");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    /* 1번째 학생(인덱스 0)의 점수를 수정 */
    long modifyOffset = sizeof(int);  /* 첫 번째 학생 위치 */
    fseek(fp, modifyOffset, SEEK_SET);

    Student modified;
    fread(&modified, sizeof(Student), 1, fp);
    printf("  수정 전: ");
    printStudent(&modified);

    modified.score = 99.9;  /* 점수 변경 */

    /* 다시 해당 위치로 돌아가서 쓰기 */
    fseek(fp, modifyOffset, SEEK_SET);
    fwrite(&modified, sizeof(Student), 1, fp);
    printf("  수정 후: ");
    printStudent(&modified);

    fclose(fp);

    /* ===== 5. 수정된 내용 확인 ===== */
    printf("\n=== 수정 후 전체 데이터 확인 ===\n");

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    int finalCount;
    fread(&finalCount, sizeof(int), 1, fp);

    Student finalData[10];
    fread(finalData, sizeof(Student), finalCount, fp);

    for (int i = 0; i < finalCount; i++) {
        printStudent(&finalData[i]);
    }

    fclose(fp);

    printf("\n바이너리 파일 입출력 완료.\n");

    return 0;
}
