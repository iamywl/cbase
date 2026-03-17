// vector_demo.cpp - std::vector 사용 예제
// 컴파일: g++ -std=c++17 -Wall vector_demo.cpp -o vector_demo

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>  // sort, find 등

using namespace std;

int main() {
    // ===== 1. 벡터 생성 및 초기화 =====
    cout << "===== 벡터 생성 =====" << endl;

    vector<int> v1;                      // 빈 벡터
    vector<int> v2 = {10, 20, 30, 40};   // 초기화 리스트
    vector<int> v3(5, 0);                // 크기 5, 모두 0
    vector<int> v4(v2);                  // v2를 복사

    cout << "v2: ";
    for (const auto& val : v2) cout << val << " ";
    cout << "(크기: " << v2.size() << ")" << endl;

    cout << "v3: ";
    for (const auto& val : v3) cout << val << " ";
    cout << "(크기: " << v3.size() << ")" << endl;

    // ===== 2. 요소 추가 =====
    cout << "\n===== 요소 추가 (push_back) =====" << endl;

    vector<string> fruits;
    fruits.push_back("사과");
    fruits.push_back("바나나");
    fruits.push_back("딸기");
    fruits.push_back("포도");

    cout << "과일 목록: ";
    for (const auto& f : fruits) cout << f << " ";
    cout << endl;
    cout << "개수: " << fruits.size() << endl;

    // ===== 3. 요소 접근 =====
    cout << "\n===== 요소 접근 =====" << endl;

    cout << "첫 번째: " << fruits.front() << endl;
    cout << "마지막: " << fruits.back() << endl;
    cout << "인덱스 2: " << fruits[2] << endl;
    cout << "at(2): " << fruits.at(2) << " (범위 검사)" << endl;

    // ===== 4. 요소 수정 =====
    cout << "\n===== 요소 수정 =====" << endl;

    fruits[1] = "망고";  // "바나나" → "망고"
    cout << "수정 후: ";
    for (const auto& f : fruits) cout << f << " ";
    cout << endl;

    // ===== 5. 요소 삭제 =====
    cout << "\n===== 요소 삭제 =====" << endl;

    fruits.pop_back();  // 마지막 요소 삭제
    cout << "pop_back 후: ";
    for (const auto& f : fruits) cout << f << " ";
    cout << endl;

    fruits.erase(fruits.begin());  // 첫 번째 요소 삭제
    cout << "erase(begin) 후: ";
    for (const auto& f : fruits) cout << f << " ";
    cout << endl;

    // ===== 6. 정수 벡터 활용: 성적 관리 =====
    cout << "\n===== 성적 관리 시스템 =====" << endl;

    vector<int> scores = {78, 92, 65, 88, 95, 73, 81, 67, 90, 85};

    // 합계와 평균
    int sum = 0;
    for (const auto& s : scores) {
        sum += s;
    }
    double avg = static_cast<double>(sum) / scores.size();
    cout << "학생 수: " << scores.size() << endl;
    cout << "합계: " << sum << endl;
    cout << "평균: " << avg << endl;

    // 정렬
    sort(scores.begin(), scores.end());  // 오름차순 정렬
    cout << "오름차순: ";
    for (const auto& s : scores) cout << s << " ";
    cout << endl;

    sort(scores.begin(), scores.end(), greater<int>());  // 내림차순
    cout << "내림차순: ";
    for (const auto& s : scores) cout << s << " ";
    cout << endl;

    cout << "최고점: " << scores.front() << endl;
    cout << "최저점: " << scores.back() << endl;

    // 특정 점수 검색
    auto it = find(scores.begin(), scores.end(), 88);
    if (it != scores.end()) {
        cout << "88점 학생이 존재합니다." << endl;
    }

    // ===== 7. 2차원 벡터 =====
    cout << "\n===== 2차원 벡터 =====" << endl;

    // 3x4 행렬 생성
    vector<vector<int>> matrix(3, vector<int>(4, 0));

    // 값 채우기
    int value = 1;
    for (auto& row : matrix) {
        for (auto& elem : row) {
            elem = value++;
        }
    }

    // 출력
    cout << "3x4 행렬:" << endl;
    for (const auto& row : matrix) {
        for (const auto& elem : row) {
            cout << elem << "\t";
        }
        cout << endl;
    }

    // ===== 8. 크기 관련 함수 =====
    cout << "\n===== 크기 정보 =====" << endl;

    vector<int> data;
    cout << "초기 - size: " << data.size()
         << ", capacity: " << data.capacity()
         << ", empty: " << (data.empty() ? "예" : "아니오") << endl;

    for (int i = 0; i < 10; i++) {
        data.push_back(i);
    }
    cout << "10개 추가 후 - size: " << data.size()
         << ", capacity: " << data.capacity() << endl;

    data.clear();
    cout << "clear 후 - size: " << data.size()
         << ", capacity: " << data.capacity() << endl;

    return 0;
}
