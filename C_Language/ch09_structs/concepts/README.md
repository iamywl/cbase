# 제9장: 구조체 (Structures)

## 9.1 구조체란?

구조체(Structure)는 **서로 다른 자료형의 데이터를 하나로 묶어** 새로운 자료형을 만드는 것이다.

### 구조체가 필요한 이유

학생 한 명의 정보를 관리한다고 가정한다:

```c
/* 구조체 없이 - 변수가 흩어져 있어 관리가 어렵다 */
char name[20];
int age;
double gpa;
char major[30];

/* 학생이 여러 명이면? 배열을 각각 만들어야 한다 */
char names[100][20];
int ages[100];
double gpas[100];
/* ... 매우 비효율적! */
```

구조체를 사용하면:

```c
/* 관련 데이터를 하나로 묶기 */
struct Student {
    char name[20];
    int age;
    double gpa;
    char major[30];
};

struct Student students[100];  /* 학생 100명을 하나의 배열로 관리 */
```

---

## 9.2 구조체 선언과 사용

### 선언

```c
struct 구조체이름 {
    자료형 멤버1;
    자료형 멤버2;
    ...
};
```

```c
struct Point {
    int x;
    int y;
};
```

### 변수 선언과 초기화

```c
/* 방법 1: 선언 후 초기화 */
struct Point p1;
p1.x = 10;
p1.y = 20;

/* 방법 2: 선언과 동시에 초기화 */
struct Point p2 = {30, 40};

/* 방법 3: 지정 초기화 (C99) */
struct Point p3 = {.x = 50, .y = 60};
```

### 멤버 접근

점(`.`) 연산자를 사용하여 구조체의 멤버에 접근한다.

```c
struct Student s;
strcpy(s.name, "김철수");
s.age = 20;
s.gpa = 3.8;

printf("이름: %s\n", s.name);
printf("나이: %d\n", s.age);
printf("학점: %.1f\n", s.gpa);
```

---

## 9.3 구조체 배열

같은 구조체를 여러 개 저장할 때 배열을 사용한다.

```c
struct Student class[30];  /* 학생 30명 */

/* 초기화 */
struct Student class[] = {
    {"김철수", 20, 3.8, "컴퓨터공학"},
    {"이영희", 21, 4.0, "전자공학"},
    {"박민수", 19, 3.5, "수학"}
};

/* 접근 */
printf("첫 번째 학생: %s\n", class[0].name);
printf("두 번째 학생의 GPA: %.1f\n", class[1].gpa);
```

---

## 9.4 구조체 포인터

구조체 변수의 주소를 포인터에 저장할 수 있다.

### 화살표(`->`) 연산자

구조체 포인터로 멤버에 접근할 때는 `->` 연산자를 사용한다.

```c
struct Student s = {"김철수", 20, 3.8, "컴퓨터공학"};
struct Student *p = &s;

/* 멤버 접근 방법 비교 */
printf("%s\n", s.name);      /* 변수로 접근: 점(.) 연산자 */
printf("%s\n", (*p).name);   /* 포인터 역참조 후 점 연산자 */
printf("%s\n", p->name);     /* 화살표(->) 연산자 (위와 동일, 더 편리) */
```

`p->name`은 `(*p).name`의 **축약 표현**이다.

### 함수에 구조체 전달

```c
/* 값에 의한 전달 (복사본 생성 - 비효율적) */
void printStudent(struct Student s) {
    printf("%s, %d세\n", s.name, s.age);
}

/* 포인터로 전달 (효율적, 원본 접근 가능) */
void printStudentPtr(const struct Student *s) {
    printf("%s, %d세\n", s->name, s->age);
}
```

> **권장:** 구조체를 함수에 전달할 때는 포인터를 사용하는 것이 효율적이다.
> 수정할 필요가 없다면 `const` 키워드를 함께 사용한다.

---

## 9.5 typedef

`typedef`를 사용하면 구조체에 **별칭(alias)**을 붙여 간결하게 사용할 수 있다.

```c
/* typedef 없이 */
struct Student s1;

/* typedef 사용 */
typedef struct {
    char name[20];
    int age;
    double gpa;
} Student;

Student s2;  /* struct 키워드 없이 사용 가능 */
```

### 다양한 typedef 활용

```c
typedef int Score;           /* int에 별칭 부여 */
typedef char String[100];    /* char[100]에 별칭 부여 */

Score math_score = 95;
String greeting = "Hello";
```

---

## 9.6 중첩 구조체

구조체 안에 다른 구조체를 멤버로 포함할 수 있다.

```c
typedef struct {
    int year;
    int month;
    int day;
} Date;

typedef struct {
    char name[20];
    int age;
    Date birthday;     /* 중첩 구조체 */
} Person;

/* 사용 */
Person p;
strcpy(p.name, "김철수");
p.age = 25;
p.birthday.year = 2001;
p.birthday.month = 3;
p.birthday.day = 15;

printf("생년월일: %d-%02d-%02d\n",
       p.birthday.year, p.birthday.month, p.birthday.day);
```

---

## 9.7 공용체(union)와 열거형(enum) 간단 소개

### 공용체 (union)

공용체는 구조체와 비슷하지만, **모든 멤버가 같은 메모리 공간을 공유**한다.
가장 큰 멤버의 크기만큼만 메모리를 차지한다.

```c
union Data {
    int i;        /* 4바이트 */
    float f;      /* 4바이트 */
    char str[20]; /* 20바이트 */
};
/* sizeof(union Data) = 20 (가장 큰 멤버 크기) */

union Data d;
d.i = 10;
printf("%d\n", d.i);   /* 10 */

d.f = 3.14;
/* 주의: d.i의 값은 이제 의미 없음 (같은 메모리를 덮어씀) */
```

### 열거형 (enum)

열거형은 **관련된 상수들을 이름으로 정의**하는 방법이다.

```c
enum Color {
    RED,      /* 0 */
    GREEN,    /* 1 */
    BLUE      /* 2 */
};

enum Color c = GREEN;

/* 값을 직접 지정할 수도 있다 */
enum HttpStatus {
    OK = 200,
    NOT_FOUND = 404,
    SERVER_ERROR = 500
};
```

열거형을 사용하면 매직 넘버(의미 없는 숫자) 대신 읽기 쉬운 이름을 사용할 수 있다.

```c
/* 나쁜 예 */
if (status == 404) { ... }

/* 좋은 예 */
if (status == NOT_FOUND) { ... }
```

---

## 핵심 요약

| 개념 | 설명 |
|------|------|
| 구조체 | 서로 다른 자료형을 하나로 묶는 사용자 정의 자료형 |
| `.` 연산자 | 구조체 변수로 멤버 접근 |
| `->` 연산자 | 구조체 포인터로 멤버 접근 |
| 구조체 배열 | 같은 구조체를 여러 개 저장 |
| `typedef` | 자료형에 별칭을 부여 |
| 중첩 구조체 | 구조체 안에 구조체 포함 |
| `union` | 모든 멤버가 메모리를 공유하는 자료형 |
| `enum` | 관련 상수를 이름으로 정의 |
