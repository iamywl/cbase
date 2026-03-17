/**
 * Chapter 14 - 예제 1: 함수 템플릿
 *
 * 다양한 함수 템플릿 활용법을 배운다.
 * - 기본 함수 템플릿
 * - 다중 타입 매개변수
 * - 템플릿 특수화
 * - 배열 처리 템플릿
 *
 * 컴파일: g++ -std=c++17 -o function_template function_template.cpp
 */

#include <iostream>
#include <string>
#include <vector>
#include <array>
using namespace std;

// ============================================================
// 1. 기본 함수 템플릿
// ============================================================

// 두 값 중 큰 값 반환
template<typename T>
T maxValue(T a, T b) {
    return (a > b) ? a : b;
}

// 두 값 교환
template<typename T>
void mySwap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// ============================================================
// 2. 다중 타입 매개변수
// ============================================================

// 서로 다른 타입의 쌍 출력
template<typename T, typename U>
void printPair(const string& label, T first, U second) {
    cout << "  " << label << ": (" << first << ", " << second << ")" << endl;
}

// 두 다른 타입의 덧셈 (auto 반환)
template<typename T, typename U>
auto add(T a, U b) {
    return a + b;  // 반환 타입 자동 추론
}

// ============================================================
// 3. 배열/컨테이너 처리 템플릿
// ============================================================

// 배열 출력
template<typename T, int N>
void printArray(const T (&arr)[N]) {
    cout << "  [";
    for (int i = 0; i < N; i++) {
        cout << arr[i];
        if (i < N - 1) cout << ", ";
    }
    cout << "]" << endl;
}

// 배열에서 최솟값/최댓값 찾기
template<typename T, int N>
pair<T, T> findMinMax(const T (&arr)[N]) {
    T minVal = arr[0];
    T maxVal = arr[0];
    for (int i = 1; i < N; i++) {
        if (arr[i] < minVal) minVal = arr[i];
        if (arr[i] > maxVal) maxVal = arr[i];
    }
    return {minVal, maxVal};
}

// vector 합계
template<typename T>
T sumVector(const vector<T>& vec) {
    T total = T{};  // 기본값으로 초기화 (int: 0, double: 0.0)
    for (const auto& val : vec) {
        total += val;
    }
    return total;
}

// ============================================================
// 4. 템플릿 특수화
// ============================================================

// 일반 버전: 값을 출력
template<typename T>
void printFormatted(const string& label, T value) {
    cout << "  " << label << " = " << value << endl;
}

// bool 특수화: "참/거짓"으로 출력
template<>
void printFormatted<bool>(const string& label, bool value) {
    cout << "  " << label << " = " << (value ? "참 (true)" : "거짓 (false)") << endl;
}

// char 특수화: 문자와 ASCII 코드 함께 출력
template<>
void printFormatted<char>(const string& label, char value) {
    cout << "  " << label << " = '" << value << "' (ASCII: "
         << static_cast<int>(value) << ")" << endl;
}

// ============================================================
// 5. 가변 인자 템플릿 (Variadic Template)
// ============================================================

// 재귀 종료 조건
void printAll() {
    cout << endl;
}

// 가변 인자: 여러 타입의 여러 값을 출력
template<typename T, typename... Args>
void printAll(T first, Args... rest) {
    cout << first;
    if constexpr (sizeof...(rest) > 0) {
        cout << ", ";
    }
    printAll(rest...);  // 나머지 인자로 재귀 호출
}

// ============================================================
// 6. 조건부 컴파일 (if constexpr, C++17)
// ============================================================

template<typename T>
string describeType(T value) {
    if constexpr (is_integral_v<T>) {
        return "정수 타입: " + to_string(value);
    } else if constexpr (is_floating_point_v<T>) {
        return "실수 타입: " + to_string(value);
    } else {
        return "기타 타입";
    }
}

// ============================================================
// 메인 함수
// ============================================================
int main() {
    cout << "========================================" << endl;
    cout << "       함수 템플릿 데모 프로그램" << endl;
    cout << "========================================\n" << endl;

    // --- 1. 기본 함수 템플릿 ---
    cout << "--- [1] 기본 함수 템플릿 ---" << endl;
    cout << "  max(3, 7) = " << maxValue(3, 7) << endl;
    cout << "  max(3.14, 2.72) = " << maxValue(3.14, 2.72) << endl;
    cout << "  max('a', 'z') = " << maxValue('a', 'z') << endl;

    string s1 = "apple", s2 = "banana";
    cout << "  max(\"apple\", \"banana\") = " << maxValue(s1, s2) << endl;
    cout << endl;

    // swap 테스트
    int a = 10, b = 20;
    cout << "  swap 전: a=" << a << ", b=" << b << endl;
    mySwap(a, b);
    cout << "  swap 후: a=" << a << ", b=" << b << endl;
    cout << endl;

    // --- 2. 다중 타입 매개변수 ---
    cout << "--- [2] 다중 타입 매개변수 ---" << endl;
    printPair("학번-이름", 20230001, "김철수");
    printPair("좌표", 3.14, 2.72);
    printPair("성적", "수학", 95);

    // auto 반환 타입
    auto result1 = add(3, 4.5);     // int + double → double
    auto result2 = add(10, 20);     // int + int → int
    cout << "  add(3, 4.5) = " << result1 << " (타입: double)" << endl;
    cout << "  add(10, 20) = " << result2 << " (타입: int)" << endl;
    cout << endl;

    // --- 3. 배열 처리 ---
    cout << "--- [3] 배열 처리 템플릿 ---" << endl;
    int nums[] = {5, 2, 8, 1, 9, 3, 7};
    double scores[] = {95.5, 88.0, 76.3, 92.1};

    cout << "  정수 배열: ";
    printArray(nums);
    cout << "  실수 배열: ";
    printArray(scores);

    auto [minN, maxN] = findMinMax(nums);
    cout << "  정수 최솟값: " << minN << ", 최댓값: " << maxN << endl;

    auto [minS, maxS] = findMinMax(scores);
    cout << "  실수 최솟값: " << minS << ", 최댓값: " << maxS << endl;

    // vector 합계
    vector<int> vec1 = {1, 2, 3, 4, 5};
    vector<double> vec2 = {1.1, 2.2, 3.3};
    cout << "  vector<int> 합계: " << sumVector(vec1) << endl;
    cout << "  vector<double> 합계: " << sumVector(vec2) << endl;
    cout << endl;

    // --- 4. 템플릿 특수화 ---
    cout << "--- [4] 템플릿 특수화 ---" << endl;
    printFormatted("정수", 42);
    printFormatted("실수", 3.14);
    printFormatted("참/거짓", true);       // bool 특수화
    printFormatted("참/거짓", false);      // bool 특수화
    printFormatted("문자", 'A');            // char 특수화
    printFormatted("문자열", string("안녕"));
    cout << endl;

    // --- 5. 가변 인자 템플릿 ---
    cout << "--- [5] 가변 인자 템플릿 ---" << endl;
    cout << "  printAll: ";
    printAll(1, 2.5, "hello", 'A', true);
    cout << "  printAll: ";
    printAll("이름", ":", "김철수");
    cout << endl;

    // --- 6. if constexpr ---
    cout << "--- [6] 타입별 조건부 처리 ---" << endl;
    cout << "  " << describeType(42) << endl;
    cout << "  " << describeType(3.14) << endl;
    cout << "  " << describeType(100L) << endl;
    cout << endl;

    cout << "--- 완료 ---" << endl;
    return 0;
}
