// operators.cpp - C++ 연산자 예제 (범위 지정 연산자 포함)
// 컴파일: g++ -std=c++17 -Wall operators.cpp -o operators

#include <iostream>
#include <string>

// 전역 변수 선언
int globalVar = 100;

// 사용자 정의 네임스페이스
namespace Math {
    constexpr double PI = 3.14159265;

    double circleArea(double r) {
        return PI * r * r;
    }
}

namespace Physics {
    constexpr double PI = 3.14;  // 다른 네임스페이스에 같은 이름 가능

    double velocity(double distance, double time) {
        return distance / time;
    }
}

int main() {
    // ===== 범위 지정 연산자 (::) =====
    std::cout << "===== 범위 지정 연산자 (::) =====" << std::endl;

    // 네임스페이스를 지정하여 접근
    std::cout << "Math::PI = " << Math::PI << std::endl;
    std::cout << "Physics::PI = " << Physics::PI << std::endl;
    std::cout << "원의 넓이 (r=5): " << Math::circleArea(5.0) << std::endl;
    std::cout << "속도 (100m, 10s): " << Physics::velocity(100.0, 10.0) << " m/s" << std::endl;

    // 전역 변수 접근
    int globalVar = 50;  // 지역 변수 (전역 변수와 이름 동일)
    std::cout << "\n지역 변수 globalVar = " << globalVar << std::endl;   // 50
    std::cout << "전역 변수 ::globalVar = " << ::globalVar << std::endl; // 100

    std::cout << std::endl;

    // 이후는 using namespace std 사용
    using namespace std;

    // ===== 산술 연산자 =====
    cout << "===== 산술 연산자 =====" << endl;
    int a = 17, b = 5;
    cout << a << " + " << b << " = " << (a + b) << endl;
    cout << a << " - " << b << " = " << (a - b) << endl;
    cout << a << " * " << b << " = " << (a * b) << endl;
    cout << a << " / " << b << " = " << (a / b) << " (정수 나눗셈)" << endl;
    cout << a << " % " << b << " = " << (a % b) << endl;

    // 실수 나눗셈
    cout << a << ".0 / " << b << " = " << (static_cast<double>(a) / b) << " (실수 나눗셈)" << endl;

    // ===== 비교 연산자와 bool =====
    cout << "\n===== 비교 연산자 =====" << endl;
    cout << boolalpha;  // bool 값을 true/false로 출력
    cout << "10 == 10: " << (10 == 10) << endl;
    cout << "10 != 5:  " << (10 != 5) << endl;
    cout << "10 > 20:  " << (10 > 20) << endl;
    cout << "10 <= 10: " << (10 <= 10) << endl;

    // ===== 논리 연산자 =====
    cout << "\n===== 논리 연산자 =====" << endl;
    bool x = true, y = false;
    cout << "true && false = " << (x && y) << endl;
    cout << "true || false = " << (x || y) << endl;
    cout << "!true         = " << (!x) << endl;

    // ===== 증감 연산자 =====
    cout << "\n===== 증감 연산자 =====" << endl;
    int count = 10;
    cout << "count   = " << count << endl;
    cout << "++count = " << ++count << " (전위: 먼저 증가)" << endl;
    cout << "count++ = " << count++ << " (후위: 사용 후 증가)" << endl;
    cout << "count   = " << count << endl;

    // ===== 삼항 연산자 =====
    cout << "\n===== 삼항 연산자 =====" << endl;
    int score = 85;
    string result = (score >= 60) ? "합격" : "불합격";
    cout << "점수 " << score << ": " << result << endl;

    return 0;
}
