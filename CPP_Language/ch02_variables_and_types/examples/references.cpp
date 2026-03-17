// references.cpp - 참조 변수 예제
// 컴파일: g++ -std=c++17 -Wall references.cpp -o references

#include <iostream>
using namespace std;

int main() {
    // ===== 기본 참조 변수 =====
    int original = 10;
    int& ref = original;  // ref는 original의 별명(alias)

    cout << "===== 기본 참조 =====" << endl;
    cout << "original = " << original << endl;  // 10
    cout << "ref      = " << ref << endl;       // 10

    // 참조를 통해 값 변경 → 원본도 변경됨
    ref = 20;
    cout << "\nref = 20 으로 변경 후:" << endl;
    cout << "original = " << original << endl;  // 20
    cout << "ref      = " << ref << endl;       // 20

    // 원본 변경 → 참조도 변경됨
    original = 30;
    cout << "\noriginal = 30 으로 변경 후:" << endl;
    cout << "original = " << original << endl;  // 30
    cout << "ref      = " << ref << endl;       // 30

    // ===== 주소 확인 =====
    cout << "\n===== 주소 확인 =====" << endl;
    cout << "original의 주소: " << &original << endl;
    cout << "ref의 주소:      " << &ref << endl;
    // 두 주소가 동일함을 확인할 수 있다

    // ===== const 참조 =====
    cout << "\n===== const 참조 =====" << endl;
    int value = 42;
    const int& cref = value;  // 읽기 전용 참조

    cout << "value = " << value << endl;
    cout << "cref  = " << cref << endl;

    // cref = 100;  // 오류! const 참조로는 값 변경 불가

    value = 100;  // 원본은 직접 변경 가능
    cout << "\nvalue = 100 으로 변경 후:" << endl;
    cout << "cref  = " << cref << endl;  // 100

    // ===== const 참조는 리터럴도 참조 가능 =====
    const int& literalRef = 999;  // 일반 참조로는 불가능
    cout << "\n리터럴 const 참조: " << literalRef << endl;

    // ===== 여러 참조가 같은 변수를 참조 =====
    cout << "\n===== 여러 참조 =====" << endl;
    int num = 5;
    int& ref1 = num;
    int& ref2 = num;
    int& ref3 = ref1;  // ref1의 참조 = num의 참조

    ref2 = 50;
    cout << "num  = " << num << endl;   // 50
    cout << "ref1 = " << ref1 << endl;  // 50
    cout << "ref2 = " << ref2 << endl;  // 50
    cout << "ref3 = " << ref3 << endl;  // 50

    return 0;
}
