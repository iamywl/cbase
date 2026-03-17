# Chapter 11: 클래스와 객체

## 11.1 클래스란?

클래스는 **객체를 만들기 위한 설계도(blueprint)** 이다.

자동차를 예로 들어보자:
- **클래스** = 자동차 설계도 (어떤 부품이 있고, 어떤 기능이 있는지 정의)
- **객체** = 설계도로 실제로 만든 자동차 (실체)

```
설계도(클래스)          실체(객체)
┌─────────────┐        ┌─────────────┐
│  자동차      │        │  내 자동차    │
│  - 색상      │ ──→    │  - 빨간색     │
│  - 속도      │        │  - 60km/h    │
│  - 가속()    │        │  - 가속()     │
│  - 정지()    │        │  - 정지()     │
└─────────────┘        └─────────────┘
```

### 클래스 기본 문법

```cpp
class 클래스이름 {
    // 멤버 변수 (데이터)
    // 멤버 함수 (동작)
};  // ← 세미콜론 필수!
```

```cpp
class Car {
private:
    string color;   // 멤버 변수 (속성)
    int speed;

public:
    void accelerate() {  // 멤버 함수 (동작)
        speed += 10;
    }
};

int main() {
    Car myCar;       // 객체 생성
    myCar.accelerate();  // 멤버 함수 호출
}
```

---

## 11.2 접근 지정자 (Access Specifiers)

클래스 멤버에 대한 접근 권한을 제어한다.

| 접근 지정자 | 클래스 내부 | 파생 클래스 | 외부 |
|------------|:----------:|:----------:|:----:|
| `public`   | O | O | O |
| `protected`| O | O | X |
| `private`  | O | X | X |

### 캡슐화 (Encapsulation)

**캡슐화**란 데이터를 `private`으로 숨기고, `public` 함수를 통해서만 접근하게 하는 것이다.

```cpp
class BankAccount {
private:
    int balance;  // 외부에서 직접 접근 불가

public:
    // getter: 값을 읽는 함수
    int getBalance() const {
        return balance;
    }

    // setter: 값을 설정하는 함수 (유효성 검사 가능)
    void deposit(int amount) {
        if (amount > 0) {       // 음수 입금 방지
            balance += amount;
        }
    }
};
```

왜 캡슐화가 중요한가?
- 데이터를 보호할 수 있다 (잔액을 음수로 바꾸는 것 방지)
- 내부 구현을 바꿔도 외부 코드에 영향이 없다
- 디버깅이 쉬워진다 (데이터 변경 지점이 명확)

---

## 11.3 생성자와 소멸자

### 생성자 (Constructor)

객체가 **생성될 때 자동으로 호출**되는 특수 함수이다.

```cpp
class Student {
private:
    string name;
    int age;

public:
    // 기본 생성자 (매개변수 없음)
    Student() {
        name = "이름없음";
        age = 0;
    }

    // 매개변수가 있는 생성자
    Student(string n, int a) {
        name = n;
        age = a;
    }

    // 초기화 리스트 (권장 방식)
    Student(string n, int a) : name(n), age(a) {
        // 초기화 리스트가 더 효율적이다
    }
};
```

### 소멸자 (Destructor)

객체가 **소멸될 때 자동으로 호출**되는 특수 함수이다. 이름 앞에 `~`를 붙인다.

```cpp
class FileHandler {
private:
    FILE* file;

public:
    FileHandler(const char* filename) {
        file = fopen(filename, "r");  // 파일 열기
    }

    ~FileHandler() {
        if (file) fclose(file);  // 파일 닫기 (정리 작업)
    }
};
```

### 생성자/소멸자 호출 시점

```
{
    Student s1("김철수", 20);  // ← 생성자 호출
    Student s2("이영희", 21);  // ← 생성자 호출
    // ...
}  // ← s2 소멸자 호출, s1 소멸자 호출 (역순!)
```

---

## 11.4 this 포인터

`this`는 **현재 객체 자신을 가리키는 포인터**이다.

```cpp
class Point {
private:
    int x, y;

public:
    // 매개변수 이름과 멤버 변수 이름이 같을 때 구분
    Point(int x, int y) {
        this->x = x;  // this->x는 멤버 변수, x는 매개변수
        this->y = y;
    }

    // 메서드 체이닝을 위해 자기 자신 반환
    Point& setX(int x) {
        this->x = x;
        return *this;  // 자기 자신 반환
    }

    Point& setY(int y) {
        this->y = y;
        return *this;
    }
};

// 메서드 체이닝 사용
Point p(0, 0);
p.setX(3).setY(4);  // 연속 호출 가능!
```

---

## 11.5 멤버 함수와 멤버 변수

### 클래스 내부 정의 vs 외부 정의

```cpp
class Rectangle {
private:
    double width, height;

public:
    // 클래스 내부에서 정의 (인라인 함수가 됨)
    double getWidth() const { return width; }

    // 클래스 내부에서는 선언만
    double getArea() const;
};

// 클래스 외부에서 정의 (범위 연산자 :: 사용)
double Rectangle::getArea() const {
    return width * height;
}
```

### const 멤버 함수

`const` 멤버 함수는 멤버 변수를 **변경하지 않겠다**는 약속이다.

```cpp
class Circle {
    double radius;
public:
    // const 함수: radius를 변경하지 않음
    double getArea() const {
        return 3.14159 * radius * radius;
    }

    // 일반 함수: radius를 변경할 수 있음
    void setRadius(double r) {
        radius = r;
    }
};
```

---

## 11.6 정적 멤버 (static)

### 정적 멤버 변수

모든 객체가 **공유하는 변수**이다. 클래스에 딱 하나만 존재한다.

```cpp
class Student {
private:
    string name;
    static int totalCount;  // 모든 Student 객체가 공유

public:
    Student(string n) : name(n) {
        totalCount++;  // 학생이 생성될 때마다 증가
    }

    ~Student() {
        totalCount--;
    }

    static int getTotalCount() {  // 정적 멤버 함수
        return totalCount;
    }
};

// 정적 멤버 변수는 반드시 클래스 밖에서 초기화
int Student::totalCount = 0;

// 사용
Student s1("김철수");
Student s2("이영희");
cout << Student::getTotalCount();  // 2 (클래스 이름으로 호출)
```

### 정적 멤버 함수

- 객체 없이 `클래스이름::함수이름()`으로 호출 가능
- `this` 포인터가 없음 (특정 객체에 속하지 않으므로)
- 정적 멤버 변수만 접근 가능

---

## 11.7 연산자 오버로딩 기초

C++에서는 클래스에 대해 `+`, `-`, `==` 같은 **연산자의 동작을 직접 정의**할 수 있다.

```cpp
class Fraction {
    int num, den;  // 분자, 분모

public:
    Fraction(int n, int d) : num(n), den(d) {}

    // + 연산자 오버로딩
    Fraction operator+(const Fraction& other) const {
        return Fraction(
            num * other.den + other.num * den,
            den * other.den
        );
    }

    // == 연산자 오버로딩
    bool operator==(const Fraction& other) const {
        return num * other.den == other.num * den;
    }
};

// 사용
Fraction a(1, 2);  // 1/2
Fraction b(1, 3);  // 1/3
Fraction c = a + b; // 5/6 (자연스러운 문법!)
```

### 오버로딩 가능한 연산자 (자주 쓰는 것)

| 연산자 | 설명 | 예시 |
|--------|------|------|
| `+`, `-`, `*`, `/` | 산술 연산 | `a + b` |
| `==`, `!=`, `<`, `>` | 비교 연산 | `a == b` |
| `<<`, `>>` | 스트림 입출력 | `cout << a` |
| `[]` | 인덱싱 | `a[0]` |
| `()` | 함수 호출 | `a()` |

---

## 핵심 정리

| 개념 | 한마디 요약 |
|------|------------|
| 클래스 | 객체의 설계도 |
| 객체 | 클래스로 만든 실체 |
| 캡슐화 | private으로 데이터 보호 |
| 생성자 | 객체 생성 시 자동 호출 |
| 소멸자 | 객체 소멸 시 자동 호출 |
| this | 자기 자신을 가리키는 포인터 |
| static | 모든 객체가 공유하는 멤버 |
| 연산자 오버로딩 | 연산자의 동작을 직접 정의 |
