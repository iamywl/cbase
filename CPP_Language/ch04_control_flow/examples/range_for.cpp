// range_for.cpp - 범위 기반 for문 예제
// 컴파일: g++ -std=c++17 -Wall range_for.cpp -o range_for

#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    // ===== 1. 배열에서의 범위 기반 for =====
    cout << "===== 배열 순회 =====" << endl;
    int numbers[] = {10, 20, 30, 40, 50};

    // 값 복사로 순회
    cout << "배열 요소: ";
    for (int num : numbers) {
        cout << num << " ";
    }
    cout << endl;

    // ===== 2. auto 사용 =====
    cout << "\n===== auto 사용 =====" << endl;
    double scores[] = {95.5, 87.3, 72.1, 100.0, 63.8};

    double sum = 0.0;
    for (auto score : scores) {
        sum += score;
    }
    cout << "점수 합계: " << sum << endl;
    cout << "점수 평균: " << sum / 5 << endl;

    // ===== 3. 참조로 요소 수정 =====
    cout << "\n===== 참조로 요소 수정 =====" << endl;
    int values[] = {1, 2, 3, 4, 5};

    cout << "변경 전: ";
    for (auto v : values) cout << v << " ";
    cout << endl;

    // int&로 참조하여 원본 수정
    for (auto& v : values) {
        v *= 10;  // 각 요소를 10배로 변경
    }

    cout << "변경 후: ";
    for (const auto& v : values) cout << v << " ";
    cout << endl;

    // ===== 4. 문자열 순회 =====
    cout << "\n===== 문자열 순회 =====" << endl;
    string word = "C++ Programming";

    // 각 문자 출력
    cout << "문자별 출력: ";
    for (char c : word) {
        cout << "[" << c << "]";
    }
    cout << endl;

    // 대문자 개수 세기
    int upperCount = 0;
    for (const auto& c : word) {
        if (c >= 'A' && c <= 'Z') {
            upperCount++;
        }
    }
    cout << "대문자 개수: " << upperCount << endl;

    // ===== 5. 벡터에서의 사용 =====
    cout << "\n===== 벡터 순회 =====" << endl;
    vector<string> fruits = {"사과", "바나나", "딸기", "포도", "수박"};

    cout << "과일 목록:" << endl;
    int index = 1;
    for (const auto& fruit : fruits) {
        cout << "  " << index++ << ". " << fruit << endl;
    }

    // ===== 6. 초기화 리스트에서 바로 사용 =====
    cout << "\n===== 초기화 리스트 =====" << endl;
    cout << "짝수: ";
    for (int n : {2, 4, 6, 8, 10}) {
        cout << n << " ";
    }
    cout << endl;

    // ===== 7. 중첩 범위 기반 for =====
    cout << "\n===== 2차원 배열 순회 =====" << endl;
    int matrix[][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    for (const auto& row : matrix) {
        for (const auto& elem : row) {
            cout << elem << "\t";
        }
        cout << endl;
    }

    // ===== 8. C++17: if문 초기화 구문과 함께 =====
    cout << "\n===== 합격자 필터링 =====" << endl;
    vector<int> testScores = {45, 78, 92, 33, 88, 67, 55, 95};

    cout << "60점 이상 합격자 점수: ";
    for (const auto& s : testScores) {
        if (s >= 60) {
            cout << s << " ";
        }
    }
    cout << endl;

    return 0;
}
