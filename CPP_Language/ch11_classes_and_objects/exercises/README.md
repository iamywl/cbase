# Chapter 11 연습문제: 클래스와 객체

## 문제 1: 학생 성적 관리 클래스 (기초)

`Student` 클래스를 만들도록 한다.

**요구사항:**
- 멤버 변수: 이름(`string`), 학번(`int`), 성적 배열(`double[]`, 최대 5과목)
- 생성자: 이름과 학번을 받아 초기화
- `addGrade(double grade)`: 성적 추가
- `getAverage()`: 평균 성적 반환
- `getGrade()`: 평균에 따른 학점 반환 (A: 90+, B: 80+, C: 70+, D: 60+, F: 그 외)
- `printInfo()`: 모든 정보 출력

```cpp
// 사용 예시
Student s("김철수", 20230001);
s.addGrade(95);
s.addGrade(88);
s.addGrade(76);
s.printInfo();
// 출력:
// 학번: 20230001
// 이름: 김철수
// 성적: 95 88 76
// 평균: 86.33
// 학점: B
```

---

## 문제 2: 시간 클래스 (중급)

`Time` 클래스를 만들어 시간을 표현하고 연산하도록 한다.

**요구사항:**
- 멤버 변수: 시(`hour`), 분(`minute`), 초(`second`) - 모두 `private`
- 생성자: `Time(int h, int m, int s)` (유효성 검사 포함)
- `addSeconds(int s)`: 초 단위로 시간 더하기
- `operator+`: 두 시간 더하기
- `operator-`: 두 시간의 차이를 초 단위로 반환
- `operator<<`: `HH:MM:SS` 형식으로 출력
- `operator==`, `operator<`: 비교 연산

```cpp
Time t1(1, 30, 45);   // 01:30:45
Time t2(0, 45, 30);   // 00:45:30
Time t3 = t1 + t2;    // 02:16:15
cout << t3 << endl;   // 02:16:15
```

---

## 문제 3: 복소수 클래스 (중급)

`Complex` 클래스를 만들도록 한다. (복소수: a + bi)

**요구사항:**
- 멤버 변수: 실수부(`real`), 허수부(`imag`)
- 연산자 오버로딩: `+`, `-`, `*`, `==`
- 스트림 출력: `3 + 2i`, `5 - 1i`, `4` (허수부가 0), `3i` (실수부가 0)
- `magnitude()`: 크기 반환 (sqrt(real^2 + imag^2))
- `conjugate()`: 켤레 복소수 반환 (a + bi → a - bi)

```cpp
Complex a(3, 2);    // 3 + 2i
Complex b(1, -1);   // 1 - 1i
cout << a + b;      // 4 + 1i
cout << a * b;      // 5 - 1i
```

**힌트:** 복소수 곱셈 (a+bi)(c+di) = (ac-bd) + (ad+bc)i

---

## 문제 4: 동적 배열 클래스 (고급)

`DynamicArray` 클래스를 만들도록 한다 (간단한 `vector` 구현).

**요구사항:**
- 멤버 변수: 동적 배열 포인터, 크기(`size`), 용량(`capacity`)
- 생성자, 복사 생성자, 소멸자 구현
- `push_back(int value)`: 끝에 추가 (용량이 부족하면 2배로 확장)
- `pop_back()`: 끝에서 제거
- `operator[]`: 인덱싱 (범위 검사 포함)
- `getSize()`, `getCapacity()`: 크기/용량 조회
- `print()`: 전체 출력

```cpp
DynamicArray arr;
arr.push_back(10);
arr.push_back(20);
arr.push_back(30);
cout << arr[1];      // 20
cout << arr.getSize();  // 3
arr.pop_back();
arr.print();         // [10, 20]
```

**핵심 포인트:** 복사 생성자에서 **깊은 복사(deep copy)** 를 구현해야 한다!

---

## 문제 5: 날짜 클래스 (중급)

`Date` 클래스를 만들도록 한다.

**요구사항:**
- 멤버 변수: 년(`year`), 월(`month`), 일(`day`)
- 유효성 검사: 월(1-12), 일(각 월에 맞게), 윤년 고려
- `operator++`: 다음 날로 이동 (전위/후위)
- `operator-`: 두 날짜 사이의 일수 차이
- `operator<<`: `YYYY-MM-DD` 형식 출력
- `getDayOfWeek()`: 요일 반환 ("월요일", "화요일", ...)
- `isLeapYear()`: 윤년 판별

```cpp
Date d(2024, 2, 28);
cout << d << endl;     // 2024-02-28
++d;
cout << d << endl;     // 2024-02-29 (윤년!)
++d;
cout << d << endl;     // 2024-03-01
```

---

## 문제 6: 정적 멤버 활용 - 고유 ID 생성기 (기초)

모든 객체가 자동으로 **고유한 ID**를 갖도록 클래스를 설계하도록 한다.

**요구사항:**
- `UniqueObject` 클래스
- `static int nextId`: 다음에 부여할 ID (클래스 공유)
- `int id`: 각 객체의 고유 ID
- 생성자에서 자동으로 ID 부여 (1부터 시작)
- 복사해도 새로운 ID 부여
- `static int getTotalCreated()`: 지금까지 생성된 총 객체 수

```cpp
UniqueObject a;        // id = 1
UniqueObject b;        // id = 2
UniqueObject c = a;    // id = 3 (복사해도 새 ID!)
cout << a.getId();     // 1
cout << c.getId();     // 3
cout << UniqueObject::getTotalCreated();  // 3
```

---

## 난이도 가이드

| 문제 | 난이도 | 핵심 개념 |
|------|--------|----------|
| 1번 | ★☆☆ | 기본 클래스 구조, 멤버 함수 |
| 2번 | ★★☆ | 연산자 오버로딩, const |
| 3번 | ★★☆ | 연산자 오버로딩, 수학 연산 |
| 4번 | ★★★ | 동적 메모리, 깊은 복사, 소멸자 |
| 5번 | ★★☆ | 날짜 로직, 연산자 오버로딩 |
| 6번 | ★☆☆ | 정적 멤버, 복사 생성자 |
