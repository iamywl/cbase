# Chapter 14: 템플릿 (Templates)

## 14.1 왜 템플릿이 필요한가?

### 문제 상황

타입만 다르고 로직이 같은 함수를 여러 개 만들어야 할 때:

```cpp
// int용 최댓값
int maxInt(int a, int b) { return (a > b) ? a : b; }

// double용 최댓값
double maxDouble(double a, double b) { return (a > b) ? a : b; }

// string용 최댓값
string maxString(string a, string b) { return (a > b) ? a : b; }

// 새로운 타입이 추가될 때마다 함수를 또 만들어야 함...
```

### 해결: 템플릿

```cpp
// 하나의 템플릿으로 모든 타입에 대응!
template<typename T>
T maxValue(T a, T b) {
    return (a > b) ? a : b;
}

maxValue(3, 7);           // int 버전 자동 생성
maxValue(3.14, 2.72);     // double 버전 자동 생성
maxValue("abc"s, "xyz"s); // string 버전 자동 생성
```

> 템플릿 = **타입을 매개변수로 받는 코드 틀**

---

## 14.2 함수 템플릿

### 기본 문법

```cpp
template<typename T>    // T는 타입 매개변수 (이름은 자유)
T add(T a, T b) {
    return a + b;
}

// 사용
add(3, 5);          // T = int, 결과: 8
add(1.5, 2.3);      // T = double, 결과: 3.8
```

### 여러 타입 매개변수

```cpp
template<typename T, typename U>
void printPair(T first, U second) {
    cout << "(" << first << ", " << second << ")" << endl;
}

printPair(1, "hello");      // T = int, U = const char*
printPair(3.14, 42);        // T = double, U = int
```

### 명시적 타입 지정

```cpp
template<typename T>
T convert(double value) {
    return static_cast<T>(value);
}

int n = convert<int>(3.14);        // T를 명시적으로 지정
long l = convert<long>(3.14);
```

### 템플릿 특수화

특정 타입에 대해 **다른 동작**을 정의할 수 있다.

```cpp
// 일반 버전
template<typename T>
void print(T value) {
    cout << value << endl;
}

// bool에 대한 특수화
template<>
void print<bool>(bool value) {
    cout << (value ? "참" : "거짓") << endl;
}

print(42);       // "42"
print(true);     // "참" (특수화 버전 사용)
```

---

## 14.3 클래스 템플릿

### 기본 문법

```cpp
template<typename T>
class Box {
private:
    T content;    // T 타입의 데이터를 저장

public:
    Box(T content) : content(content) {}

    T getContent() const { return content; }

    void setContent(T newContent) {
        content = newContent;
    }
};

// 사용 (클래스 템플릿은 타입을 명시해야 함)
Box<int> intBox(42);
Box<string> strBox("안녕하세요");
Box<double> dblBox(3.14);

cout << intBox.getContent();    // 42
cout << strBox.getContent();    // 안녕하세요
```

### 여러 타입 매개변수

```cpp
template<typename K, typename V>
class Pair {
private:
    K key;
    V value;

public:
    Pair(K key, V value) : key(key), value(value) {}

    K getKey() const { return key; }
    V getValue() const { return value; }
};

Pair<string, int> grade("김철수", 95);
Pair<int, string> lookup(1, "첫 번째");
```

### 비타입 템플릿 매개변수

타입뿐 아니라 **값**도 매개변수로 받을 수 있다.

```cpp
template<typename T, int SIZE>    // SIZE는 컴파일 타임 상수
class FixedArray {
private:
    T data[SIZE];

public:
    T& operator[](int index) {
        return data[index];
    }

    int getSize() const { return SIZE; }
};

FixedArray<int, 5> arr;     // int 5개짜리 배열
FixedArray<double, 10> darr; // double 10개짜리 배열
```

### 클래스 템플릿의 멤버 함수를 외부에서 정의

```cpp
template<typename T>
class Stack {
private:
    vector<T> data;

public:
    void push(const T& value);   // 선언만
    T pop();                      // 선언만
    bool isEmpty() const;
};

// 외부 정의: template<typename T>를 다시 써야 함
template<typename T>
void Stack<T>::push(const T& value) {
    data.push_back(value);
}

template<typename T>
T Stack<T>::pop() {
    T top = data.back();
    data.pop_back();
    return top;
}

template<typename T>
bool Stack<T>::isEmpty() const {
    return data.empty();
}
```

---

## 14.4 auto와 템플릿 (C++17)

### CTAD (Class Template Argument Deduction)

C++17부터 클래스 템플릿도 타입을 자동 추론할 수 있다.

```cpp
// C++17 이전: 타입을 명시해야 함
Pair<int, double> p1(1, 3.14);

// C++17: 자동 추론 가능
Pair p2(1, 3.14);    // Pair<int, double>로 추론
```

### auto 반환 타입

```cpp
template<typename T, typename U>
auto add(T a, U b) {
    return a + b;     // 반환 타입 자동 추론
}

auto result = add(3, 4.5);  // double로 추론
```

---

## 핵심 정리

| 개념 | 설명 |
|------|------|
| 함수 템플릿 | 타입에 독립적인 함수 정의 |
| 클래스 템플릿 | 타입에 독립적인 클래스 정의 |
| typename T | 타입 매개변수 선언 |
| 템플릿 특수화 | 특정 타입에 대한 별도 구현 |
| 비타입 매개변수 | 값을 컴파일 타임 매개변수로 사용 |
| CTAD | C++17 클래스 템플릿 타입 자동 추론 |

### 템플릿 사용 시 주의사항

1. **컴파일 시간 증가**: 템플릿은 사용된 타입마다 코드가 생성됨
2. **오류 메시지가 복잡**: 템플릿 관련 컴파일 오류는 읽기 어려울 수 있음
3. **헤더에 구현**: 템플릿 코드는 보통 헤더 파일에 구현을 포함해야 함
4. **타입 요구사항**: `T`가 특정 연산을 지원해야 함 (예: `+` 연산자)
