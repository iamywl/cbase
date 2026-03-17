/**
 * Chapter 11 - 예제 3: 연산자 오버로딩 (분수 클래스)
 *
 * 분수(Fraction) 클래스를 만들고 다양한 연산자를 오버로딩한다.
 * - 산술 연산자: +, -, *, /
 * - 비교 연산자: ==, !=, <, >
 * - 스트림 연산자: <<, >>
 * - 단항 연산자: - (부호 반전)
 *
 * 컴파일: g++ -std=c++17 -o operator_overload operator_overload.cpp
 */

#include <iostream>
#include <numeric>    // gcd (최대공약수, C++17)
#include <cmath>      // abs
using namespace std;

// ============================================================
// Fraction 클래스 (분수)
// ============================================================
class Fraction {
private:
    int num;   // 분자 (numerator)
    int den;   // 분모 (denominator)

    // 약분 (내부 헬퍼 함수)
    void simplify() {
        if (den < 0) {        // 분모가 음수이면 부호를 분자로 옮김
            num = -num;
            den = -den;
        }
        int g = gcd(abs(num), abs(den));  // 최대공약수
        if (g > 0) {
            num /= g;
            den /= g;
        }
    }

public:
    // --- 생성자 ---
    Fraction(int num = 0, int den = 1) : num(num), den(den) {
        if (den == 0) {
            cerr << "[오류] 분모가 0일 수 없습니다! 1로 설정합니다." << endl;
            this->den = 1;
        }
        simplify();
    }

    // --- Getter ---
    int getNum() const { return num; }
    int getDen() const { return den; }

    // ========================================================
    // 산술 연산자 오버로딩
    // ========================================================

    // + 연산자: a/b + c/d = (a*d + c*b) / (b*d)
    Fraction operator+(const Fraction& other) const {
        return Fraction(
            num * other.den + other.num * den,
            den * other.den
        );
    }

    // - 연산자: a/b - c/d = (a*d - c*b) / (b*d)
    Fraction operator-(const Fraction& other) const {
        return Fraction(
            num * other.den - other.num * den,
            den * other.den
        );
    }

    // * 연산자: a/b * c/d = (a*c) / (b*d)
    Fraction operator*(const Fraction& other) const {
        return Fraction(num * other.num, den * other.den);
    }

    // / 연산자: a/b / c/d = (a*d) / (b*c)
    Fraction operator/(const Fraction& other) const {
        if (other.num == 0) {
            cerr << "[오류] 0으로 나눌 수 없습니다!" << endl;
            return Fraction(0);
        }
        return Fraction(num * other.den, den * other.num);
    }

    // ========================================================
    // 비교 연산자 오버로딩
    // ========================================================

    // == 연산자
    bool operator==(const Fraction& other) const {
        return num * other.den == other.num * den;
    }

    // != 연산자
    bool operator!=(const Fraction& other) const {
        return !(*this == other);
    }

    // < 연산자
    bool operator<(const Fraction& other) const {
        return num * other.den < other.num * den;
    }

    // > 연산자
    bool operator>(const Fraction& other) const {
        return other < *this;
    }

    // ========================================================
    // 단항 연산자
    // ========================================================

    // - (부호 반전)
    Fraction operator-() const {
        return Fraction(-num, den);
    }

    // ++ (전위 증가: 분수 + 1)
    Fraction& operator++() {
        num += den;
        simplify();
        return *this;
    }

    // ++ (후위 증가)
    Fraction operator++(int) {
        Fraction temp = *this;
        ++(*this);
        return temp;
    }

    // ========================================================
    // 복합 대입 연산자
    // ========================================================

    Fraction& operator+=(const Fraction& other) {
        *this = *this + other;
        return *this;
    }

    // ========================================================
    // 형변환: double로 변환
    // ========================================================
    explicit operator double() const {
        return static_cast<double>(num) / den;
    }

    // ========================================================
    // friend 함수: 스트림 연산자
    // ========================================================

    // << 출력 연산자 (friend: 클래스 외부 함수이지만 private 접근 가능)
    friend ostream& operator<<(ostream& os, const Fraction& f) {
        if (f.den == 1) {
            os << f.num;            // 정수인 경우
        } else {
            os << f.num << "/" << f.den;
        }
        return os;
    }

    // >> 입력 연산자
    friend istream& operator>>(istream& is, Fraction& f) {
        char slash;
        is >> f.num >> slash >> f.den;
        if (f.den == 0) {
            cerr << "[오류] 분모가 0! 1로 설정합니다." << endl;
            f.den = 1;
        }
        f.simplify();
        return is;
    }
};

// ============================================================
// 메인 함수
// ============================================================
int main() {
    cout << "========================================" << endl;
    cout << "    분수 연산자 오버로딩 데모" << endl;
    cout << "========================================\n" << endl;

    // --- 1. 분수 생성 ---
    cout << "--- [1] 분수 생성 ---" << endl;
    Fraction a(1, 2);     // 1/2
    Fraction b(1, 3);     // 1/3
    Fraction c(2, 4);     // 2/4 → 자동 약분 → 1/2
    Fraction d(3);        // 3/1 → 3

    cout << "  a = " << a << endl;
    cout << "  b = " << b << endl;
    cout << "  c = " << c << " (2/4가 자동 약분됨)" << endl;
    cout << "  d = " << d << " (정수)" << endl;
    cout << endl;

    // --- 2. 산술 연산 ---
    cout << "--- [2] 산술 연산 ---" << endl;
    cout << "  " << a << " + " << b << " = " << (a + b) << endl;
    cout << "  " << a << " - " << b << " = " << (a - b) << endl;
    cout << "  " << a << " * " << b << " = " << (a * b) << endl;
    cout << "  " << a << " / " << b << " = " << (a / b) << endl;
    cout << endl;

    // --- 3. 비교 연산 ---
    cout << "--- [3] 비교 연산 ---" << endl;
    cout << "  " << a << " == " << c << " ? " << (a == c ? "참" : "거짓") << endl;
    cout << "  " << a << " != " << b << " ? " << (a != b ? "참" : "거짓") << endl;
    cout << "  " << a << " > "  << b << " ? " << (a > b  ? "참" : "거짓") << endl;
    cout << "  " << a << " < "  << b << " ? " << (a < b  ? "참" : "거짓") << endl;
    cout << endl;

    // --- 4. 단항 연산자 ---
    cout << "--- [4] 단항 연산자 ---" << endl;
    cout << "  -(" << a << ") = " << (-a) << endl;

    Fraction e(2, 3);
    cout << "  e = " << e << endl;
    cout << "  ++e = " << (++e) << endl;   // 2/3 + 1 = 5/3
    cout << endl;

    // --- 5. 복합 대입 ---
    cout << "--- [5] 복합 대입 ---" << endl;
    Fraction sum(0);
    cout << "  합계 시작: " << sum << endl;
    sum += Fraction(1, 4);
    cout << "  += 1/4 → " << sum << endl;
    sum += Fraction(1, 4);
    cout << "  += 1/4 → " << sum << endl;
    sum += Fraction(1, 2);
    cout << "  += 1/2 → " << sum << endl;
    cout << endl;

    // --- 6. double 변환 ---
    cout << "--- [6] double 변환 ---" << endl;
    cout << "  " << a << " = " << static_cast<double>(a) << endl;
    cout << "  " << b << " = " << static_cast<double>(b) << endl;
    cout << endl;

    // --- 7. 사용자 입력 (선택) ---
    cout << "--- [7] 분수 계산기 ---" << endl;
    cout << "  두 분수를 입력하세요 (예: 3/4 5/6): ";

    Fraction f1, f2;
    if (cin >> f1 >> f2) {
        cout << "  " << f1 << " + " << f2 << " = " << (f1 + f2) << endl;
        cout << "  " << f1 << " - " << f2 << " = " << (f1 - f2) << endl;
        cout << "  " << f1 << " * " << f2 << " = " << (f1 * f2) << endl;
        cout << "  " << f1 << " / " << f2 << " = " << (f1 / f2) << endl;
    }

    return 0;
}
