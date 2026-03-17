/*
 * string_functions.c
 * 문자열 라이브러리 함수 활용 예제
 *
 * 사용하는 함수: strlen, strcpy, strcat, strcmp, strstr, strchr
 *
 * 컴파일: gcc -o string_functions string_functions.c
 * 실행: ./string_functions
 */

#include <stdio.h>
#include <string.h>

int main(void) {
    /* ===== 1. strlen - 문자열 길이 ===== */
    printf("=== strlen (문자열 길이) ===\n");
    char str[] = "Hello, World!";
    printf("문자열: \"%s\"\n", str);
    printf("길이: %zu (널 문자 제외)\n", strlen(str));

    /* 빈 문자열의 길이 */
    char empty[] = "";
    printf("빈 문자열의 길이: %zu\n", strlen(empty));

    /* ===== 2. strcpy / strncpy - 문자열 복사 ===== */
    printf("\n=== strcpy (문자열 복사) ===\n");
    char src[] = "C Programming";
    char dest[30];

    strcpy(dest, src);  /* src를 dest에 복사 */
    printf("원본 (src):  \"%s\"\n", src);
    printf("복사본 (dest): \"%s\"\n", dest);

    /* strncpy: 최대 n글자만 복사 (안전한 버전) */
    char safe_dest[10];
    strncpy(safe_dest, src, sizeof(safe_dest) - 1);
    safe_dest[sizeof(safe_dest) - 1] = '\0';  /* 널 종료 보장 */
    printf("안전한 복사 (10바이트): \"%s\"\n", safe_dest);

    /* ===== 3. strcat / strncat - 문자열 이어붙이기 ===== */
    printf("\n=== strcat (문자열 이어붙이기) ===\n");
    char greeting[50] = "Hello";
    printf("이어붙이기 전: \"%s\"\n", greeting);

    strcat(greeting, ", ");
    strcat(greeting, "World!");
    printf("이어붙이기 후: \"%s\"\n", greeting);

    /* strncat: 최대 n글자만 이어붙이기 */
    char buf[20] = "Hi";
    strncat(buf, " there, how are you?", sizeof(buf) - strlen(buf) - 1);
    printf("안전한 이어붙이기: \"%s\"\n", buf);

    /* ===== 4. strcmp / strncmp - 문자열 비교 ===== */
    printf("\n=== strcmp (문자열 비교) ===\n");
    char s1[] = "apple";
    char s2[] = "banana";
    char s3[] = "apple";

    int result;

    result = strcmp(s1, s2);
    printf("\"%s\" vs \"%s\" = %d", s1, s2, result);
    if (result < 0) printf(" (s1이 사전순으로 앞)\n");
    else if (result > 0) printf(" (s1이 사전순으로 뒤)\n");
    else printf(" (같음)\n");

    result = strcmp(s1, s3);
    printf("\"%s\" vs \"%s\" = %d", s1, s3, result);
    if (result == 0) printf(" (같음)\n");
    else printf(" (다름)\n");

    /* 대소문자 비교 주의 */
    printf("\n주의: 대소문자 비교\n");
    printf("\"ABC\" vs \"abc\" = %d (대문자가 더 작음)\n", strcmp("ABC", "abc"));

    /* ===== 5. strstr - 부분 문자열 검색 ===== */
    printf("\n=== strstr (부분 문자열 검색) ===\n");
    char text[] = "The quick brown fox jumps over the lazy dog";
    printf("전체 문자열: \"%s\"\n", text);

    char *found = strstr(text, "fox");
    if (found != NULL) {
        printf("\"fox\" 발견! 위치: %ld번째 문자\n", found - text);
        printf("찾은 위치부터: \"%s\"\n", found);
    }

    /* 없는 문자열 검색 */
    found = strstr(text, "cat");
    if (found == NULL) {
        printf("\"cat\"은 찾을 수 없습니다.\n");
    }

    /* ===== 6. strchr - 문자 검색 ===== */
    printf("\n=== strchr (문자 검색) ===\n");
    char sentence[] = "Hello, World!";
    char *pos = strchr(sentence, 'W');
    if (pos != NULL) {
        printf("'W' 발견! 위치: %ld번째\n", pos - sentence);
    }

    /* 특정 문자의 모든 출현 위치 찾기 */
    printf("\n'l'의 모든 출현 위치: ");
    pos = sentence;
    while ((pos = strchr(pos, 'l')) != NULL) {
        printf("%ld ", pos - sentence);
        pos++;  /* 다음 위치부터 다시 검색 */
    }
    printf("\n");

    /* ===== 7. 실용 예제: 단어 개수 세기 ===== */
    printf("\n=== 실용 예제: 공백 기준 단어 수 ===\n");
    char phrase[] = "C programming is fun and powerful";
    int wordCount = 1;  /* 첫 번째 단어 포함 */
    for (int i = 0; phrase[i] != '\0'; i++) {
        if (phrase[i] == ' ') {
            wordCount++;
        }
    }
    printf("문장: \"%s\"\n", phrase);
    printf("단어 수: %d\n", wordCount);

    return 0;
}
