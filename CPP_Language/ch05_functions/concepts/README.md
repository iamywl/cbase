# 제5장: 함수

## 5.1 함수 오버로딩 (Function Overloading)

C++에서는 **같은 이름의 함수를 여러 개 정의**할 수 있다. 이를 **함수 오버로딩**이라 한다.
단, 매개변수의 **개수** 또는 **자료형**이 달라야 한다. (반환형만 다른 것은 불가)

```cpp
// 같은 이름 print, 매개변수 타입이 다름
void print(int x) {
    cout << "정수: " << x << endl;
}

void print(double x) {
    cout << "실수: " << x << endl;
}

void print(string x) {
    cout << "문자열: " << x << endl;
}

int main() {
    print(42);          // print(int) 호출
    print(3.14);        // print(double) 호출
    print("Hello");     // print(string) 호출
    return 0;
}
```

### 오버로딩 규칙

- 매개변수의 **개수**가 다르면 오버로딩 가능
- 매개변수의 **자료형**이 다르면 오버로딩 가능
- **반환형만 다른 경우는 오버로딩 불가** (컴파일 오류)

```cpp
int add(int a, int b) { return a + b; }
double add(double a, double b) { return a + b; }
int add(int a, int b, int c) { return a + b + c; }

// double add(int a, int b) { ... }  // 오류! 반환형만 다름
```

---

## 5.2 기본 매개변수 (Default Parameter)

함수의 매개변수에 **기본값**을 지정할 수 있다. 호출 시 해당 인자를 생략하면 기본값이 사용된다.

```cpp
void greet(string name, string greeting = "안녕하세요") {
    cout << greeting << ", " << name << "님!" << endl;
}

int main() {
    greet("홍길동");              // "안녕하세요, 홍길동님!"
    greet("김철수", "반갑습니다");  // "반갑습니다, 김철수님!"
    return 0;
}
```

### 기본 매개변수 규칙

1. **오른쪽부터 연속적으로 지정**해야 한다.
2. 중간 매개변수만 기본값을 가질 수 없다.

```cpp
// 올바른 예
void func(int a, int b = 10, int c = 20);

// 잘못된 예 (중간 매개변수만 기본값)
// void func(int a, int b = 10, int c);  // 오류!
```

---

## 5.3 참조에 의한 전달 (Call by Reference)

C에서는 포인터를 사용하여 call by address를 구현했지만, C++에서는 **참조(&)**를 사용하여 더 간결하게 구현할 수 있다.

### 세 가지 전달 방식 비교

```cpp
// 1. 값에 의한 전달 (Call by Value)
//    - 값이 복사됨, 원본 변경 불가
void byValue(int x) {
    x = 100;  // 복사본만 변경
}

// 2. 주소에 의한 전달 (Call by Address, C 스타일)
//    - 포인터 사용, 원본 변경 가능
void byAddress(int* p) {
    *p = 100;  // 원본 변경
}

// 3. 참조에 의한 전달 (Call by Reference, C++ 스타일)
//    - 참조 사용, 원본 변경 가능
void byReference(int& ref) {
    ref = 100;  // 원본 변경
}

int main() {
    int a = 0, b = 0, c = 0;

    byValue(a);        // a는 여전히 0
    byAddress(&b);     // b는 100으로 변경
    byReference(c);    // c는 100으로 변경

    return 0;
}
```

### const 참조 매개변수

원본을 변경하지 않으면서 불필요한 복사를 피하고 싶을 때 사용한다.
특히 `string`이나 `vector` 같은 큰 객체를 전달할 때 유용하다.

```cpp
// 복사 발생 (비효율적)
void printName(string name) {
    cout << name << endl;
}

// 복사 없음, 읽기 전용 (효율적, 권장)
void printName(const string& name) {
    cout << name << endl;
}
```

---

## 5.4 inline 함수

함수 호출의 오버헤드를 줄이기 위해 **함수 본문을 호출 지점에 직접 삽입**하도록 컴파일러에게 요청하는 키워드이다.

```cpp
inline int square(int x) {
    return x * x;
}

int main() {
    int result = square(5);  // 컴파일러가 내부적으로 5*5로 대체 가능
    cout << result << endl;
    return 0;
}
```

### inline 함수의 특징

- **짧고 자주 호출되는 함수**에 적합
- 컴파일러에 대한 **힌트**일 뿐, 강제가 아님 (컴파일러가 무시할 수 있음)
- C의 매크로(`#define`)보다 **타입 안전**하고 **디버깅이 용이**
- 함수 본문이 길면 오히려 코드 크기가 증가할 수 있음

### 매크로 vs inline 함수

```cpp
// C 매크로 (문제 가능)
#define SQUARE(x) ((x) * (x))
// SQUARE(i++) → ((i++) * (i++))  // 부작용 발생!

// C++ inline (안전)
inline int square(int x) {
    return x * x;
}
// square(i++) → i++이 한 번만 평가됨
```
