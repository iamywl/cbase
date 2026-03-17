/*
 * string_basic.c
 * 문자열 선언, 입출력 예제
 *
 * 컴파일: gcc -o string_basic string_basic.c
 * 실행: ./string_basic
 */

#include <stdio.h>
#include <string.h>

int main(void) {
    /* ===== 1. 문자열 선언과 초기화 ===== */
    printf("=== 문자열 선언과 초기화 ===\n");

    /* 방법 1: 문자열 리터럴로 초기화 */
    char str1[] = "Hello, World!";

    /* 방법 2: 크기를 지정하여 선언 */
    char str2[20] = "C Language";

    /* 방법 3: 개별 문자로 초기화 */
    char str3[] = {'H', 'i', '!', '\0'};  /* 널 문자 필수! */

    printf("str1: %s\n", str1);
    printf("str2: %s\n", str2);
    printf("str3: %s\n", str3);

    /* ===== 2. 문자열 길이와 배열 크기 ===== */
    printf("\n=== 문자열 길이 vs 배열 크기 ===\n");
    printf("str1의 문자열 길이 (strlen): %zu\n", strlen(str1));  /* 13 */
    printf("str1의 배열 크기 (sizeof): %zu\n", sizeof(str1));    /* 14 (널 문자 포함) */
    printf("str2의 문자열 길이 (strlen): %zu\n", strlen(str2));  /* 10 */
    printf("str2의 배열 크기 (sizeof): %zu\n", sizeof(str2));    /* 20 (선언한 크기) */

    /* ===== 3. 문자열 출력 방법 ===== */
    printf("\n=== 다양한 출력 방법 ===\n");

    /* printf로 출력 */
    printf("printf: %s\n", str1);

    /* puts로 출력 (자동 줄바꿈) */
    printf("puts: ");
    puts(str1);

    /* 한 글자씩 출력 */
    printf("한 글자씩: ");
    for (int i = 0; str1[i] != '\0'; i++) {
        printf("%c", str1[i]);
    }
    printf("\n");

    /* ===== 4. 문자열 입력 (fgets 사용) ===== */
    printf("\n=== 문자열 입력 (데모) ===\n");

    /* fgets 사용법 설명 */
    char input[50];

    /*
     * fgets(buffer, size, stdin) 사용법:
     *   - buffer: 입력을 저장할 배열
     *   - size: 최대 읽을 문자 수 (널 문자 포함)
     *   - stdin: 표준 입력 (키보드)
     *
     * 실제 사용 시:
     *   printf("이름을 입력하세요: ");
     *   fgets(input, sizeof(input), stdin);
     */

    /* 데모를 위해 직접 값 설정 */
    strcpy(input, "테스트 문자열");
    printf("입력된 문자열: %s\n", input);

    /* ===== 5. 문자열의 각 문자 접근 ===== */
    printf("\n=== 문자열의 각 문자 접근 ===\n");
    char word[] = "ABCDE";
    printf("문자열: %s\n", word);
    for (int i = 0; i < (int)strlen(word); i++) {
        printf("  word[%d] = '%c' (ASCII: %d)\n", i, word[i], word[i]);
    }

    /* ===== 6. 문자열 수정 ===== */
    printf("\n=== 문자열 수정 ===\n");
    char greeting[20] = "Hello";
    printf("수정 전: %s\n", greeting);

    greeting[0] = 'h';  /* 첫 글자를 소문자로 변경 */
    printf("수정 후: %s\n", greeting);

    /* ===== 7. 문자열 배열 ===== */
    printf("\n=== 문자열 배열 ===\n");
    char cities[][10] = {"Seoul", "Busan", "Daegu", "Incheon"};
    int count = sizeof(cities) / sizeof(cities[0]);

    for (int i = 0; i < count; i++) {
        printf("  cities[%d] = %s\n", i, cities[i]);
    }

    return 0;
}
