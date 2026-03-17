# 제9장 연습문제

## 문제 1: 시간 구조체
다음 멤버를 가진 `Time` 구조체를 작성하시오.
- 멤버 변수: `int hour`, `int minute`, `int second`
- 생성자: 시, 분, 초를 매개변수로 받는 생성자
- 멤버 함수:
  - `void print() const`: "HH:MM:SS" 형식으로 출력 (한 자리 수는 앞에 0 붙이기)
  - `int totalSeconds() const`: 총 초 단위로 변환하여 반환
  - `void addSeconds(int s)`: s초를 더함 (60초 이상이면 분, 시 자동 조정)

**출력 예시:**
```
시간: 14:05:30
총 초: 50730
30초 추가 후: 14:06:00
```

---

## 문제 2: 은행 계좌 구조체
`BankAccount` 구조체를 작성하시오.
- 멤버 변수: `string owner`, `int accountNumber`, `double balance`
- 멤버 함수:
  - `void deposit(double amount)`: 입금
  - `bool withdraw(double amount)`: 출금 (잔액 부족 시 `false` 반환)
  - `void print() const`: 계좌 정보 출력

두 개의 계좌를 만들어 입금, 출금, 잔액 조회를 수행하시오.

---

## 문제 3: 벡터와 구조체 - 도서 관리
`Book` 구조체를 정의하고 `vector<Book>`을 사용하여 간단한 도서 관리 프로그램을 작성하시오.
- 멤버: `string title`, `string author`, `int year`, `bool available`
- 기능:
  1. 도서 추가
  2. 전체 도서 목록 출력
  3. 제목으로 도서 검색
  4. 대출/반납 처리

---

## 문제 4: 구조체 배열과 정렬
`Student` 구조체 (`name`, `score`)를 정의하고, 5명의 학생 데이터를 입력받으시오.
- 점수 기준 내림차순으로 정렬하여 출력하시오.
- 정렬에는 `<algorithm>`의 `sort`를 사용하시오.

> **힌트**: `sort`에 비교 함수를 전달할 수 있다.
> ```cpp
> sort(students.begin(), students.end(),
>      [](const Student& a, const Student& b) {
>          return a.score > b.score;
>      });
> ```
