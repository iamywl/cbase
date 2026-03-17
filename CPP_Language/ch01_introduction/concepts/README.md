# 제1장: C++ 소개

## 1.1 C++이란?

C++은 **C 언어를 기반으로 객체지향 프로그래밍(OOP)** 기능을 추가한 범용 프로그래밍 언어이다.
1979년 덴마크의 컴퓨터 과학자 **비야네 스트롭스트룹(Bjarne Stroustrup)**이 설계하였다.

### C와 C++의 주요 차이점

| 특징 | C | C++ |
|------|---|-----|
| 프로그래밍 패러다임 | 절차적 프로그래밍 | 절차적 + 객체지향 + 제네릭 |
| 표준 입출력 | `printf`, `scanf` | `cout`, `cin` (iostream) |
| 메모리 관리 | `malloc`, `free` | `new`, `delete` + 스마트 포인터 |
| 문자열 처리 | `char[]`, `char*` | `std::string` 클래스 |
| 함수 오버로딩 | 불가능 | 가능 |
| 참조(reference) | 없음 | `&`로 참조 변수 선언 가능 |
| 기본 매개변수 | 없음 | 지원 |
| 네임스페이스 | 없음 | `namespace` 지원 |
| bool 자료형 | C99부터 `_Bool` | 기본 자료형 `bool` |

### 객체지향 프로그래밍(OOP) 소개

C++은 다음과 같은 객체지향의 핵심 개념을 지원한다:

- **캡슐화(Encapsulation)**: 데이터와 함수를 하나의 단위(클래스)로 묶음
- **상속(Inheritance)**: 기존 클래스를 확장하여 새로운 클래스를 만듦
- **다형성(Polymorphism)**: 같은 이름의 함수가 다른 동작을 수행
- **추상화(Abstraction)**: 복잡한 내부 구현을 숨기고 인터페이스만 제공

> 이 교재에서는 1학기 동안 C++의 기초 문법을 다루고, 객체지향 프로그래밍은 후속 과정에서 본격적으로 학습한다.

---

## 1.2 C++의 역사와 버전

### 주요 표준 버전

| 버전 | 연도 | 주요 특징 |
|------|------|-----------|
| C++98 | 1998 | 최초의 ISO 표준, STL 도입 |
| C++03 | 2003 | C++98의 버그 수정 |
| **C++11** | 2011 | `auto`, 범위 기반 for, 람다, 스마트 포인터, `nullptr` |
| **C++14** | 2014 | C++11의 개선, 제네릭 람다 |
| **C++17** | 2017 | 구조적 바인딩, `std::optional`, `if constexpr` |
| **C++20** | 2020 | 콘셉트, 코루틴, 모듈, 범위(Ranges) |

이 교재는 **C++17** 표준을 기준으로 작성되었다.

---

## 1.3 iostream과 namespace

### iostream 헤더

C++에서는 `<iostream>` 헤더를 사용하여 표준 입출력을 수행한다.

- `std::cout` : 표준 출력 (화면에 출력)
- `std::cin` : 표준 입력 (키보드로부터 입력)
- `std::endl` : 줄바꿈 + 버퍼 비우기

```cpp
#include <iostream>

int main() {
    std::cout << "안녕하세요!" << std::endl;
    return 0;
}
```

### namespace (이름 공간)

`namespace`는 이름 충돌을 방지하기 위한 기능이다.
C++ 표준 라이브러리의 모든 요소는 `std` 네임스페이스에 속해 있다.

```cpp
// 방법 1: std:: 접두사 사용 (권장)
std::cout << "Hello" << std::endl;

// 방법 2: using 선언
using namespace std;
cout << "Hello" << endl;
```

> **참고**: `using namespace std;`는 편리하지만, 대규모 프로젝트에서는 이름 충돌의 위험이 있으므로 `std::` 접두사를 명시적으로 사용하는 것이 권장된다.

### cout과 cin

```cpp
#include <iostream>
using namespace std;

int main() {
    int age;
    cout << "나이를 입력하세요: ";  // 출력 (삽입 연산자 <<)
    cin >> age;                      // 입력 (추출 연산자 >>)
    cout << "입력한 나이: " << age << endl;
    return 0;
}
```

---

## 1.4 C++ 컴파일 (g++)

### 컴파일 과정

```
소스 코드(.cpp) → 전처리 → 컴파일 → 어셈블 → 링크 → 실행 파일
```

### g++ 사용법

```bash
# 기본 컴파일
g++ hello.cpp -o hello

# C++17 표준으로 컴파일
g++ -std=c++17 hello.cpp -o hello

# 경고 메시지 활성화 (권장)
g++ -std=c++17 -Wall -Wextra hello.cpp -o hello

# 실행
./hello
```

### 주요 컴파일 옵션

| 옵션 | 설명 |
|------|------|
| `-std=c++17` | C++17 표준 사용 |
| `-o 파일명` | 출력 파일명 지정 |
| `-Wall` | 모든 경고 메시지 출력 |
| `-Wextra` | 추가 경고 메시지 출력 |
| `-g` | 디버깅 정보 포함 |
| `-O2` | 최적화 수준 2 |
