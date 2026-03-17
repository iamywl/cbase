# 제9장 연습문제: 구조체

## 연습문제 1: 좌표 구조체 활용

2차원 좌표를 나타내는 `Point` 구조체를 정의하고, 다음 함수들을 구현하시오.

```c
typedef struct {
    double x;
    double y;
} Point;
```

**구현할 함수:**
- `double distance(Point p1, Point p2)` : 두 점 사이의 거리
- `Point midpoint(Point p1, Point p2)` : 두 점의 중점
- `void printPoint(Point p)` : 좌표 출력

**힌트:** 거리 공식: `sqrt((x2-x1)^2 + (y2-y1)^2)`, `<math.h>`의 `sqrt()` 사용.
컴파일 시 `-lm` 옵션 필요: `gcc -o ex1 ex1.c -lm`

---

## 연습문제 2: 도서 관리 시스템

도서 정보를 관리하는 프로그램을 작성하시오.

```c
typedef struct {
    char title[50];
    char author[30];
    int year;
    double price;
} Book;
```

**요구사항:**
- 최대 20권의 도서를 구조체 배열로 관리
- 다음 기능을 함수로 구현:
  1. 도서 추가
  2. 전체 도서 목록 출력
  3. 제목으로 도서 검색
  4. 가격 기준 정렬 (오름차순)
  5. 특정 연도 이후 출판된 도서 필터링

---

## 연습문제 3: 복소수 연산

복소수를 구조체로 정의하고, 사칙연산을 구현하시오.

```c
typedef struct {
    double real;  /* 실수부 */
    double imag;  /* 허수부 */
} Complex;
```

**구현할 함수:**
- `Complex add(Complex a, Complex b)` : 덧셈
- `Complex subtract(Complex a, Complex b)` : 뺄셈
- `Complex multiply(Complex a, Complex b)` : 곱셈
- `void printComplex(Complex c)` : 출력 (예: `3.0 + 2.0i`)

**곱셈 공식:** `(a+bi)(c+di) = (ac-bd) + (ad+bc)i`

---

## 연습문제 4: 직원 급여 관리

직원 정보를 구조체로 관리하고, 급여를 계산하는 프로그램을 작성하시오.

```c
typedef struct {
    char name[20];
    int employeeId;
    double baseSalary;
    double bonus;
} Employee;
```

**요구사항:**
- 구조체 포인터를 매개변수로 사용할 것
- 다음 함수를 구현:
  1. `void initEmployee(Employee *e, ...)` : 직원 초기화
  2. `double totalSalary(const Employee *e)` : 총 급여 (기본급 + 보너스)
  3. `void raiseSalary(Employee *e, double percent)` : 기본급 인상
  4. `void printEmployee(const Employee *e)` : 직원 정보 출력

---

## 연습문제 5: 학생 성적 관리 (종합)

학생의 여러 과목 성적을 관리하는 프로그램을 작성하시오.

```c
#define MAX_SUBJECTS 5

typedef struct {
    char name[20];
    int scores[MAX_SUBJECTS];  /* 과목별 점수 */
    double average;            /* 평균 */
    char grade;                /* 학점 (A, B, C, D, F) */
} StudentRecord;
```

**요구사항:**
- 5명의 학생 데이터를 구조체 배열로 관리
- 각 학생의 평균을 계산하여 `average` 멤버에 저장
- 평균에 따른 학점 부여 (90이상 A, 80이상 B, 70이상 C, 60이상 D, 나머지 F)
- 전체 학생의 성적표를 표 형태로 출력
- 과목별 평균, 전체 평균, 최고/최저 평균 학생 출력
- 평균 기준으로 내림차순 정렬
