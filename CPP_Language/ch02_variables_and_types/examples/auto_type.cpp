// auto_type.cpp - auto 키워드를 이용한 자동 타입 추론 예제
// 컴파일: g++ -std=c++17 -Wall auto_type.cpp -o auto_type

#include <iostream>
#include <string>
#include <vector>
#include <typeinfo>  // typeid 사용을 위한 헤더

using namespace std;

int main() {
    // ===== 기본 자료형 추론 =====
    cout << "===== auto 기본 사용 =====" << endl;

    auto intVar = 42;          // int로 추론
    auto doubleVar = 3.14;     // double로 추론
    auto charVar = 'A';        // char로 추론
    auto boolVar = true;       // bool로 추론
    auto strVar = string("안녕하세요");  // string으로 추론

    cout << "intVar    = " << intVar << " (타입: " << typeid(intVar).name() << ")" << endl;
    cout << "doubleVar = " << doubleVar << " (타입: " << typeid(doubleVar).name() << ")" << endl;
    cout << "charVar   = " << charVar << " (타입: " << typeid(charVar).name() << ")" << endl;
    cout << "boolVar   = " << boolVar << " (타입: " << typeid(boolVar).name() << ")" << endl;
    cout << "strVar    = " << strVar << endl;

    // ===== 연산 결과의 타입 추론 =====
    cout << "\n===== 연산 결과 추론 =====" << endl;

    auto sum = 10 + 20;          // int + int → int
    auto mixed = 10 + 3.14;      // int + double → double
    auto div_result = 10 / 3;    // int / int → int (정수 나눗셈)
    auto div_real = 10.0 / 3;    // double / int → double

    cout << "10 + 20   = " << sum << endl;
    cout << "10 + 3.14 = " << mixed << endl;
    cout << "10 / 3    = " << div_result << " (정수 나눗셈)" << endl;
    cout << "10.0 / 3  = " << div_real << " (실수 나눗셈)" << endl;

    // ===== const auto =====
    cout << "\n===== const auto =====" << endl;

    const auto PI = 3.14159265;   // const double로 추론
    const auto MAX = 100;         // const int로 추론
    cout << "PI  = " << PI << endl;
    cout << "MAX = " << MAX << endl;
    // PI = 3.0;  // 오류! const이므로 변경 불가

    // ===== auto와 참조 =====
    cout << "\n===== auto와 참조 =====" << endl;

    int original = 42;
    auto copy = original;     // int (값 복사)
    auto& ref = original;     // int& (참조)

    ref = 100;
    cout << "original = " << original << endl;  // 100 (참조로 변경됨)
    cout << "copy     = " << copy << endl;      // 42 (복사본이므로 변경 안 됨)
    cout << "ref      = " << ref << endl;       // 100

    // ===== auto와 벡터 (미리보기) =====
    cout << "\n===== auto와 벡터 반복 =====" << endl;

    vector<int> numbers = {1, 2, 3, 4, 5};

    // auto를 사용하면 복잡한 반복자 타입을 쓰지 않아도 된다
    for (auto it = numbers.begin(); it != numbers.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;

    // 범위 기반 for문에서도 auto가 유용하다
    for (const auto& num : numbers) {
        cout << num << " ";
    }
    cout << endl;

    return 0;
}
