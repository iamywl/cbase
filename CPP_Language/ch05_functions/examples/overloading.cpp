// overloading.cpp - 함수 오버로딩 예제
// 컴파일: g++ -std=c++17 -Wall overloading.cpp -o overloading

#include <iostream>
#include <string>
#include <cmath>  // abs(), fabs()

using namespace std;

// ===== 예제 1: 자료형에 따른 오버로딩 =====

// 정수의 절대값
int absoluteValue(int x) {
    cout << "[int 버전 호출] ";
    return (x < 0) ? -x : x;
}

// 실수의 절대값
double absoluteValue(double x) {
    cout << "[double 버전 호출] ";
    return (x < 0.0) ? -x : x;
}

// ===== 예제 2: 매개변수 개수에 따른 오버로딩 =====

// 두 수의 최대값
int maxValue(int a, int b) {
    cout << "[2개 인자 버전] ";
    return (a > b) ? a : b;
}

// 세 수의 최대값
int maxValue(int a, int b, int c) {
    cout << "[3개 인자 버전] ";
    int temp = (a > b) ? a : b;
    return (temp > c) ? temp : c;
}

// ===== 예제 3: 출력 함수 오버로딩 =====

void display(int value) {
    cout << "정수: " << value << endl;
}

void display(double value) {
    cout << "실수: " << value << endl;
}

void display(const string& value) {
    cout << "문자열: " << value << endl;
}

void display(bool value) {
    cout << "논리값: " << (value ? "참" : "거짓") << endl;
}

// ===== 예제 4: 넓이 계산 오버로딩 =====

// 정사각형의 넓이 (한 변)
double area(double side) {
    return side * side;
}

// 직사각형의 넓이 (가로, 세로)
double area(double width, double height) {
    return width * height;
}

// 삼각형의 넓이 (밑변, 높이, 삼각형 표시용 더미 매개변수)
double area(double base, double height, bool isTriangle) {
    if (isTriangle) {
        return 0.5 * base * height;
    }
    return base * height;
}

int main() {
    // 절대값 오버로딩
    cout << "===== 절대값 오버로딩 =====" << endl;
    cout << "|-5| = " << absoluteValue(-5) << endl;
    cout << "|-3.14| = " << absoluteValue(-3.14) << endl;

    // 최대값 오버로딩
    cout << "\n===== 최대값 오버로딩 =====" << endl;
    cout << "max(10, 20) = " << maxValue(10, 20) << endl;
    cout << "max(10, 20, 15) = " << maxValue(10, 20, 15) << endl;

    // 출력 함수 오버로딩
    cout << "\n===== 출력 함수 오버로딩 =====" << endl;
    display(42);
    display(3.14);
    display(string("C++ 오버로딩"));
    display(true);

    // 넓이 계산 오버로딩
    cout << "\n===== 넓이 계산 오버로딩 =====" << endl;
    cout << "정사각형 (변=5): " << area(5.0) << endl;
    cout << "직사각형 (3x7): " << area(3.0, 7.0) << endl;
    cout << "삼각형 (밑=6, 높=4): " << area(6.0, 4.0, true) << endl;

    return 0;
}
