// call_by_ref.cpp - 참조에 의한 전달 예제
// 컴파일: g++ -std=c++17 -Wall call_by_ref.cpp -o call_by_ref

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ===== 예제 1: 세 가지 전달 방식 비교 =====

// 값에 의한 전달 (원본 변경 불가)
void addTenByValue(int x) {
    x += 10;
    cout << "  함수 내부 x = " << x << endl;
}

// 주소에 의한 전달 (C 스타일, 원본 변경 가능)
void addTenByAddress(int* p) {
    *p += 10;
    cout << "  함수 내부 *p = " << *p << endl;
}

// 참조에 의한 전달 (C++ 스타일, 원본 변경 가능)
void addTenByReference(int& ref) {
    ref += 10;
    cout << "  함수 내부 ref = " << ref << endl;
}

// ===== 예제 2: swap 함수 =====

// C 스타일 swap (포인터 사용)
void swapC(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// C++ 스타일 swap (참조 사용) - 더 깔끔하다
void swapCpp(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

// ===== 예제 3: 여러 값 반환 (참조 매개변수 활용) =====

// 배열의 최대값, 최소값, 평균을 동시에 구하는 함수
void getStats(const vector<int>& data,  // 입력: const 참조 (읽기 전용)
              int& outMax,                // 출력: 참조로 결과 전달
              int& outMin,
              double& outAvg) {
    outMax = data[0];
    outMin = data[0];
    int sum = 0;

    for (const auto& val : data) {
        if (val > outMax) outMax = val;
        if (val < outMin) outMin = val;
        sum += val;
    }
    outAvg = static_cast<double>(sum) / data.size();
}

// ===== 예제 4: const 참조로 큰 객체 전달 =====

// 비효율적: string이 복사됨
void printInfoCopy(string info) {
    cout << "  (복사) " << info << endl;
}

// 효율적: 복사 없이 참조로 전달, const로 변경 방지
void printInfoRef(const string& info) {
    cout << "  (참조) " << info << endl;
}

int main() {
    // 예제 1: 세 가지 전달 방식
    cout << "===== 세 가지 전달 방식 비교 =====" << endl;

    int num1 = 10, num2 = 10, num3 = 10;

    cout << "값에 의한 전달:" << endl;
    addTenByValue(num1);
    cout << "  호출 후 num1 = " << num1 << " (변경 안 됨)" << endl;

    cout << "\n주소에 의한 전달:" << endl;
    addTenByAddress(&num2);
    cout << "  호출 후 num2 = " << num2 << " (변경됨)" << endl;

    cout << "\n참조에 의한 전달:" << endl;
    addTenByReference(num3);
    cout << "  호출 후 num3 = " << num3 << " (변경됨)" << endl;

    // 예제 2: swap
    cout << "\n===== swap 비교 =====" << endl;

    int a = 10, b = 20;
    cout << "교환 전: a=" << a << ", b=" << b << endl;
    swapC(&a, &b);  // C 스타일: 주소 전달
    cout << "C 스타일 교환 후: a=" << a << ", b=" << b << endl;

    swapCpp(a, b);  // C++ 스타일: 참조 전달
    cout << "C++ 스타일 교환 후: a=" << a << ", b=" << b << endl;

    // 예제 3: 여러 값 반환
    cout << "\n===== 여러 값 반환 =====" << endl;

    vector<int> scores = {78, 92, 65, 88, 45, 99, 73};
    int maxVal, minVal;
    double avg;

    getStats(scores, maxVal, minVal, avg);

    cout << "최대값: " << maxVal << endl;
    cout << "최소값: " << minVal << endl;
    cout << "평균: " << avg << endl;

    // 예제 4: const 참조
    cout << "\n===== const 참조 전달 =====" << endl;
    string longText = "이것은 매우 긴 문자열입니다. "
                      "참조로 전달하면 복사 비용을 절약할 수 있습니다.";

    printInfoCopy(longText);  // 문자열 전체가 복사됨
    printInfoRef(longText);   // 참조만 전달, 복사 없음

    return 0;
}
