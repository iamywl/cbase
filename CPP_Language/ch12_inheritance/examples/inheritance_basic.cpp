/**
 * Chapter 12 - 예제 1: 상속 기초 (Animal → Dog, Cat)
 *
 * 동물 클래스 계층 구조로 상속의 기본을 배운다.
 * - 기본 클래스(Animal)와 파생 클래스(Dog, Cat)
 * - protected 멤버 접근
 * - 함수 오버라이딩
 * - 다중 상속 맛보기
 *
 * 컴파일: g++ -std=c++17 -o inheritance_basic inheritance_basic.cpp
 */

#include <iostream>
#include <string>
using namespace std;

// ============================================================
// 기본 클래스: Animal (동물)
// ============================================================
class Animal {
protected:                   // 자식 클래스에서 접근 가능
    string name;             // 이름
    int age;                 // 나이
    string sound;            // 울음소리

public:
    // 생성자
    Animal(string name, int age, string sound = "...")
        : name(name), age(age), sound(sound) {
        cout << "  [Animal 생성자] " << name << endl;
    }

    // 소멸자
    ~Animal() {
        cout << "  [Animal 소멸자] " << name << endl;
    }

    // --- 공통 동작 ---
    void eat() const {
        cout << "  " << name << "이(가) 밥을 먹고 있습니다. 냠냠~" << endl;
    }

    void sleep() const {
        cout << "  " << name << "이(가) 자고 있습니다. zzZ..." << endl;
    }

    void speak() const {
        cout << "  " << name << ": " << sound << endl;
    }

    // --- 정보 출력 ---
    void printInfo() const {
        cout << "  [동물 정보] 이름: " << name
             << ", 나이: " << age << "살" << endl;
    }

    // Getter
    string getName() const { return name; }
    int getAge() const { return age; }
};

// ============================================================
// 파생 클래스: Dog (개)
// ============================================================
class Dog : public Animal {
private:
    string breed;    // 품종 (개만의 고유 속성)
    bool trained;    // 훈련 여부

public:
    // 생성자: 부모 생성자를 초기화 리스트에서 호출
    Dog(string name, int age, string breed, bool trained = false)
        : Animal(name, age, "멍멍!"), breed(breed), trained(trained) {
        cout << "  [Dog 생성자] " << breed << " " << name << endl;
    }

    ~Dog() {
        cout << "  [Dog 소멸자] " << name << endl;
    }

    // --- 개만의 고유 동작 ---
    void fetch() const {
        cout << "  " << name << "이(가) 공을 물어왔습니다!" << endl;
    }

    void sit() const {
        if (trained) {
            cout << "  " << name << "이(가) 앉았습니다." << endl;
        } else {
            cout << "  " << name << "이(가) 당신을 쳐다봅니다... (훈련 필요)" << endl;
        }
    }

    void wagTail() const {
        cout << "  " << name << "이(가) 꼬리를 흔듭니다! :D" << endl;
    }

    // --- 부모의 printInfo()를 재정의 (오버라이딩) ---
    void printInfo() const {
        // 부모의 기본 정보 출력을 활용
        Animal::printInfo();
        cout << "  [개 정보] 품종: " << breed
             << ", 훈련: " << (trained ? "완료" : "미완료") << endl;
    }
};

// ============================================================
// 파생 클래스: Cat (고양이)
// ============================================================
class Cat : public Animal {
private:
    string furColor; // 털 색상
    bool indoor;     // 실내 고양이 여부

public:
    Cat(string name, int age, string furColor, bool indoor = true)
        : Animal(name, age, "야옹~"), furColor(furColor), indoor(indoor) {
        cout << "  [Cat 생성자] " << furColor << " " << name << endl;
    }

    ~Cat() {
        cout << "  [Cat 소멸자] " << name << endl;
    }

    // --- 고양이만의 고유 동작 ---
    void purr() const {
        cout << "  " << name << "이(가) 그르릉거립니다..." << endl;
    }

    void scratch() const {
        cout << "  " << name << "이(가) 소파를 긁고 있습니다!" << endl;
    }

    void climb() const {
        if (indoor) {
            cout << "  " << name << "이(가) 캣타워에 올라갔습니다." << endl;
        } else {
            cout << "  " << name << "이(가) 나무에 올라갔습니다." << endl;
        }
    }

    void printInfo() const {
        Animal::printInfo();
        cout << "  [고양이 정보] 털색: " << furColor
             << ", " << (indoor ? "실내" : "실외") << " 고양이" << endl;
    }
};

// ============================================================
// 파생 클래스: Puppy (강아지) - Dog를 상속 (3단계 상속)
// ============================================================
class Puppy : public Dog {
private:
    bool vaccinated;  // 예방접종 여부

public:
    Puppy(string name, string breed, bool vaccinated = false)
        : Dog(name, 0, breed, false), vaccinated(vaccinated) {
        cout << "  [Puppy 생성자] 아기 강아지 " << name << endl;
    }

    ~Puppy() {
        cout << "  [Puppy 소멸자] " << name << endl;
    }

    void cry() const {
        cout << "  " << name << ": 낑낑... (아기 강아지 울음)" << endl;
    }

    void printInfo() const {
        Dog::printInfo();
        cout << "  [강아지 정보] 예방접종: "
             << (vaccinated ? "완료" : "미완료") << endl;
    }
};

// ============================================================
// 메인 함수
// ============================================================
int main() {
    cout << "========================================" << endl;
    cout << "        상속 기초 데모 프로그램" << endl;
    cout << "========================================\n" << endl;

    // --- 1. 개 객체 ---
    cout << "--- [1] Dog 객체 생성 ---" << endl;
    Dog dog("바둑이", 3, "진돗개", true);
    cout << endl;

    dog.printInfo();
    cout << endl;

    cout << "--- [1-2] Dog 동작 ---" << endl;
    dog.eat();       // Animal로부터 상속
    dog.speak();     // Animal로부터 상속 (울음소리: 멍멍!)
    dog.fetch();     // Dog 고유
    dog.sit();       // Dog 고유 (훈련 완료)
    dog.wagTail();   // Dog 고유
    cout << endl;

    // --- 2. 고양이 객체 ---
    cout << "--- [2] Cat 객체 생성 ---" << endl;
    Cat cat("나비", 2, "검은색");
    cout << endl;

    cat.printInfo();
    cout << endl;

    cout << "--- [2-2] Cat 동작 ---" << endl;
    cat.eat();       // Animal로부터 상속
    cat.speak();     // Animal로부터 상속 (울음소리: 야옹~)
    cat.purr();      // Cat 고유
    cat.scratch();   // Cat 고유
    cat.climb();     // Cat 고유
    cout << endl;

    // --- 3. 3단계 상속: Puppy ---
    cout << "--- [3] 3단계 상속: Puppy ---" << endl;
    cout << "(생성자 호출 순서에 주목하세요!)\n" << endl;
    {
        Puppy puppy("뭉치", "포메라니안", false);
        cout << endl;

        puppy.printInfo();
        cout << endl;

        puppy.eat();       // Animal로부터 (2단계 위)
        puppy.wagTail();   // Dog로부터 (1단계 위)
        puppy.cry();       // Puppy 고유
        cout << endl;

        cout << "(소멸자 호출 순서에 주목하세요!)" << endl;
    }  // Puppy → Dog → Animal 순서로 소멸자 호출

    cout << "\n--- [4] 프로그램 종료 ---" << endl;
    // cat 소멸 → dog 소멸 (역순)
    return 0;
}
