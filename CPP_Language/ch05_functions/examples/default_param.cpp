// default_param.cpp - 기본 매개변수 예제
// 컴파일: g++ -std=c++17 -Wall default_param.cpp -o default_param

#include <iostream>
#include <string>

using namespace std;

// ===== 예제 1: 기본적인 기본 매개변수 =====
// 인사말 함수: greeting의 기본값은 "안녕하세요"
void greet(const string& name, const string& greeting = "안녕하세요") {
    cout << greeting << ", " << name << "님!" << endl;
}

// ===== 예제 2: 여러 기본 매개변수 =====
// 학생 정보 출력: 학년과 전공에 기본값 설정
void printStudentInfo(const string& name,
                      int grade = 1,
                      const string& major = "미정") {
    cout << "이름: " << name
         << ", 학년: " << grade
         << ", 전공: " << major << endl;
}

// ===== 예제 3: 거듭제곱 함수 =====
// 지수의 기본값을 2로 설정 (기본적으로 제곱)
double power(double base, int exponent = 2) {
    double result = 1.0;
    for (int i = 0; i < exponent; i++) {
        result *= base;
    }
    return result;
}

// ===== 예제 4: 구분선 출력 함수 =====
// 문자와 길이에 기본값 설정
void printLine(char ch = '-', int length = 40) {
    for (int i = 0; i < length; i++) {
        cout << ch;
    }
    cout << endl;
}

// ===== 예제 5: 로그 출력 함수 =====
// 로그 레벨의 기본값 설정
void log(const string& message,
         const string& level = "INFO",
         bool showLevel = true) {
    if (showLevel) {
        cout << "[" << level << "] ";
    }
    cout << message << endl;
}

int main() {
    // 예제 1: 인사말
    cout << "===== 인사말 =====" << endl;
    greet("홍길동");                    // 기본 인사말 사용
    greet("김철수", "반갑습니다");       // 사용자 지정 인사말

    // 예제 2: 학생 정보
    cout << "\n===== 학생 정보 =====" << endl;
    printStudentInfo("이영희");                         // 1학년, 미정
    printStudentInfo("박민수", 2);                      // 2학년, 미정
    printStudentInfo("정수진", 3, "컴퓨터공학");         // 3학년, 컴퓨터공학

    // 예제 3: 거듭제곱
    cout << "\n===== 거듭제곱 =====" << endl;
    cout << "3의 제곱: " << power(3) << endl;           // 기본값 2 사용
    cout << "2의 10제곱: " << power(2, 10) << endl;     // 지수 직접 지정
    cout << "5의 세제곱: " << power(5, 3) << endl;

    // 예제 4: 구분선
    cout << "\n===== 구분선 =====" << endl;
    printLine();            // 기본: '-' 40개
    printLine('=');         // '=' 40개
    printLine('*', 20);    // '*' 20개

    // 예제 5: 로그
    cout << "\n===== 로그 =====" << endl;
    log("프로그램 시작");                          // [INFO] 프로그램 시작
    log("파일을 찾을 수 없습니다", "ERROR");        // [ERROR] 파일을 ...
    log("순수 메시지", "DEBUG", false);             // 레벨 표시 없이 출력

    return 0;
}
