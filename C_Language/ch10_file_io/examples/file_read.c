/*
 * file_read.c
 * 텍스트 파일을 읽는 다양한 방법 예제
 *
 * 주의: 이 프로그램을 실행하기 전에 file_write를 먼저 실행하여
 *       테스트 파일을 생성해야 한다.
 *       또는 이 프로그램이 직접 테스트 파일을 생성한다.
 *
 * 컴파일: gcc -o file_read file_read.c
 * 실행: ./file_read
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* 테스트용 파일 생성 함수 */
void createTestFile(void) {
    FILE *fp = fopen("test_data.txt", "w");
    if (fp == NULL) {
        printf("테스트 파일 생성 실패!\n");
        return;
    }

    fprintf(fp, "Kim 20 3.8\n");
    fprintf(fp, "Lee 21 4.0\n");
    fprintf(fp, "Park 19 3.5\n");
    fprintf(fp, "Jung 22 3.9\n");
    fprintf(fp, "Choi 20 3.7\n");

    fclose(fp);
    printf("테스트 파일 test_data.txt가 생성되었습니다.\n\n");
}

int main(void) {
    char line[256];
    FILE *fp;

    /* 테스트 파일 생성 */
    createTestFile();

    /* ===== 1. fgets로 한 줄씩 읽기 ===== */
    printf("=== fgets로 한 줄씩 읽기 ===\n");

    fp = fopen("test_data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    int lineNum = 1;
    /* fgets는 파일 끝에 도달하면 NULL을 반환 */
    while (fgets(line, sizeof(line), fp) != NULL) {
        /* 줄바꿈 문자 제거 */
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        printf("  %d행: [%s]\n", lineNum++, line);
    }

    fclose(fp);

    /* ===== 2. fscanf로 서식에 맞게 읽기 ===== */
    printf("\n=== fscanf로 구조화된 데이터 읽기 ===\n");

    fp = fopen("test_data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    char name[20];
    int age;
    double gpa;

    printf("  %-10s %5s %6s\n", "이름", "나이", "학점");
    printf("  ─────────────────────────\n");

    /* fscanf는 성공적으로 읽은 항목 수를 반환 */
    /* 3개 항목을 모두 읽었을 때만 반복 */
    while (fscanf(fp, "%s %d %lf", name, &age, &gpa) == 3) {
        printf("  %-10s %5d %6.1f\n", name, age, gpa);
    }

    fclose(fp);

    /* ===== 3. fgetc로 한 문자씩 읽기 ===== */
    printf("\n=== fgetc로 한 문자씩 읽기 ===\n");

    fp = fopen("test_data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    int ch;
    int charCount = 0;
    int lineCount = 0;

    /* fgetc는 파일 끝에서 EOF를 반환 */
    /* 주의: 반환값은 int형이어야 함 (EOF = -1) */
    while ((ch = fgetc(fp)) != EOF) {
        charCount++;
        if (ch == '\n') {
            lineCount++;
        }
    }

    printf("  총 문자 수: %d\n", charCount);
    printf("  총 줄 수: %d\n", lineCount);

    fclose(fp);

    /* ===== 4. 파일 전체를 메모리에 읽기 ===== */
    printf("\n=== 파일 전체를 메모리에 읽기 ===\n");

    fp = fopen("test_data.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    /* 파일 크기 구하기 */
    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    fseek(fp, 0, SEEK_SET);  /* 다시 시작으로 */

    printf("  파일 크기: %ld 바이트\n", fileSize);

    /* 파일 크기만큼 메모리 할당 */
    char *buffer = (char *)malloc(fileSize + 1);  /* +1은 널 문자용 */
    if (buffer == NULL) {
        printf("메모리 할당 실패!\n");
        fclose(fp);
        return 1;
    }

    /* 파일 전체 읽기 */
    size_t bytesRead = fread(buffer, 1, fileSize, fp);
    buffer[bytesRead] = '\0';  /* 문자열로 사용하기 위해 널 종료 */

    printf("  읽은 바이트: %lu\n", bytesRead);
    printf("  내용:\n%s", buffer);

    free(buffer);
    fclose(fp);

    /* ===== 5. 존재하지 않는 파일 열기 ===== */
    printf("\n=== 파일 열기 실패 처리 ===\n");

    fp = fopen("nonexistent_file.txt", "r");
    if (fp == NULL) {
        printf("  'nonexistent_file.txt'를 열 수 없습니다.\n");
        printf("  → 파일이 존재하지 않거나 권한이 없습니다.\n");
        /* perror를 사용하면 더 자세한 오류 메시지를 볼 수 있다 */
        perror("  시스템 오류 메시지");
    }

    return 0;
}
