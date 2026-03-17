// string_class.cpp - std::string 클래스 활용 예제
// 컴파일: g++ -std=c++17 -Wall string_class.cpp -o string_class

#include <iostream>
#include <string>
#include <algorithm>  // transform, reverse 등
#include <cctype>     // toupper, tolower, isalpha 등

using namespace std;

int main() {
    // ===== 1. 문자열 생성과 초기화 =====
    cout << "===== 문자열 생성 =====" << endl;

    string s1 = "Hello";          // 직접 초기화
    string s2("World");           // 생성자 초기화
    string s3(5, '*');            // "*****" (문자 반복)
    string s4;                    // 빈 문자열
    string s5 = s1;               // 복사

    cout << "s1: " << s1 << endl;
    cout << "s2: " << s2 << endl;
    cout << "s3: " << s3 << endl;
    cout << "s4: \"" << s4 << "\" (빈 문자열)" << endl;
    cout << "s5: " << s5 << " (s1 복사)" << endl;

    // ===== 2. 문자열 결합 =====
    cout << "\n===== 문자열 결합 =====" << endl;

    string greeting = s1 + ", " + s2 + "!";
    cout << greeting << endl;  // "Hello, World!"

    string message = "C++";
    message += " 프로그래밍";
    message.append(" 입문");
    cout << message << endl;  // "C++ 프로그래밍 입문"

    // ===== 3. 문자열 비교 =====
    cout << "\n===== 문자열 비교 =====" << endl;

    string a = "apple";
    string b = "banana";

    cout << boolalpha;  // bool을 true/false로 출력
    cout << "\"apple\" == \"banana\": " << (a == b) << endl;
    cout << "\"apple\" < \"banana\":  " << (a < b) << endl;   // 사전순
    cout << "\"apple\" == \"apple\":  " << (a == "apple") << endl;

    // ===== 4. 문자열 접근 =====
    cout << "\n===== 문자열 접근 =====" << endl;

    string text = "Programming";

    cout << "첫 번째 문자: " << text[0] << endl;
    cout << "at(4): " << text.at(4) << endl;
    cout << "front(): " << text.front() << endl;
    cout << "back(): " << text.back() << endl;
    cout << "길이: " << text.length() << endl;

    // ===== 5. 문자열 검색 =====
    cout << "\n===== 문자열 검색 =====" << endl;

    string sentence = "C++ is a powerful programming language. C++ is fast.";

    // find: 첫 번째 등장 위치
    size_t pos = sentence.find("C++");
    if (pos != string::npos) {
        cout << "\"C++\" 첫 등장 위치: " << pos << endl;
    }

    // rfind: 마지막 등장 위치
    pos = sentence.rfind("C++");
    cout << "\"C++\" 마지막 등장 위치: " << pos << endl;

    // 모든 등장 위치 찾기
    cout << "\"C++\"의 모든 위치: ";
    pos = 0;
    while ((pos = sentence.find("C++", pos)) != string::npos) {
        cout << pos << " ";
        pos += 3;  // "C++"의 길이만큼 이동
    }
    cout << endl;

    // ===== 6. 부분 문자열 =====
    cout << "\n===== 부분 문자열 =====" << endl;

    string fullName = "홍길동";
    cout << "원본: " << fullName << endl;

    string url = "https://www.example.com/page";
    string domain = url.substr(8, 15);  // "www.example.com"
    cout << "URL: " << url << endl;
    cout << "도메인: " << domain << endl;

    // ===== 7. 문자열 수정 =====
    cout << "\n===== 문자열 수정 =====" << endl;

    string str = "Hello, World!";
    cout << "원본: " << str << endl;

    // insert: 삽입
    str.insert(7, "Beautiful ");
    cout << "삽입 후: " << str << endl;

    // erase: 삭제
    str.erase(7, 10);  // "Beautiful " 삭제
    cout << "삭제 후: " << str << endl;

    // replace: 교체
    str.replace(7, 5, "C++");  // "World"를 "C++"로
    cout << "교체 후: " << str << endl;

    // ===== 8. 대소문자 변환 =====
    cout << "\n===== 대소문자 변환 =====" << endl;

    string mixed = "Hello World";

    // 대문자로 변환
    string upper = mixed;
    transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
    cout << "대문자: " << upper << endl;

    // 소문자로 변환
    string lower = mixed;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    cout << "소문자: " << lower << endl;

    // ===== 9. 숫자 ↔ 문자열 변환 =====
    cout << "\n===== 숫자-문자열 변환 =====" << endl;

    // 숫자 → 문자열
    int num = 42;
    double pi = 3.14159;
    string numStr = to_string(num);
    string piStr = to_string(pi);
    cout << "to_string(42): \"" << numStr << "\"" << endl;
    cout << "to_string(3.14159): \"" << piStr << "\"" << endl;

    // 문자열 → 숫자
    string intStr = "12345";
    string dblStr = "3.14";
    int intVal = stoi(intStr);
    double dblVal = stod(dblStr);
    cout << "stoi(\"12345\"): " << intVal << endl;
    cout << "stod(\"3.14\"): " << dblVal << endl;

    // ===== 10. 범위 기반 for로 문자 분석 =====
    cout << "\n===== 문자 분석 =====" << endl;

    string sample = "Hello C++ 2026!";
    int letters = 0, digits = 0, spaces = 0, others = 0;

    for (const auto& c : sample) {
        if (isalpha(c)) letters++;
        else if (isdigit(c)) digits++;
        else if (c == ' ') spaces++;
        else others++;
    }

    cout << "문자열: \"" << sample << "\"" << endl;
    cout << "알파벳: " << letters << endl;
    cout << "숫자: " << digits << endl;
    cout << "공백: " << spaces << endl;
    cout << "기타: " << others << endl;

    return 0;
}
