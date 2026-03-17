// hello.cpp - C++ 첫 번째 프로그램
// 컴파일: g++ -std=c++17 -Wall hello.cpp -o hello

#include <iostream>  // C++의 표준 입출력 헤더

// std 네임스페이스 사용 선언
// 이렇게 하면 std::cout 대신 cout만 쓸 수 있다
using namespace std;

int main() {
    // cout: 표준 출력 객체
    // <<  : 삽입 연산자 (출력할 내용을 cout에 전달)
    // endl: 줄바꿈 + 출력 버퍼 비우기
    cout << "안녕하세요! C++ 세계에 오신 것을 환영합니다!" << endl;

    // 여러 값을 연속으로 출력할 수 있다 (연쇄 출력)
    cout << "C++" << "은 " << "강력한 " << "언어입니다." << endl;

    // '\n'으로도 줄바꿈 가능 (endl보다 약간 빠름)
    cout << "첫 번째 줄\n";
    cout << "두 번째 줄\n";

    // 정수와 문자열을 함께 출력
    int year = 2026;
    cout << "현재 연도: " << year << endl;

    return 0;  // 프로그램 정상 종료
}
