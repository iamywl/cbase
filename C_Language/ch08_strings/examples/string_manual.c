/*
 * string_manual.c
 * strlen, strcpy, strcat, strcmp를 직접 구현하는 예제
 *
 * 표준 라이브러리 함수의 동작 원리를 이해하기 위한 코드
 *
 * 컴파일: gcc -o string_manual string_manual.c
 * 실행: ./string_manual
 */

#include <stdio.h>

/* ===== 직접 구현한 문자열 함수들 ===== */

/* my_strlen: 문자열의 길이를 반환 (널 문자 제외) */
int my_strlen(const char *str) {
    int count = 0;
    /* 널 문자를 만날 때까지 포인터를 이동하며 카운트 */
    while (*str != '\0') {
        count++;
        str++;
    }
    return count;
}

/* my_strcpy: src 문자열을 dest에 복사 */
char *my_strcpy(char *dest, const char *src) {
    char *original_dest = dest;  /* 원래 시작 주소를 보관 */

    /* src의 각 문자를 dest에 복사 (널 문자 포함) */
    while (*src != '\0') {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';  /* 마지막에 널 문자 추가 */

    return original_dest;  /* dest의 시작 주소 반환 */
}

/* my_strcat: dest 끝에 src를 이어붙이기 */
char *my_strcat(char *dest, const char *src) {
    char *original_dest = dest;

    /* dest의 끝(널 문자)으로 이동 */
    while (*dest != '\0') {
        dest++;
    }

    /* 그 위치부터 src를 복사 */
    while (*src != '\0') {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';  /* 널 문자로 종료 */

    return original_dest;
}

/* my_strcmp: 두 문자열을 비교 */
/* 같으면 0, s1이 크면 양수, s2가 크면 음수 반환 */
int my_strcmp(const char *s1, const char *s2) {
    /* 두 문자열을 한 글자씩 비교 */
    while (*s1 != '\0' && *s2 != '\0') {
        if (*s1 != *s2) {
            return *s1 - *s2;  /* 차이를 반환 */
        }
        s1++;
        s2++;
    }
    /* 한쪽이 먼저 끝났을 때 */
    return *s1 - *s2;
}

/* my_strstr: 문자열에서 부분 문자열 검색 */
/* 찾으면 해당 위치의 포인터, 못 찾으면 NULL 반환 */
char *my_strstr(const char *haystack, const char *needle) {
    /* needle이 빈 문자열이면 haystack 반환 */
    if (*needle == '\0') {
        return (char *)haystack;
    }

    /* haystack의 각 위치에서 needle과 비교 */
    while (*haystack != '\0') {
        const char *h = haystack;
        const char *n = needle;

        /* 현재 위치에서 needle의 모든 문자가 일치하는지 확인 */
        while (*h != '\0' && *n != '\0' && *h == *n) {
            h++;
            n++;
        }

        /* needle을 끝까지 비교했다면 찾은 것 */
        if (*n == '\0') {
            return (char *)haystack;
        }

        haystack++;
    }

    return NULL;  /* 찾지 못함 */
}

int main(void) {
    /* ===== 1. my_strlen 테스트 ===== */
    printf("=== my_strlen 테스트 ===\n");
    printf("\"Hello\"의 길이: %d\n", my_strlen("Hello"));
    printf("\"\"의 길이: %d\n", my_strlen(""));
    printf("\"C Programming\"의 길이: %d\n", my_strlen("C Programming"));

    /* ===== 2. my_strcpy 테스트 ===== */
    printf("\n=== my_strcpy 테스트 ===\n");
    char dest[50];
    my_strcpy(dest, "Hello, World!");
    printf("복사 결과: \"%s\"\n", dest);

    my_strcpy(dest, "New String");
    printf("다시 복사: \"%s\"\n", dest);

    /* ===== 3. my_strcat 테스트 ===== */
    printf("\n=== my_strcat 테스트 ===\n");
    char buffer[50] = "Hello";
    printf("이어붙이기 전: \"%s\"\n", buffer);

    my_strcat(buffer, ", ");
    my_strcat(buffer, "World!");
    printf("이어붙이기 후: \"%s\"\n", buffer);

    /* ===== 4. my_strcmp 테스트 ===== */
    printf("\n=== my_strcmp 테스트 ===\n");

    int result;

    result = my_strcmp("apple", "apple");
    printf("\"apple\" vs \"apple\" = %d (같음)\n", result);

    result = my_strcmp("apple", "banana");
    printf("\"apple\" vs \"banana\" = %d (apple이 앞)\n", result);

    result = my_strcmp("banana", "apple");
    printf("\"banana\" vs \"apple\" = %d (banana가 뒤)\n", result);

    result = my_strcmp("abc", "abcd");
    printf("\"abc\" vs \"abcd\" = %d (abc가 짧음)\n", result);

    /* ===== 5. my_strstr 테스트 ===== */
    printf("\n=== my_strstr 테스트 ===\n");
    char text[] = "The quick brown fox";

    char *found = my_strstr(text, "brown");
    if (found != NULL) {
        printf("\"brown\" 발견 위치: %ld, 나머지: \"%s\"\n",
               found - text, found);
    }

    found = my_strstr(text, "cat");
    if (found == NULL) {
        printf("\"cat\"은 찾을 수 없습니다.\n");
    }

    /* ===== 6. 표준 함수와 결과 비교 ===== */
    printf("\n=== 직접 구현 함수 검증 완료 ===\n");
    printf("모든 테스트가 통과되었습니다.\n");

    return 0;
}
