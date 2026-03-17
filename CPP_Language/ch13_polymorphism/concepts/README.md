# Chapter 13: 다형성 (Polymorphism)

## 13.1 다형성이란?

다형성은 **같은 인터페이스로 다른 동작을 수행**하는 것이다.

```
"말해봐!" 라고 하면:
  개 → "멍멍!"
  고양이 → "야옹~"
  오리 → "꽥꽥!"

같은 명령(speak), 다른 결과 → 이것이 다형성!
```

### 왜 다형성이 필요한가?

다형성이 없다면:
```cpp
// 동물 종류마다 별도 함수가 필요
void makeDogSpeak(Dog& d) { d.bark(); }
void makeCatSpeak(Cat& c) { c.meow(); }
void makeDuckSpeak(Duck& d) { d.quack(); }
// 동물이 추가될 때마다 함수를 계속 만들어야 함...
```

다형성을 사용하면:
```cpp
// 하나의 함수로 모든 동물 처리!
void makeSpeak(Animal& a) { a.speak(); }
// 어떤 동물이든 전달 가능, 각자의 방식으로 말함
```

---

## 13.2 가상 함수 (virtual)

`virtual` 키워드를 사용하면 **실행 시간에 실제 객체 타입에 맞는 함수가 호출**된다.

### virtual 없이 (정적 바인딩)

```cpp
class Animal {
public:
    void speak() { cout << "..." << endl; }
};

class Dog : public Animal {
public:
    void speak() { cout << "멍멍!" << endl; }
};

Animal* ptr = new Dog();
ptr->speak();  // "..." 출력 (Animal::speak 호출!)
               // 포인터 타입(Animal)을 따라감
```

### virtual 사용 (동적 바인딩)

```cpp
class Animal {
public:
    virtual void speak() { cout << "..." << endl; }
    //  ↑ virtual 추가!
};

class Dog : public Animal {
public:
    void speak() override { cout << "멍멍!" << endl; }
};

Animal* ptr = new Dog();
ptr->speak();  // "멍멍!" 출력 (Dog::speak 호출!)
               // 실제 객체 타입(Dog)을 따라감
```

### 핵심 규칙

```
virtual이 있으면 → 실제 객체의 함수 호출 (동적 바인딩)
virtual이 없으면 → 포인터/참조 타입의 함수 호출 (정적 바인딩)
```

---

## 13.3 순수 가상 함수와 추상 클래스

### 순수 가상 함수

구현 없이 **"자식이 반드시 구현해야 한다"** 고 선언만 하는 함수이다.

```cpp
class Shape {
public:
    // 순수 가상 함수: = 0 으로 표시
    virtual double getArea() const = 0;
    virtual double getPerimeter() const = 0;
    virtual void draw() const = 0;
};
```

### 추상 클래스

순수 가상 함수가 **하나라도 있으면** 추상 클래스가 된다.

```cpp
Shape s;           // 오류! 추상 클래스는 객체 생성 불가
Shape* ptr;        // OK! 포인터는 가능
Shape& ref = ...;  // OK! 참조도 가능
```

### 추상 클래스를 상속받은 클래스

```cpp
class Circle : public Shape {
    double radius;
public:
    Circle(double r) : radius(r) {}

    // 모든 순수 가상 함수를 구현해야 함!
    double getArea() const override {
        return 3.14159 * radius * radius;
    }
    double getPerimeter() const override {
        return 2 * 3.14159 * radius;
    }
    void draw() const override {
        cout << "원을 그립니다 (반지름: " << radius << ")" << endl;
    }
};

Circle c(5.0);      // OK! 모든 순수 가상 함수를 구현했으므로
Shape* ptr = &c;    // 부모 포인터로 가리킬 수 있음
ptr->draw();        // "원을 그립니다 (반지름: 5)"
```

### 추상 클래스의 역할

추상 클래스는 **인터페이스(계약)** 역할을 한다:
- "이 클래스를 상속받으려면 반드시 이 함수들을 구현해야 한다"
- 공통 인터페이스를 강제하여 일관성을 보장한다
- Java의 `interface`와 유사한 개념이다

---

## 13.4 동적 바인딩 (Dynamic Binding)

### 바인딩이란?

함수 호출과 실제 실행될 함수를 **연결(binding)** 하는 것이다.

| 구분 | 정적 바인딩 | 동적 바인딩 |
|------|-----------|-----------|
| 시점 | 컴파일 시간 | 실행 시간 |
| 결정 기준 | 변수의 타입 | 실제 객체의 타입 |
| 키워드 | (기본) | virtual |
| 속도 | 더 빠름 | 약간 느림 (vtable) |

### vtable (가상 함수 테이블)

컴파일러는 virtual 함수가 있는 클래스에 **vtable**이라는 함수 포인터 테이블을 만든다.

```
Animal vtable          Dog vtable
┌──────────────┐      ┌──────────────┐
│ speak → "..."│      │ speak → "멍멍"│
│ eat → ...    │      │ eat → ...    │
└──────────────┘      └──────────────┘

Animal* ptr = new Dog();
ptr->speak();  → vtable에서 Dog::speak을 찾아 호출
```

### 가상 소멸자 (매우 중요!)

부모 포인터로 자식 객체를 `delete`할 때, 소멸자가 `virtual`이 아니면 **자식 소멸자가 호출되지 않는다!**

```cpp
class Base {
public:
    virtual ~Base() {   // 반드시 virtual!
        cout << "Base 소멸" << endl;
    }
};

class Derived : public Base {
    int* data;
public:
    Derived() : data(new int[100]) {}
    ~Derived() {
        delete[] data;  // virtual이 아니면 이 코드가 실행 안 됨!
        cout << "Derived 소멸" << endl;
    }
};

Base* ptr = new Derived();
delete ptr;  // virtual ~Base() 덕분에 Derived 소멸자도 호출됨
```

> **규칙: 상속될 가능성이 있는 클래스는 소멸자를 `virtual`로 선언해야 한다!**

---

## 13.5 override와 final 키워드

### override (C++11)

**"이 함수는 부모의 가상 함수를 재정의한 것이다"** 라고 명시한다.

```cpp
class Animal {
public:
    virtual void speak() const { }
};

class Dog : public Animal {
public:
    // override: 부모에 speak()가 없으면 컴파일 오류!
    void speak() const override {
        cout << "멍멍!" << endl;
    }

    // 실수 방지: const를 빠뜨리면?
    // void speak() override { }  // 오류! 부모의 speak()는 const
};
```

`override`의 장점:
- 오타나 함수 시그니처 불일치를 **컴파일 타임에** 잡아줌
- 코드 가독성 향상 (의도가 명확)

### final (C++11)

**더 이상 재정의하거나 상속할 수 없게** 한다.

```cpp
// 클래스에 final: 상속 금지
class String final {
    // ...
};
// class MyString : public String { };  // 오류! final 클래스

// 함수에 final: 재정의 금지
class Animal {
public:
    virtual void eat() final {
        // 모든 동물의 먹기 동작은 동일하게 유지
    }
};

class Dog : public Animal {
    // void eat() override { }  // 오류! final 함수
};
```

---

## 13.6 다형성 활용 패턴

### 부모 포인터 배열로 다양한 객체 관리

```cpp
vector<Animal*> zoo;
zoo.push_back(new Dog("바둑이"));
zoo.push_back(new Cat("나비"));
zoo.push_back(new Duck("도널드"));

// 모든 동물에게 같은 명령, 각자 다르게 반응
for (auto* animal : zoo) {
    animal->speak();  // 다형성!
}

// 메모리 해제
for (auto* animal : zoo) {
    delete animal;
}
```

### 스마트 포인터와 함께 사용 (권장)

```cpp
#include <memory>

vector<unique_ptr<Animal>> zoo;
zoo.push_back(make_unique<Dog>("바둑이"));
zoo.push_back(make_unique<Cat>("나비"));

for (auto& animal : zoo) {
    animal->speak();
}
// 자동으로 메모리 해제!
```

---

## 핵심 정리

| 개념 | 설명 |
|------|------|
| 다형성 | 같은 인터페이스, 다른 동작 |
| virtual | 동적 바인딩을 활성화하는 키워드 |
| 순수 가상 함수 | `= 0`, 자식이 반드시 구현해야 함 |
| 추상 클래스 | 순수 가상 함수가 있는 클래스, 객체 생성 불가 |
| 동적 바인딩 | 실행 시간에 실제 객체 타입의 함수 호출 |
| override | 재정의임을 명시 (컴파일 시 검증) |
| final | 재정의/상속 금지 |
| 가상 소멸자 | 상속될 클래스의 소멸자는 반드시 virtual |
