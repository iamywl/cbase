/*
 * file_write.c
 * 텍스트 파일에 데이터를 쓰는 예제
 *
 * 컴파일: gcc -o file_write file_write.c
 * 실행: ./file_write
 */

#include <stdio.h>

int main(void) {
    /* ===== 1. fprintf로 파일 쓰기 ===== */
    printf("=== 텍스트 파일 쓰기 ===\n");

    /* 파일 열기 (쓰기 모드) */
    FILE *fp = fopen("output.txt", "w");

    /* 파일 열기 실패 검사 */
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    /* fprintf로 데이터 쓰기 (printf와 동일한 서식) */
    fprintf(fp, "=== 학생 성적표 ===\n\n");
    fprintf(fp, "%-10s %6s %6s %6s %8s\n", "이름", "국어", "영어", "수학", "평균");
    fprintf(fp, "──────────────────────────────────────\n");

    /* 학생 데이터 */
    const char *names[] = {"Kim", "Lee", "Park", "Choi", "Jung"};
    int kor[] = {95, 88, 76, 92, 85};
    int eng[] = {90, 95, 82, 78, 91};
    int math[] = {88, 92, 90, 85, 79};

    for (int i = 0; i < 5; i++) {
        double avg = (kor[i] + eng[i] + math[i]) / 3.0;
        fprintf(fp, "%-10s %6d %6d %6d %8.1f\n",
                names[i], kor[i], eng[i], math[i], avg);
    }

    fprintf(fp, "\n작성일: 2024년 3월\n");

    /* 파일 닫기 */
    fclose(fp);
    printf("output.txt 파일이 생성되었습니다.\n");

    /* ===== 2. fputs로 파일 쓰기 ===== */
    printf("\n=== fputs로 파일 쓰기 ===\n");

    fp = fopen("message.txt", "w");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    /* fputs는 문자열을 그대로 출력 (자동 줄바꿈 없음) */
    fputs("안녕하세요.\n", fp);
    fputs("C 언어 파일 입출력 예제입니다.\n", fp);
    fputs("fputs 함수로 작성되었습니다.\n", fp);

    fclose(fp);
    printf("message.txt 파일이 생성되었습니다.\n");

    /* ===== 3. 추가 쓰기 (append) 모드 ===== */
    printf("\n=== 추가 쓰기 모드 (\"a\") ===\n");

    /* "a" 모드: 기존 내용 유지, 끝에 추가 */
    fp = fopen("message.txt", "a");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    fputs("\n--- 추가된 내용 ---\n", fp);
    fputs("이 줄은 추가 쓰기 모드로 작성되었습니다.\n", fp);

    fclose(fp);
    printf("message.txt 파일에 내용이 추가되었습니다.\n");

    /* ===== 4. fputc로 한 문자씩 쓰기 ===== */
    printf("\n=== fputc로 한 문자씩 쓰기 ===\n");

    fp = fopen("alphabet.txt", "w");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    /* 알파벳 대문자를 한 글자씩 쓰기 */
    for (char c = 'A'; c <= 'Z'; c++) {
        fputc(c, fp);
    }
    fputc('\n', fp);

    /* 알파벳 소문자를 한 글자씩 쓰기 */
    for (char c = 'a'; c <= 'z'; c++) {
        fputc(c, fp);
    }
    fputc('\n', fp);

    fclose(fp);
    printf("alphabet.txt 파일이 생성되었습니다.\n");

    /* ===== 5. 작성한 파일 내용 확인 ===== */
    printf("\n=== output.txt 내용 확인 ===\n");

    fp = fopen("output.txt", "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 1;
    }

    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);  /* fgets는 줄바꿈 문자를 포함하므로 \n 불필요 */
    }

    fclose(fp);

    return 0;
}
