# Chapter 12: 상속 (Inheritance)

## 12.1 상속이란?

상속은 **기존 클래스의 속성과 기능을 물려받아** 새로운 클래스를 만드는 것이다.

### 동물 비유

```
        동물 (Animal)
       ┌─────────────┐
       │ 이름         │
       │ 나이         │
       │ 먹다()       │
       │ 자다()       │
       └──────┬──────┘
              │ 상속
       ┌──────┴──────┐
       │             │
  ┌────┴────┐  ┌────┴────┐
  │  개(Dog) │  │ 고양이   │
  │         │  │  (Cat)   │
  │ 짖다()   │  │ 야옹()   │
  │ 물어오기()│  │ 할퀴기() │
  └─────────┘  └─────────┘
```

- **기본 클래스(부모)**: Animal - 공통 속성/기능 정의
- **파생 클래스(자식)**: Dog, Cat - 고유 속성/기능 추가

### 상속의 장점

1. **코드 재사용**: 공통 코드를 부모 클래스에 한 번만 작성
2. **유지보수 용이**: 공통 기능 수정 시 부모만 수정하면 됨
3. **계층 구조**: 현실 세계의 관계를 자연스럽게 표현

---

## 12.2 기본 클래스와 파생 클래스

### 상속 문법

```cpp
// 기본 클래스 (부모)
class Animal {
protected:        // 파생 클래스에서 접근 가능
    string name;
    int age;

public:
    Animal(string name, int age) : name(name), age(age) {}

    void eat() {
        cout << name << "이(가) 먹고 있습니다." << endl;
    }

    void sleep() {
        cout << name << "이(가) 자고 있습니다." << endl;
    }
};

// 파생 클래스 (자식) - : public Animal 로 상속
class Dog : public Animal {
private:
    string breed;  // 개만의 고유 속성

public:
    // 부모 생성자를 호출하여 초기화
    Dog(string name, int age, string breed)
        : Animal(name, age), breed(breed) {}

    void bark() {   // 개만의 고유 기능
        cout << name << ": 멍멍!" << endl;
    }
};
```

### 사용

```cpp
Dog myDog("바둑이", 3, "진돗개");
myDog.eat();    // 부모로부터 물려받은 기능
myDog.sleep();  // 부모로부터 물려받은 기능
myDog.bark();   // 개만의 고유 기능
```

---

## 12.3 접근 지정자와 상속

상속 방식에 따라 부모 멤버의 접근 수준이 달라진다.

### 상속 방식 3가지

```cpp
class Derived : public Base { };     // 가장 일반적
class Derived : protected Base { };  // 드물게 사용
class Derived : private Base { };    // 드물게 사용
```

| 부모 멤버 | public 상속 | protected 상속 | private 상속 |
|-----------|:-----------:|:--------------:|:------------:|
| public    | public      | protected      | private      |
| protected | protected   | protected      | private      |
| private   | 접근 불가    | 접근 불가       | 접근 불가     |

**실무에서는 거의 `public` 상속만 사용한다.**

### protected의 의미

```cpp
class Base {
private:
    int secret;      // 자식도 접근 불가
protected:
    int inherited;   // 자식은 접근 가능, 외부는 불가
public:
    int open;        // 모두 접근 가능
};

class Child : public Base {
    void test() {
        // secret = 1;    // 오류! private은 접근 불가
        inherited = 2;    // OK! protected는 자식에서 접근 가능
        open = 3;         // OK!
    }
};
```

---

## 12.4 생성자/소멸자 호출 순서

### 규칙

- **생성 순서**: 부모 생성자 → 자식 생성자 (위에서 아래로)
- **소멸 순서**: 자식 소멸자 → 부모 소멸자 (아래에서 위로, 역순)

```
생성 순서          소멸 순서
─────────         ─────────
① Animal()        ③ ~Animal()
    ↓                 ↑
② Dog()           ② ~Dog()
```

### 코드로 확인

```cpp
class Animal {
public:
    Animal() { cout << "Animal 생성자" << endl; }
    ~Animal() { cout << "Animal 소멸자" << endl; }
};

class Dog : public Animal {
public:
    Dog() { cout << "Dog 생성자" << endl; }
    ~Dog() { cout << "Dog 소멸자" << endl; }
};

int main() {
    Dog d;
}
// 출력:
// Animal 생성자
// Dog 생성자
// Dog 소멸자
// Animal 소멸자
```

### 부모 생성자에 인자 전달

```cpp
class Animal {
protected:
    string name;
public:
    Animal(string name) : name(name) {
        cout << "Animal 생성: " << name << endl;
    }
};

class Dog : public Animal {
    string breed;
public:
    // 초기화 리스트에서 부모 생성자 호출
    Dog(string name, string breed)
        : Animal(name), breed(breed) {
        cout << "Dog 생성: " << breed << endl;
    }
};
```

---

## 12.5 함수 오버라이딩 (재정의)

자식 클래스에서 부모의 함수를 **같은 이름으로 다시 정의**할 수 있다.

```cpp
class Animal {
public:
    void speak() {
        cout << "..." << endl;
    }
};

class Dog : public Animal {
public:
    void speak() {        // 부모의 speak()를 재정의
        cout << "멍멍!" << endl;
    }

    void speakLoud() {
        Animal::speak();  // 부모의 원래 speak() 호출
        cout << "멍멍멍멍!!" << endl;
    }
};
```

> 주의: 이것은 단순한 함수 숨김(hiding)이다. 다형성을 위해서는 `virtual` 키워드가 필요하다 (Chapter 13에서 학습).

---

## 12.6 다중 상속 (간단 소개)

C++은 **여러 부모로부터 동시에 상속**받을 수 있다.

```cpp
class Flyable {
public:
    void fly() { cout << "날고 있습니다!" << endl; }
};

class Swimmable {
public:
    void swim() { cout << "헤엄치고 있습니다!" << endl; }
};

// 다중 상속: 날 수도 있고, 수영도 할 수 있는 오리
class Duck : public Flyable, public Swimmable {
public:
    void quack() { cout << "꽥꽥!" << endl; }
};

Duck d;
d.fly();    // Flyable로부터
d.swim();   // Swimmable로부터
d.quack();  // Duck 고유
```

### 다이아몬드 문제

```
    Animal
    /    \
  Dog    Cat
    \    /
    DogCat   ← Animal이 두 번 상속됨!
```

해결책: **가상 상속 (`virtual`)**

```cpp
class Dog : virtual public Animal { };
class Cat : virtual public Animal { };
class DogCat : public Dog, public Cat { };  // Animal은 한 번만 존재
```

> 실무에서는 다중 상속보다 **인터페이스(추상 클래스)**를 활용하는 것이 권장된다.

---

## 핵심 정리

| 개념 | 설명 |
|------|------|
| 상속 | 기존 클래스의 속성/기능을 물려받아 새 클래스 생성 |
| 기본 클래스 | 부모 클래스 (상속을 제공하는 쪽) |
| 파생 클래스 | 자식 클래스 (상속을 받는 쪽) |
| protected | 자식 클래스에서만 접근 가능한 멤버 |
| 생성 순서 | 부모 → 자식 |
| 소멸 순서 | 자식 → 부모 (역순) |
| 오버라이딩 | 부모 함수를 자식에서 재정의 |
| 다중 상속 | 여러 부모로부터 동시 상속 (주의 필요) |
