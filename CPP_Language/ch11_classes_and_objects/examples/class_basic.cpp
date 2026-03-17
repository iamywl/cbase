/**
 * Chapter 11 - 예제 1: 자동차 클래스
 *
 * 클래스의 기본 구조를 자동차로 배운다.
 * - 멤버 변수 (속성): 브랜드, 색상, 속도
 * - 멤버 함수 (동작): 가속, 감속, 정보 출력
 * - 캡슐화: private 데이터 + public 인터페이스
 *
 * 컴파일: g++ -std=c++17 -o class_basic class_basic.cpp
 */

#include <iostream>
#include <string>
using namespace std;

// ============================================================
// Car 클래스 정의
// ============================================================
class Car {
private:
    // --- 멤버 변수 (외부에서 직접 접근 불가) ---
    string brand;       // 브랜드
    string color;       // 색상
    int speed;          // 현재 속도 (km/h)
    int maxSpeed;       // 최대 속도
    static int totalCars;  // 생성된 자동차 총 수 (정적 멤버)

public:
    // --- 기본 생성자 ---
    Car() : brand("미정"), color("흰색"), speed(0), maxSpeed(200) {
        totalCars++;
        cout << "[생성] 기본 자동차가 만들어졌습니다." << endl;
    }

    // --- 매개변수 생성자 ---
    Car(string brand, string color, int maxSpeed)
        : brand(brand), color(color), speed(0), maxSpeed(maxSpeed) {
        totalCars++;
        cout << "[생성] " << brand << " " << color << " 자동차가 만들어졌습니다." << endl;
    }

    // --- 소멸자 ---
    ~Car() {
        totalCars--;
        cout << "[소멸] " << brand << " 자동차가 폐차되었습니다." << endl;
    }

    // --- 가속 ---
    void accelerate(int amount) {
        if (amount <= 0) {
            cout << "가속량은 양수여야 합니다!" << endl;
            return;
        }

        speed += amount;
        if (speed > maxSpeed) {
            speed = maxSpeed;
            cout << "⚠ 최대 속도에 도달했습니다!" << endl;
        }
        cout << brand << ": 가속! 현재 속도 " << speed << "km/h" << endl;
    }

    // --- 감속 ---
    void brake(int amount) {
        if (amount <= 0) {
            cout << "감속량은 양수여야 합니다!" << endl;
            return;
        }

        speed -= amount;
        if (speed < 0) {
            speed = 0;
        }
        cout << brand << ": 감속! 현재 속도 " << speed << "km/h" << endl;
    }

    // --- 정보 출력 (const: 멤버 변수를 변경하지 않음) ---
    void printInfo() const {
        cout << "┌─────────────────────────┐" << endl;
        cout << "│ 브랜드: " << brand << endl;
        cout << "│ 색상:   " << color << endl;
        cout << "│ 속도:   " << speed << "/" << maxSpeed << " km/h" << endl;
        cout << "└─────────────────────────┘" << endl;
    }

    // --- Getter / Setter ---
    string getBrand() const { return brand; }
    int getSpeed() const { return speed; }

    void setColor(string newColor) {
        color = newColor;
        cout << brand << "의 색상이 " << newColor << "(으)로 변경되었습니다." << endl;
    }

    // --- 정적 멤버 함수: 객체 없이 호출 가능 ---
    static int getTotalCars() {
        return totalCars;
    }
};

// 정적 멤버 변수 초기화 (반드시 클래스 밖에서!)
int Car::totalCars = 0;

// ============================================================
// 메인 함수
// ============================================================
int main() {
    cout << "========================================" << endl;
    cout << "      자동차 클래스 데모 프로그램" << endl;
    cout << "========================================\n" << endl;

    // --- 1. 객체 생성 ---
    cout << "--- [1] 자동차 생성 ---" << endl;
    Car car1("현대", "빨간색", 220);
    Car car2("기아", "파란색", 200);
    Car car3;  // 기본 생성자 사용

    cout << "\n현재 자동차 수: " << Car::getTotalCars() << "대\n" << endl;

    // --- 2. 정보 출력 ---
    cout << "--- [2] 자동차 정보 ---" << endl;
    car1.printInfo();
    car2.printInfo();

    // --- 3. 가속/감속 ---
    cout << "--- [3] 주행 테스트 ---" << endl;
    car1.accelerate(80);
    car1.accelerate(100);
    car1.accelerate(50);   // 최대 속도 초과 시도
    cout << endl;

    car2.accelerate(120);
    car2.brake(30);
    car2.brake(200);  // 속도가 0 아래로 내려가지 않음
    cout << endl;

    // --- 4. 색상 변경 ---
    cout << "--- [4] 색상 변경 ---" << endl;
    car1.setColor("검은색");
    car1.printInfo();

    // --- 5. 블록 스코프와 소멸자 ---
    cout << "--- [5] 블록 스코프 테스트 ---" << endl;
    {
        Car tempCar("테슬라", "흰색", 250);
        cout << "블록 안: 자동차 수 = " << Car::getTotalCars() << "대" << endl;
    }  // tempCar의 소멸자가 여기서 호출됨
    cout << "블록 밖: 자동차 수 = " << Car::getTotalCars() << "대\n" << endl;

    cout << "--- 프로그램 종료 ---" << endl;
    // car1, car2, car3의 소멸자가 역순으로 호출됨
    return 0;
}
