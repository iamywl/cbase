# 제2장: 변수와 자료형

## 2.1 C++의 자료형

C++은 C의 모든 기본 자료형을 포함하며, 추가적인 자료형을 제공한다.

### C와 공통인 자료형

| 자료형 | 크기 (일반적) | 범위 | 설명 |
|--------|--------------|------|------|
| `char` | 1바이트 | -128 ~ 127 | 문자 하나 |
| `short` | 2바이트 | -32,768 ~ 32,767 | 짧은 정수 |
| `int` | 4바이트 | 약 -21억 ~ 21억 | 정수 |
| `long` | 4~8바이트 | 플랫폼에 따라 다름 | 긴 정수 |
| `long long` | 8바이트 | 약 -9.2 x 10^18 ~ 9.2 x 10^18 | 매우 긴 정수 |
| `float` | 4바이트 | 약 7자리 유효숫자 | 단정밀도 실수 |
| `double` | 8바이트 | 약 15자리 유효숫자 | 배정밀도 실수 |

### C++에서 추가/강화된 자료형

#### bool
참(`true`) 또는 거짓(`false`)을 나타내는 자료형이다. C에서는 C99부터 `_Bool`이 있었지만, C++에서는 처음부터 기본 키워드이다.

```cpp
bool isStudent = true;
bool isPassed = false;

if (isStudent) {
    cout << "학생입니다." << endl;
}
```

#### std::string
`<string>` 헤더에 정의된 문자열 클래스이다. C의 `char[]`보다 훨씬 편리하고 안전하다.

```cpp
#include <string>

string name = "홍길동";          // 문자열 선언 및 초기화
string greeting = "안녕하세요";
string message = name + " " + greeting;  // 문자열 결합 (+)
cout << message.length() << endl;        // 문자열 길이
```

#### auto (C++11)
컴파일러가 초기화 값으로부터 자료형을 자동 추론한다.

```cpp
auto x = 10;        // int로 추론
auto y = 3.14;      // double로 추론
auto name = "홍길동"s;  // string으로 추론 (s 리터럴, C++14)
auto flag = true;   // bool로 추론
```

> **주의**: `auto` 사용 시 반드시 초기화해야 한다. `auto x;`는 오류이다.

---

## 2.2 참조 변수 (Reference)

참조(reference)는 기존 변수의 **별명(alias)**이다. `&` 기호를 사용하여 선언한다.

```cpp
int original = 10;
int& ref = original;  // ref는 original의 참조 (별명)

ref = 20;
cout << original << endl;  // 20 출력 (original도 변경됨)
cout << ref << endl;       // 20 출력
```

### 참조의 특징

1. **선언과 동시에 초기화해야 한다**: `int& ref;` (X)
2. **한 번 바인딩되면 다른 변수를 참조할 수 없다**
3. **NULL이 될 수 없다** (포인터와의 차이점)
4. **참조 자체의 주소는 원본과 동일하다**

### 포인터 vs 참조

| 특징 | 포인터 (`*`) | 참조 (`&`) |
|------|-------------|-----------|
| 널(NULL) 가능 | 가능 | 불가능 |
| 재지정 가능 | 가능 | 불가능 |
| 선언 시 초기화 | 선택 | 필수 |
| 사용 문법 | `*ptr` | `ref` (그냥 사용) |
| 주 용도 | 동적 메모리, 배열 | 함수 매개변수, 별명 |

---

## 2.3 const와 constexpr

### const
변수의 값을 변경할 수 없게 만드는 키워드이다. C에서도 사용 가능하지만, C++에서 더 넓게 활용된다.

```cpp
const int MAX_SIZE = 100;    // 상수 선언
const double PI = 3.14159;

// MAX_SIZE = 200;  // 오류! const 변수는 변경 불가
```

### const 참조
참조를 통해 원본 값을 변경하지 못하게 한다. 함수 매개변수에서 자주 사용된다.

```cpp
int value = 42;
const int& cref = value;  // value를 읽을 수만 있는 참조

cout << cref << endl;  // 42 출력 (읽기 가능)
// cref = 100;         // 오류! const 참조로는 변경 불가
value = 100;           // 원본은 변경 가능
cout << cref << endl;  // 100 출력
```

### constexpr (C++11)
**컴파일 시점에 값이 결정되는 상수**를 선언한다. `const`보다 더 강한 상수 보장이다.

```cpp
constexpr int SIZE = 10;            // 컴파일 시점에 10으로 확정
constexpr double PI = 3.14159265;

// constexpr 함수: 컴파일 시점에 계산 가능
constexpr int square(int x) {
    return x * x;
}

constexpr int result = square(5);   // 컴파일 시점에 25로 계산
```

### const vs constexpr

| 특징 | `const` | `constexpr` |
|------|---------|-------------|
| 값 결정 시점 | 실행 시점도 가능 | 반드시 컴파일 시점 |
| 함수 반환값 | 불가 | 가능 (제한적) |
| 배열 크기로 사용 | 가능 (C++에서) | 가능 |

```cpp
int n;
cin >> n;
const int a = n;      // OK (실행 시점에 결정)
// constexpr int b = n;  // 오류! (컴파일 시점에 n의 값을 알 수 없음)
```
