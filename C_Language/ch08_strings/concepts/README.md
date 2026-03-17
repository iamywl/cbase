# 제8장: 문자열 (Strings)

## 8.1 문자열이란?

C 언어에서 문자열은 **char 배열에 저장된 문자들의 나열**이며, 끝에 **널 문자(`'\0'`)**가 반드시 포함된다.

```
문자열 "Hello"의 메모리 구조:

인덱스:  [0]  [1]  [2]  [3]  [4]  [5]
        +----+----+----+----+----+----+
        | 'H'| 'e'| 'l'| 'l'| 'o'|'\0'|
        +----+----+----+----+----+----+

→ 문자 5개 + 널 문자 1개 = 최소 6바이트 필요
```

### 문자열 선언 방법

```c
/* 방법 1: char 배열로 선언 (수정 가능) */
char str1[10] = "Hello";       /* 크기 10인 배열에 저장 */
char str2[] = "Hello";         /* 크기 자동 결정 (6바이트) */
char str3[] = {'H', 'e', 'l', 'l', 'o', '\0'};  /* 개별 문자로 초기화 */

/* 방법 2: 문자열 포인터 (문자열 리터럴, 수정 불가) */
const char *str4 = "Hello";    /* 읽기 전용 */
```

### char 배열 vs 문자열 포인터

| 구분 | `char str[] = "Hi"` | `const char *str = "Hi"` |
|------|---------------------|--------------------------|
| 저장 위치 | 스택 (배열 복사) | 읽기 전용 데이터 영역 |
| 수정 가능 | O | X (수정 시 오류) |
| `sizeof` | 배열 전체 크기 | 포인터 크기 (8바이트) |

---

## 8.2 문자열 입출력

### 출력 함수

```c
char name[] = "홍길동";

/* printf: 서식 지정 출력 */
printf("이름: %s\n", name);

/* puts: 문자열 출력 후 자동 줄바꿈 */
puts(name);
```

### 입력 함수

```c
char buffer[100];

/* scanf: 공백 전까지만 읽음 (주의!) */
scanf("%s", buffer);           /* "Hello World" 입력 시 "Hello"만 저장 */

/* fgets: 공백 포함, 지정한 크기만큼 안전하게 읽음 (권장) */
fgets(buffer, sizeof(buffer), stdin);
/* 주의: fgets는 줄바꿈 문자('\n')도 함께 저장함 */

/* gets: 버퍼 크기 제한 없음 → 버퍼 오버플로 위험! (사용 금지) */
/* gets(buffer);  // 절대 사용하지 말 것! C11에서 제거됨 */
```

### fgets 사용 시 줄바꿈 문자 제거

```c
#include <string.h>

fgets(buffer, sizeof(buffer), stdin);

/* 줄바꿈 문자 제거 방법 */
size_t len = strlen(buffer);
if (len > 0 && buffer[len - 1] == '\n') {
    buffer[len - 1] = '\0';
}
```

---

## 8.3 문자열 함수

`<string.h>` 헤더에 정의된 주요 함수들이다.

### strlen - 문자열 길이

```c
#include <string.h>

char str[] = "Hello";
size_t len = strlen(str);  /* 5 (널 문자 제외) */
```

### strcpy - 문자열 복사

```c
char src[] = "Hello";
char dest[20];

strcpy(dest, src);     /* src를 dest에 복사 */
/* dest의 크기가 충분한지 프로그래머가 확인해야 함! */

/* 안전한 버전 (권장) */
strncpy(dest, src, sizeof(dest) - 1);
dest[sizeof(dest) - 1] = '\0';  /* 널 종료 보장 */
```

### strcat - 문자열 이어붙이기

```c
char str[30] = "Hello";
strcat(str, " World");   /* str = "Hello World" */

/* 안전한 버전 */
strncat(str, " World", sizeof(str) - strlen(str) - 1);
```

### strcmp - 문자열 비교

```c
char a[] = "apple";
char b[] = "banana";

int result = strcmp(a, b);
/* result < 0 : a가 b보다 사전순으로 앞 */
/* result == 0 : a와 b가 같음 */
/* result > 0 : a가 b보다 사전순으로 뒤 */

/* 주의: 문자열을 == 으로 비교하면 안 된다! (주소 비교가 됨) */
/* if (a == b)  // 잘못된 비교! */
/* if (strcmp(a, b) == 0)  // 올바른 비교 */
```

### strstr - 부분 문자열 검색

```c
char text[] = "Hello World";
char *found = strstr(text, "World");

if (found != NULL) {
    printf("찾은 위치: %ld\n", found - text);  /* 6 */
    printf("찾은 부분: %s\n", found);          /* "World" */
}
```

### 함수 요약표

| 함수 | 기능 | 반환값 |
|------|------|--------|
| `strlen(s)` | 문자열 길이 | 문자 수 (널 문자 제외) |
| `strcpy(dest, src)` | 문자열 복사 | dest 주소 |
| `strcat(dest, src)` | 문자열 이어붙이기 | dest 주소 |
| `strcmp(s1, s2)` | 문자열 비교 | 0(같음), 양수/음수 |
| `strstr(s, sub)` | 부분 문자열 검색 | 찾은 위치 주소 또는 NULL |
| `strchr(s, c)` | 문자 검색 | 찾은 위치 주소 또는 NULL |

---

## 8.4 문자열 배열

여러 개의 문자열을 저장하려면 **2차원 char 배열** 또는 **포인터 배열**을 사용한다.

### 2차원 char 배열

```c
/* 각 문자열의 최대 길이가 20인 5개의 문자열 */
char names[5][20] = {
    "김철수",
    "이영희",
    "박민수",
    "정수진",
    "최동현"
};

/* 접근 */
printf("%s\n", names[0]);  /* "김철수" */
printf("%c\n", names[1][0]);  /* '이' (의 첫 바이트) */
```

### 문자열 포인터 배열

```c
/* 문자열 리터럴을 가리키는 포인터 배열 (읽기 전용) */
const char *fruits[] = {
    "사과",
    "바나나",
    "포도",
    "딸기"
};
int count = sizeof(fruits) / sizeof(fruits[0]);

for (int i = 0; i < count; i++) {
    printf("%s\n", fruits[i]);
}
```

---

## 핵심 요약

| 개념 | 설명 |
|------|------|
| 문자열 | char 배열 + 널 문자(`'\0'`) |
| 입력 | `fgets` 권장 (`gets` 사용 금지) |
| 길이 | `strlen` (널 문자 제외) |
| 복사 | `strcpy` / `strncpy` |
| 비교 | `strcmp` (`==` 사용 불가) |
| 이어붙이기 | `strcat` / `strncat` |
| 검색 | `strstr`, `strchr` |
