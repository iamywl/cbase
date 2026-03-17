# C/C++ 학습 계획표

> 하루 2시간 기준 | 총 약 13주 (약 3개월) | 총 136시간

---

## 전체 진행률

- [ ] Part 1: C언어 기초 (1~5주, 52시간)
- [ ] Part 2: C언어 프로젝트 (6주, 14시간)
- [ ] Part 3: C++ 기초 + OOP (7~10주, 40시간)
- [ ] Part 4: C++ 프로젝트 (11주, 10시간)
- [ ] Part 5: 종합 복습 + 심화 (12~13주, 20시간)

---

## Part 1: C언어 기초 (1~5주)

### 1주차: C언어 입문 & 기본 문법

> **목표**: printf/scanf 자유자재로 사용, 자료형 차이 이해, 연산자 우선순위 암기

- [ ] **Day 1** (2h) — Ch01 개념 읽기 + Hello World 실행 + 컴파일 과정 이해
  - [ ] `C_Language/ch01_introduction/concepts/README.md` 읽기
  - [ ] `C_Language/ch01_introduction/examples/hello.c` 직접 타이핑 & 컴파일
  - [ ] `C_Language/ch01_introduction/examples/compile_steps.c` 실행 & 이해
- [ ] **Day 2** (2h) — Ch01 연습문제 + Ch02 개념 (변수, 자료형)
  - [ ] `C_Language/ch01_introduction/exercises/README.md` 문제 풀기
  - [ ] `C_Language/ch02_variables_and_types/concepts/README.md` 읽기
- [ ] **Day 3** (2h) — Ch02 예제 실행
  - [ ] `C_Language/ch02_variables_and_types/examples/variables.c` 실행
  - [ ] `C_Language/ch02_variables_and_types/examples/sizeof_demo.c` 실행
  - [ ] `C_Language/ch02_variables_and_types/examples/type_casting.c` 실행
- [ ] **Day 4** (2h) — Ch02 연습문제 + Ch03 개념
  - [ ] `C_Language/ch02_variables_and_types/exercises/README.md` 문제 풀기
  - [ ] `C_Language/ch03_operators/concepts/README.md` 읽기
- [ ] **Day 5** (2h) — Ch03 예제 + 연습문제
  - [ ] `C_Language/ch03_operators/examples/arithmetic.c` 실행
  - [ ] `C_Language/ch03_operators/examples/bitwise.c` 실행
  - [ ] `C_Language/ch03_operators/exercises/README.md` 문제 풀기

---

### 2주차: 제어문 마스터

> **목표**: 조건문/반복문 조합으로 어떤 패턴이든 출력 가능

- [ ] **Day 1** (2h) — Ch04 개념 (조건문)
  - [ ] `C_Language/ch04_control_flow/concepts/README.md` 읽기 (if/else, switch 부분)
- [ ] **Day 2** (2h) — Ch04 조건문 예제
  - [ ] `C_Language/ch04_control_flow/examples/if_else.c` 실행 + 조건 변형해본다
  - [ ] `C_Language/ch04_control_flow/examples/switch_case.c` 실행 + 메뉴 추가해본다
- [ ] **Day 3** (2h) — Ch04 개념 (반복문) + 예제
  - [ ] `C_Language/ch04_control_flow/concepts/README.md` 읽기 (for, while, do-while 부분)
  - [ ] `C_Language/ch04_control_flow/examples/loops.c` 실행
- [ ] **Day 4** (2h) — Ch04 연습문제 전반
  - [ ] `C_Language/ch04_control_flow/exercises/README.md` 1~4번 풀기
- [ ] **Day 5** (2h) — Ch04 연습문제 후반
  - [ ] `C_Language/ch04_control_flow/exercises/README.md` 5~7번 풀기
  - [ ] 중첩 반복으로 별 패턴 자유롭게 만들어본다

---

### 3주차: 함수 & 배열

> **목표**: 함수로 코드 분리, 재귀 원리 이해, 배열 자유롭게 다루기

- [ ] **Day 1** (2h) — Ch05 개념 (함수)
  - [ ] `C_Language/ch05_functions/concepts/README.md` 읽기
- [ ] **Day 2** (2h) — Ch05 예제
  - [ ] `C_Language/ch05_functions/examples/basic_function.c` 실행
  - [ ] `C_Language/ch05_functions/examples/recursion.c` 실행 (호출 순서 추적해본다)
  - [ ] `C_Language/ch05_functions/examples/scope.c` 실행
- [ ] **Day 3** (2h) — Ch05 연습문제
  - [ ] `C_Language/ch05_functions/exercises/README.md` 문제 풀기 (재귀 집중!)
- [ ] **Day 4** (2h) — Ch06 개념 + 기본 예제
  - [ ] `C_Language/ch06_arrays/concepts/README.md` 읽기
  - [ ] `C_Language/ch06_arrays/examples/array_basic.c` 실행
- [ ] **Day 5** (2h) — Ch06 나머지 예제 + 연습문제
  - [ ] `C_Language/ch06_arrays/examples/array_2d.c` 실행
  - [ ] `C_Language/ch06_arrays/examples/array_sort.c` 실행 (버블정렬 이해)
  - [ ] `C_Language/ch06_arrays/exercises/README.md` 문제 풀기

---

### 4주차: 포인터 & 문자열 (가장 중요한 주!)

> **목표**: `*`와 `&`의 차이를 100% 이해, 포인터로 배열 순회, 문자열=char배열+'\0' 체화
>
> **주의**: 포인터는 C언어의 핵심! 이해 안 되면 다음 주로 넘어가지 말고 반복!

- [ ] **Day 1** (2h) — Ch07 개념 정독 (천천히!)
  - [ ] `C_Language/ch07_pointers/concepts/README.md` 읽기
  - [ ] 종이에 메모리 주소 그림 직접 그려본다
- [ ] **Day 2** (2h) — Ch07 기본 예제
  - [ ] `C_Language/ch07_pointers/examples/pointer_basic.c` 실행 + 값 추적
  - [ ] `C_Language/ch07_pointers/examples/swap.c` 실행 (call by reference 이해)
- [ ] **Day 3** (2h) — Ch07 심화 예제
  - [ ] `C_Language/ch07_pointers/examples/pointer_array.c` 실행
  - [ ] `C_Language/ch07_pointers/examples/dynamic_memory.c` 실행 (malloc/free)
- [ ] **Day 4** (2h) — Ch07 연습문제
  - [ ] `C_Language/ch07_pointers/exercises/README.md` 문제 풀기
  - [ ] 이해 안 되는 부분 Day1부터 다시 복습
- [ ] **Day 5** (2h) — Ch08 개념 + 예제
  - [ ] `C_Language/ch08_strings/concepts/README.md` 읽기
  - [ ] `C_Language/ch08_strings/examples/string_basic.c` 실행
  - [ ] `C_Language/ch08_strings/examples/string_functions.c` 실행
  - [ ] `C_Language/ch08_strings/examples/string_manual.c` 실행 (직접 구현 이해)
- [ ] **Day 6** (2h) — Ch08 연습문제
  - [ ] `C_Language/ch08_strings/exercises/README.md` 문제 풀기 (회문, 단어 세기 등)

---

### 5주차: 구조체 & 파일 입출력

> **목표**: 구조체로 데이터 묶기, 파일에 데이터 저장/불러오기

- [ ] **Day 1** (2h) — Ch09 개념
  - [ ] `C_Language/ch09_structs/concepts/README.md` 읽기
- [ ] **Day 2** (2h) — Ch09 예제 + 연습문제
  - [ ] `C_Language/ch09_structs/examples/struct_basic.c` 실행
  - [ ] `C_Language/ch09_structs/examples/struct_array.c` 실행
  - [ ] `C_Language/ch09_structs/examples/struct_pointer.c` 실행
  - [ ] `C_Language/ch09_structs/exercises/README.md` 문제 풀기
- [ ] **Day 3** (2h) — Ch10 개념
  - [ ] `C_Language/ch10_file_io/concepts/README.md` 읽기
- [ ] **Day 4** (2h) — Ch10 예제
  - [ ] `C_Language/ch10_file_io/examples/file_write.c` 실행
  - [ ] `C_Language/ch10_file_io/examples/file_read.c` 실행
  - [ ] `C_Language/ch10_file_io/examples/file_binary.c` 실행
- [ ] **Day 5** (2h) — Ch10 연습문제 + C언어 전체 복습
  - [ ] `C_Language/ch10_file_io/exercises/README.md` 문제 풀기
  - [ ] Ch01~Ch10 핵심 개념 한 줄씩 정리한다

---

## Part 2: C언어 프로젝트 (6주차)

### 6주차: 프로젝트 실전

> **핵심**: README만 보고 먼저 직접 구현! 막히면 모범답안 참고!

- [ ] **Day 1** (2h) — Project 1: 계산기 시작
  - [ ] `C_Language/projects/project01_calculator/README.md` 읽기
  - [ ] 직접 구현 시도
- [ ] **Day 2** (2h) — Project 1: 계산기 완성
  - [ ] 구현 완성
  - [ ] `C_Language/projects/project01_calculator/calculator.c` 모범답안 비교
- [ ] **Day 3** (2h) — Project 2: 학생 성적 관리 설계
  - [ ] `C_Language/projects/project02_student_management/README.md` 읽기
  - [ ] 구조체 설계 + 헤더 파일 작성
- [ ] **Day 4** (2h) — Project 2: 기능 구현
  - [ ] 학생 추가, 검색, 출력 기능 구현
- [ ] **Day 5** (2h) — Project 2: 파일 저장 + 완성
  - [ ] 파일 저장/불러오기 기능 추가
  - [ ] 모범답안(`student.h`, `student.c`, `main.c`) 비교
- [ ] **Day 6** (2h) — Project 3: 숫자 맞추기 게임
  - [ ] `C_Language/projects/project03_mini_game/README.md` 읽기
  - [ ] `number_game.c` 직접 구현 또는 모범답안 분석
- [ ] **Day 7** (2h) — Project 3: 행맨 게임
  - [ ] `hangman.c` 직접 구현 또는 모범답안 분석

---

## Part 3: C++ 기초 + OOP (7~10주)

### 7주차: C++이 C와 다른 점

> **목표**: C와 C++의 차이점 파악, 참조변수/오버로딩/vector 사용법

- [ ] **Day 1** (2h) — Ch01 + Ch02
  - [ ] `CPP_Language/ch01_introduction/concepts/README.md` 읽기
  - [ ] `CPP_Language/ch01_introduction/examples/hello.cpp` 실행
  - [ ] `CPP_Language/ch01_introduction/examples/input_output.cpp` 실행
  - [ ] `CPP_Language/ch02_variables_and_types/concepts/README.md` 읽기
  - [ ] `CPP_Language/ch02_variables_and_types/examples/references.cpp` 실행
  - [ ] `CPP_Language/ch02_variables_and_types/examples/auto_type.cpp` 실행
- [ ] **Day 2** (2h) — Ch03 + Ch04
  - [ ] `CPP_Language/ch03_operators/concepts/README.md` 읽기
  - [ ] `CPP_Language/ch03_operators/examples/operators.cpp` 실행
  - [ ] `CPP_Language/ch04_control_flow/concepts/README.md` 읽기
  - [ ] `CPP_Language/ch04_control_flow/examples/range_for.cpp` 실행
- [ ] **Day 3** (2h) — Ch05 함수 (C와 가장 다른 부분!)
  - [ ] `CPP_Language/ch05_functions/concepts/README.md` 읽기
  - [ ] `CPP_Language/ch05_functions/examples/overloading.cpp` 실행
  - [ ] `CPP_Language/ch05_functions/examples/default_param.cpp` 실행
  - [ ] `CPP_Language/ch05_functions/examples/call_by_ref.cpp` 실행
- [ ] **Day 4** (2h) — Ch06 + Ch07
  - [ ] `CPP_Language/ch06_arrays/concepts/README.md` 읽기
  - [ ] `CPP_Language/ch06_arrays/examples/vector_demo.cpp` 실행
  - [ ] `CPP_Language/ch07_pointers/concepts/README.md` 읽기
  - [ ] `CPP_Language/ch07_pointers/examples/new_delete.cpp` 실행
  - [ ] `CPP_Language/ch07_pointers/examples/smart_pointer.cpp` 실행
- [ ] **Day 5** (2h) — Ch08 + Ch09 + Ch10
  - [ ] `CPP_Language/ch08_strings/concepts/README.md` 읽기
  - [ ] `CPP_Language/ch08_strings/examples/string_class.cpp` 실행
  - [ ] `CPP_Language/ch09_structs/concepts/README.md` 읽기
  - [ ] `CPP_Language/ch09_structs/examples/struct_method.cpp` 실행
  - [ ] `CPP_Language/ch10_file_io/concepts/README.md` 읽기
  - [ ] `CPP_Language/ch10_file_io/examples/file_io.cpp` 실행
- [ ] **연습문제** (남는 시간에)
  - [ ] `CPP_Language/ch01_introduction/exercises/README.md`
  - [ ] `CPP_Language/ch02_variables_and_types/exercises/README.md`
  - [ ] `CPP_Language/ch03_operators/exercises/README.md`
  - [ ] `CPP_Language/ch04_control_flow/exercises/README.md`
  - [ ] `CPP_Language/ch05_functions/exercises/README.md`
  - [ ] `CPP_Language/ch06_arrays/exercises/README.md`
  - [ ] `CPP_Language/ch07_pointers/exercises/README.md`
  - [ ] `CPP_Language/ch08_strings/exercises/README.md`
  - [ ] `CPP_Language/ch09_structs/exercises/README.md`
  - [ ] `CPP_Language/ch10_file_io/exercises/README.md`

---

### 8주차: 클래스와 객체지향 입문

> **목표**: 클래스 = 설계도, 객체 = 실체 개념 확실히 이해

- [ ] **Day 1** (2h) — Ch11 개념 정독
  - [ ] `CPP_Language/ch11_classes_and_objects/concepts/README.md` 읽기
- [ ] **Day 2** (2h) — Ch11 예제: 자동차 클래스
  - [ ] `CPP_Language/ch11_classes_and_objects/examples/class_basic.cpp` 실행
  - [ ] 자기만의 클래스 하나 만들어본다
- [ ] **Day 3** (2h) — Ch11 예제: 생성자 + 연산자 오버로딩
  - [ ] `CPP_Language/ch11_classes_and_objects/examples/constructor.cpp` 실행
  - [ ] `CPP_Language/ch11_classes_and_objects/examples/operator_overload.cpp` 실행
- [ ] **Day 4** (2h) — Ch11 연습문제
  - [ ] `CPP_Language/ch11_classes_and_objects/exercises/README.md` 문제 풀기
- [ ] **Day 5** (2h) — Ch12 상속 시작
  - [ ] `CPP_Language/ch12_inheritance/concepts/README.md` 읽기
  - [ ] `CPP_Language/ch12_inheritance/examples/inheritance_basic.cpp` 실행

---

### 9주차: 상속과 다형성

> **목표**: virtual의 의미, 부모 포인터로 자식 객체 다루기 이해

- [ ] **Day 1** (2h) — Ch12 마무리
  - [ ] `CPP_Language/ch12_inheritance/examples/constructor_order.cpp` 실행
  - [ ] `CPP_Language/ch12_inheritance/exercises/README.md` 문제 풀기
- [ ] **Day 2** (2h) — Ch13 개념 정독
  - [ ] `CPP_Language/ch13_polymorphism/concepts/README.md` 읽기
- [ ] **Day 3** (2h) — Ch13 예제: 가상 함수
  - [ ] `CPP_Language/ch13_polymorphism/examples/virtual_function.cpp` 실행
  - [ ] virtual 있을 때 / 없을 때 차이 직접 실험
- [ ] **Day 4** (2h) — Ch13 예제: 추상 클래스 + 연습문제
  - [ ] `CPP_Language/ch13_polymorphism/examples/abstract_class.cpp` 실행
  - [ ] `CPP_Language/ch13_polymorphism/exercises/README.md` 문제 풀기
- [ ] **Day 5** (2h) — OOP 종합 복습
  - [ ] 상속 + 다형성 관계 자기만의 예제로 정리
  - [ ] 클래스 → 상속 → virtual → 추상클래스 흐름 노트 정리

---

### 10주차: 템플릿과 STL

> **목표**: 템플릿으로 제네릭 코드 작성, STL 컨테이너 자유롭게 사용

- [ ] **Day 1** (2h) — Ch14 개념 + 함수 템플릿
  - [ ] `CPP_Language/ch14_templates/concepts/README.md` 읽기
  - [ ] `CPP_Language/ch14_templates/examples/function_template.cpp` 실행
- [ ] **Day 2** (2h) — Ch14 클래스 템플릿 + 연습문제
  - [ ] `CPP_Language/ch14_templates/examples/class_template.cpp` 실행 (Stack 구현)
  - [ ] `CPP_Language/ch14_templates/exercises/README.md` 문제 풀기
- [ ] **Day 3** (2h) — Ch15 STL 개념 + vector
  - [ ] `CPP_Language/ch15_stl/concepts/README.md` 읽기
  - [ ] `CPP_Language/ch15_stl/examples/vector_demo.cpp` 실행
- [ ] **Day 4** (2h) — Ch15 map + 알고리즘
  - [ ] `CPP_Language/ch15_stl/examples/map_demo.cpp` 실행
  - [ ] `CPP_Language/ch15_stl/examples/algorithm_demo.cpp` 실행
- [ ] **Day 5** (2h) — Ch15 연습문제 + STL 자유 연습
  - [ ] `CPP_Language/ch15_stl/exercises/README.md` 문제 풀기
  - [ ] 자유 주제로 STL 활용 프로그램 하나 만들어본다

---

## Part 4: C++ 프로젝트 (11주차)

### 11주차: 프로젝트 실전

> **핵심**: OOP로 설계하는 감각을 기르는 주간. 클래스 분리에 집중!

- [ ] **Day 1** (2h) — Project 4: 은행 시스템 설계
  - [ ] `CPP_Language/projects/project04_bank_system/README.md` 읽기
  - [ ] 클래스 구조 설계 (종이에 UML 간단히 그려본다)
- [ ] **Day 2** (2h) — Project 4: Account 클래스 구현
  - [ ] Account 클래스 직접 구현
  - [ ] `CPP_Language/projects/project04_bank_system/account.h` 모범답안 비교
- [ ] **Day 3** (2h) — Project 4: Bank 클래스 + 완성
  - [ ] Bank 클래스 + main 구현
  - [ ] 모범답안(`bank.h`, `bank.cpp`, `main.cpp`) 비교
- [ ] **Day 4** (2h) — Project 5: TODO 앱 설계 + 구현 시작
  - [ ] `CPP_Language/projects/project05_todo_app/README.md` 읽기
  - [ ] Todo 클래스 + TodoManager 설계 및 구현 시작
- [ ] **Day 5** (2h) — Project 5: TODO 앱 완성
  - [ ] TodoManager 완성 + 파일 저장 기능
  - [ ] 모범답안(`todo.h`, `todo_manager.h`, `todo_manager.cpp`, `main.cpp`) 비교

---

## Part 5: 종합 복습 & 심화 (12~13주)

### 12주차: 취약 부분 보강

- [ ] **Day 1** (2h) — C 포인터 복습
  - [ ] Ch07 개념 다시 읽기
  - [ ] Ch07 연습문제 처음부터 다시 풀기
- [ ] **Day 2** (2h) — C 구조체 + 포인터 + 동적할당 조합
  - [ ] 구조체 배열을 동적으로 할당하고 관리하는 프로그램 작성
- [ ] **Day 3** (2h) — C++ 클래스 설계 연습
  - [ ] 새로운 클래스 2~3개 직접 설계하고 구현
- [ ] **Day 4** (2h) — C++ 상속/다형성 복습
  - [ ] Ch12, Ch13 연습문제 다시 풀기
- [ ] **Day 5** (2h) — STL 활용 심화
  - [ ] Ch15 연습문제 다시 풀기 + 새로운 문제 도전

### 13주차: 종합 프로젝트 도전

- [ ] **Day 1** (2h) — C 자유 프로젝트 설계
  - [ ] 주제 선정 (예: 주소록, 일기장, 가계부)
  - [ ] 구조 설계 + 구현 시작
- [ ] **Day 2** (2h) — C 자유 프로젝트 완성
  - [ ] 구현 완성 + 테스트
- [ ] **Day 3** (2h) — C++ 자유 프로젝트 설계
  - [ ] 주제 선정 (예: 도서관 시스템, 게임, 채팅)
  - [ ] 클래스 설계 (UML)
- [ ] **Day 4** (2h) — C++ 자유 프로젝트 구현
  - [ ] 핵심 기능 구현
- [ ] **Day 5** (2h) — C++ 자유 프로젝트 완성 + 회고
  - [ ] 구현 완성 + 테스트
  - [ ] 13주 학습 회고 작성

---

## 학습 시간 요약

| 구분 | 주차 | 일수 | 총 시간 | 완료 |
|------|------|------|---------|------|
| C언어 기초 | 1~5주 | 26일 | **52시간** | [ ] |
| C언어 프로젝트 | 6주 | 7일 | **14시간** | [ ] |
| C++ 기초+OOP | 7~10주 | 20일 | **40시간** | [ ] |
| C++ 프로젝트 | 11주 | 5일 | **10시간** | [ ] |
| 종합 복습 | 12~13주 | 10일 | **20시간** | [ ] |
| **합계** | **13주** | **68일** | **136시간** | |

---

## 챕터별 난이도 & 소요 시간

### C언어
- [ ] Ch01 소개 — ★☆☆☆☆ — 2시간 — 가볍게 시작
- [ ] Ch02 변수/자료형 — ★★☆☆☆ — 4시간 — 서식 지정자 암기
- [ ] Ch03 연산자 — ★★☆☆☆ — 4시간 — 비트 연산 어려울 수 있음
- [ ] Ch04 제어문 — ★★★☆☆ — 10시간 — 중첩 반복 충분히 연습
- [ ] Ch05 함수 — ★★★☆☆ — 6시간 — 재귀 이해가 핵심
- [ ] Ch06 배열 — ★★☆☆☆ — 4시간 — 인덱스 실수 주의
- [ ] Ch07 포인터 — ★★★★★ — 10시간 — **가장 어려움! 충분한 시간 투자**
- [ ] Ch08 문자열 — ★★★☆☆ — 4시간 — '\0' 개념이 핵심
- [ ] Ch09 구조체 — ★★★☆☆ — 4시간 — 포인터와 조합이 중요
- [ ] Ch10 파일 I/O — ★★☆☆☆ — 4시간 — 실습 위주

### C++
- [ ] Ch01~Ch10 기초 — ★★☆☆☆ — 10시간 — C를 알면 빠름
- [ ] Ch11 클래스 — ★★★★☆ — 8시간 — OOP 첫 관문
- [ ] Ch12 상속 — ★★★☆☆ — 6시간 — 개념 자체는 직관적
- [ ] Ch13 다형성 — ★★★★☆ — 8시간 — virtual 이해가 핵심
- [ ] Ch14 템플릿 — ★★★☆☆ — 4시간 — 문법만 익히면 OK
- [ ] Ch15 STL — ★★★☆☆ — 4시간 — 많이 사용해야 익숙해진다

---

## 학습 팁

### 효과적인 2시간 활용법
```
처음 20분: 개념(README) 읽기
다음 40분: 예제 코드를 직접 타이핑하며 실행
다음 40분: 연습문제 풀기
마지막 20분: 오늘 배운 핵심 정리 (노트 한 줄)
```

### 절대 하지 말아야 할 것
- [ ] 코드를 복사-붙여넣기만 하고 넘어가기 (하지 말 것!)
- [ ] 포인터 챕터를 대충 보고 넘어가기 (하지 말 것!)
- [ ] 에러가 나면 바로 답을 보기 (최소 30분은 고민!)

### 꼭 해야 할 것
- [ ] 예제 코드를 변형해본다 (숫자 바꾸기, 조건 추가하기)
- [ ] 에러 메시지 읽는 습관 기르기
- [ ] 포인터는 항상 종이에 메모리 그림 그리며 이해하기
- [ ] 프로젝트는 README만 보고 먼저 도전 → 막히면 모범답안 참고

---

> 3개월 후에는 C/C++로 원하는 프로그램을 만들 수 있게 된다. 화이팅!
