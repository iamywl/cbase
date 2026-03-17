// input_output.cpp - cin과 cout을 이용한 입출력 예제
// 컴파일: g++ -std=c++17 -Wall input_output.cpp -o input_output

#include <iostream>
#include <string>  // std::string 사용을 위한 헤더

using namespace std;

int main() {
    // ===== 정수 입출력 =====
    int age;
    cout << "나이를 입력하세요: ";
    cin >> age;  // cin: 표준 입력, >>: 추출 연산자
    cout << "입력한 나이: " << age << "세" << endl;

    // ===== 실수 입출력 =====
    double height;
    cout << "키를 입력하세요 (cm): ";
    cin >> height;
    cout << "입력한 키: " << height << "cm" << endl;

    // ===== 문자열 입출력 =====
    string name;
    cout << "이름을 입력하세요: ";
    cin >> name;  // 공백 전까지만 읽음
    cout << "안녕하세요, " << name << "님!" << endl;

    // ===== 한 줄 전체 입력 (공백 포함) =====
    cin.ignore();  // 이전 입력의 줄바꿈 문자 제거
    string address;
    cout << "주소를 입력하세요 (공백 포함 가능): ";
    getline(cin, address);  // 한 줄 전체를 읽음
    cout << "입력한 주소: " << address << endl;

    // ===== 여러 값 동시 입력 =====
    int x, y;
    cout << "두 정수를 공백으로 구분하여 입력하세요: ";
    cin >> x >> y;  // 공백 또는 엔터로 구분하여 입력
    cout << "입력한 값: " << x << ", " << y << endl;
    cout << "합계: " << x + y << endl;

    return 0;
}
