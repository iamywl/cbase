/**
 * Chapter 12 - 예제 2: 생성자/소멸자 호출 순서 확인
 *
 * 다양한 상속 구조에서 생성자/소멸자가 호출되는 순서를 확인한다.
 * - 단일 상속 호출 순서
 * - 다단계 상속 호출 순서
 * - 다중 상속 호출 순서
 * - 가상 상속 (다이아몬드 문제 해결)
 *
 * 컴파일: g++ -std=c++17 -o constructor_order constructor_order.cpp
 */

#include <iostream>
#include <string>
using namespace std;

// ============================================================
// Part 1: 단일 상속 - 호출 순서 확인
// ============================================================
namespace Part1 {

class Base {
public:
    Base() {
        cout << "    [1] Base 생성자 호출" << endl;
    }
    ~Base() {
        cout << "    [?] Base 소멸자 호출" << endl;
    }
};

class Derived : public Base {
public:
    Derived() {
        cout << "    [2] Derived 생성자 호출" << endl;
    }
    ~Derived() {
        cout << "    [?] Derived 소멸자 호출" << endl;
    }
};

void demo() {
    cout << "\n=== Part 1: 단일 상속 ===" << endl;
    cout << "  생성:" << endl;
    Derived d;
    cout << "  소멸:" << endl;
}

} // namespace Part1

// ============================================================
// Part 2: 다단계 상속 (3단계)
// ============================================================
namespace Part2 {

class 할아버지 {
public:
    할아버지() { cout << "    [1] 할아버지 생성자" << endl; }
    ~할아버지() { cout << "    [3] 할아버지 소멸자" << endl; }
};

class 아버지 : public 할아버지 {
public:
    아버지() { cout << "    [2] 아버지 생성자" << endl; }
    ~아버지() { cout << "    [2] 아버지 소멸자" << endl; }
};

class 아들 : public 아버지 {
public:
    아들() { cout << "    [3] 아들 생성자" << endl; }
    ~아들() { cout << "    [1] 아들 소멸자" << endl; }
};

void demo() {
    cout << "\n=== Part 2: 다단계 상속 (3단계) ===" << endl;
    cout << "  생성 순서: 할아버지 → 아버지 → 아들" << endl;
    cout << "  소멸 순서: 아들 → 아버지 → 할아버지 (역순)" << endl;
    cout << endl;
    cout << "  생성:" << endl;
    아들 s;
    cout << "  소멸:" << endl;
}

} // namespace Part2

// ============================================================
// Part 3: 멤버 객체와 상속의 생성 순서
// ============================================================
namespace Part3 {

class Engine {
public:
    Engine() { cout << "    [?] Engine 생성자" << endl; }
    ~Engine() { cout << "    [?] Engine 소멸자" << endl; }
};

class Wheel {
public:
    Wheel() { cout << "    [?] Wheel 생성자" << endl; }
    ~Wheel() { cout << "    [?] Wheel 소멸자" << endl; }
};

class Vehicle {
public:
    Vehicle() { cout << "    [?] Vehicle(부모) 생성자" << endl; }
    ~Vehicle() { cout << "    [?] Vehicle(부모) 소멸자" << endl; }
};

// Car는 Vehicle을 상속받고, Engine과 Wheel을 멤버로 가짐
class Car : public Vehicle {
private:
    Engine engine;   // 멤버 객체 1
    Wheel wheel;     // 멤버 객체 2

public:
    Car() { cout << "    [?] Car 생성자" << endl; }
    ~Car() { cout << "    [?] Car 소멸자" << endl; }
};

void demo() {
    cout << "\n=== Part 3: 멤버 객체 + 상속 ===" << endl;
    cout << "  생성 순서: 부모 → 멤버(선언순) → 자식" << endl;
    cout << "  소멸 순서: 자식 → 멤버(역순) → 부모" << endl;
    cout << endl;
    cout << "  생성:" << endl;
    Car c;
    cout << "  소멸:" << endl;
}

} // namespace Part3

// ============================================================
// Part 4: 다중 상속
// ============================================================
namespace Part4 {

class Flyable {
public:
    Flyable() { cout << "    [?] Flyable 생성자" << endl; }
    ~Flyable() { cout << "    [?] Flyable 소멸자" << endl; }
};

class Swimmable {
public:
    Swimmable() { cout << "    [?] Swimmable 생성자" << endl; }
    ~Swimmable() { cout << "    [?] Swimmable 소멸자" << endl; }
};

class Walkable {
public:
    Walkable() { cout << "    [?] Walkable 생성자" << endl; }
    ~Walkable() { cout << "    [?] Walkable 소멸자" << endl; }
};

// 다중 상속: 상속 나열 순서대로 생성
class Duck : public Flyable, public Swimmable, public Walkable {
public:
    Duck() { cout << "    [?] Duck 생성자" << endl; }
    ~Duck() { cout << "    [?] Duck 소멸자" << endl; }
};

void demo() {
    cout << "\n=== Part 4: 다중 상속 ===" << endl;
    cout << "  생성 순서: 상속 나열 순서 → 자식" << endl;
    cout << "  (Flyable → Swimmable → Walkable → Duck)" << endl;
    cout << endl;
    cout << "  생성:" << endl;
    Duck d;
    cout << "  소멸:" << endl;
}

} // namespace Part4

// ============================================================
// Part 5: 다이아몬드 문제와 가상 상속
// ============================================================
namespace Part5 {

class Animal {
public:
    int id;
    Animal() : id(0) { cout << "    Animal 생성자" << endl; }
    ~Animal() { cout << "    Animal 소멸자" << endl; }
};

// 가상 상속 사용
class Dog : virtual public Animal {
public:
    Dog() { cout << "    Dog 생성자" << endl; }
    ~Dog() { cout << "    Dog 소멸자" << endl; }
};

class Cat : virtual public Animal {
public:
    Cat() { cout << "    Cat 생성자" << endl; }
    ~Cat() { cout << "    Cat 소멸자" << endl; }
};

// DogCat: Dog와 Cat을 다중 상속
class DogCat : public Dog, public Cat {
public:
    DogCat() { cout << "    DogCat 생성자" << endl; }
    ~DogCat() { cout << "    DogCat 소멸자" << endl; }
};

void demo() {
    cout << "\n=== Part 5: 다이아몬드 문제 (가상 상속) ===" << endl;
    cout << "  virtual 상속으로 Animal은 한 번만 생성됩니다." << endl;
    cout << endl;
    cout << "  생성:" << endl;
    DogCat dc;
    cout << endl;

    // 가상 상속 덕분에 Animal이 하나만 존재
    dc.id = 42;  // 모호하지 않음!
    cout << "  DogCat의 Animal::id = " << dc.id << endl;
    cout << endl;

    cout << "  소멸:" << endl;
}

} // namespace Part5

// ============================================================
// 메인 함수
// ============================================================
int main() {
    cout << "========================================" << endl;
    cout << "  생성자/소멸자 호출 순서 확인 프로그램" << endl;
    cout << "========================================" << endl;

    Part1::demo();
    cout << endl;

    Part2::demo();
    cout << endl;

    Part3::demo();
    cout << endl;

    Part4::demo();
    cout << endl;

    Part5::demo();

    cout << "\n========================================" << endl;
    cout << "  요약:" << endl;
    cout << "  - 생성: 부모 → 멤버(선언순) → 자식" << endl;
    cout << "  - 소멸: 자식 → 멤버(역순) → 부모" << endl;
    cout << "  - 다중 상속: 나열 순서대로" << endl;
    cout << "  - virtual 상속: 공통 조상 한 번만 생성" << endl;
    cout << "========================================" << endl;

    return 0;
}
