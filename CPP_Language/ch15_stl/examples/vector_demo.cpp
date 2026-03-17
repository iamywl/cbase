/**
 * Chapter 15 - 예제 1: vector 완전 정복
 *
 * STL vector의 다양한 기능을 학생 성적 관리로 배운다.
 * - 생성, 추가, 삭제, 접근
 * - 반복자 활용
 * - 알고리즘과 함께 사용
 * - 2차원 벡터
 *
 * 컴파일: g++ -std=c++17 -o vector_demo vector_demo.cpp
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>      // accumulate
#include <iomanip>      // setprecision
using namespace std;

// 학생 구조체
struct Student {
    string name;
    int id;
    vector<int> scores;  // 과목별 성적

    // 평균 계산
    double getAverage() const {
        if (scores.empty()) return 0.0;
        return static_cast<double>(
            accumulate(scores.begin(), scores.end(), 0)) / scores.size();
    }

    // 출력
    friend ostream& operator<<(ostream& os, const Student& s) {
        os << "[" << s.id << "] " << s.name << " - 평균: "
           << fixed << setprecision(1) << s.getAverage();
        return os;
    }
};

int main() {
    cout << "========================================" << endl;
    cout << "         vector 데모 프로그램" << endl;
    cout << "========================================\n" << endl;

    // --- 1. 다양한 생성 방법 ---
    cout << "--- [1] vector 생성 ---" << endl;
    vector<int> v1;                    // 빈 벡터
    vector<int> v2(5);                 // 크기 5, 모두 0
    vector<int> v3(5, 10);             // 크기 5, 모두 10
    vector<int> v4 = {1, 2, 3, 4, 5};  // 초기화 리스트
    vector<int> v5(v4);                // 복사 생성

    auto printVec = [](const string& label, const vector<int>& v) {
        cout << "  " << label << " [크기:" << v.size()
             << ", 용량:" << v.capacity() << "]: ";
        for (const auto& val : v) cout << val << " ";
        cout << endl;
    };

    printVec("v1(빈)", v1);
    printVec("v2(5개 0)", v2);
    printVec("v3(5개 10)", v3);
    printVec("v4(초기화)", v4);
    printVec("v5(복사)", v5);
    cout << endl;

    // --- 2. 요소 추가/삭제 ---
    cout << "--- [2] 추가/삭제 ---" << endl;
    vector<int> nums;

    // push_back: 뒤에 추가
    for (int i = 1; i <= 5; i++) {
        nums.push_back(i * 10);
    }
    printVec("push_back 후", nums);

    // insert: 특정 위치에 삽입
    nums.insert(nums.begin() + 2, 99);  // 인덱스 2에 99 삽입
    printVec("insert(2, 99)", nums);

    // erase: 특정 위치 삭제
    nums.erase(nums.begin() + 1);  // 인덱스 1 삭제
    printVec("erase(1)", nums);

    // pop_back: 뒤에서 삭제
    nums.pop_back();
    printVec("pop_back 후", nums);

    // clear: 모두 삭제
    nums.clear();
    printVec("clear 후", nums);
    cout << endl;

    // --- 3. 접근 방법 ---
    cout << "--- [3] 요소 접근 ---" << endl;
    vector<int> data = {10, 20, 30, 40, 50};

    cout << "  data[0] = " << data[0] << endl;
    cout << "  data.at(2) = " << data.at(2) << " (범위 검사O)" << endl;
    cout << "  data.front() = " << data.front() << endl;
    cout << "  data.back() = " << data.back() << endl;

    // at()의 범위 검사
    try {
        cout << "  data.at(10) = ";
        cout << data.at(10) << endl;
    } catch (const out_of_range& e) {
        cout << "범위 초과 오류! " << e.what() << endl;
    }
    cout << endl;

    // --- 4. 반복자 순회 ---
    cout << "--- [4] 반복자 ---" << endl;
    vector<string> fruits = {"사과", "바나나", "체리", "포도", "키위"};

    // 정방향
    cout << "  정방향: ";
    for (auto it = fruits.begin(); it != fruits.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;

    // 역방향
    cout << "  역방향: ";
    for (auto rit = fruits.rbegin(); rit != fruits.rend(); ++rit) {
        cout << *rit << " ";
    }
    cout << endl;

    // 범위 기반 for
    cout << "  범위 기반: ";
    for (const auto& f : fruits) {
        cout << f << " ";
    }
    cout << "\n" << endl;

    // --- 5. 정렬과 검색 ---
    cout << "--- [5] 정렬과 검색 ---" << endl;
    vector<int> scores = {78, 95, 62, 88, 45, 100, 73, 91};

    cout << "  원본: ";
    for (int s : scores) cout << s << " ";
    cout << endl;

    // 오름차순 정렬
    sort(scores.begin(), scores.end());
    cout << "  오름차순: ";
    for (int s : scores) cout << s << " ";
    cout << endl;

    // 내림차순 정렬
    sort(scores.begin(), scores.end(), greater<int>());
    cout << "  내림차순: ";
    for (int s : scores) cout << s << " ";
    cout << endl;

    // 검색
    sort(scores.begin(), scores.end());  // 이진 검색 전 정렬 필요
    bool found = binary_search(scores.begin(), scores.end(), 88);
    cout << "  88 검색: " << (found ? "찾음" : "없음") << endl;

    auto it = find(scores.begin(), scores.end(), 95);
    if (it != scores.end()) {
        cout << "  95 위치: 인덱스 " << (it - scores.begin()) << endl;
    }
    cout << endl;

    // --- 6. 알고리즘 활용 ---
    cout << "--- [6] 알고리즘 ---" << endl;
    vector<int> numbers = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3};

    cout << "  원본: ";
    for (int n : numbers) cout << n << " ";
    cout << endl;

    // 합계, 최소, 최대
    int sum = accumulate(numbers.begin(), numbers.end(), 0);
    auto [minIt, maxIt] = minmax_element(numbers.begin(), numbers.end());
    cout << "  합계: " << sum << endl;
    cout << "  최소: " << *minIt << ", 최대: " << *maxIt << endl;

    // 개수 세기
    int count5 = count(numbers.begin(), numbers.end(), 5);
    cout << "  5의 개수: " << count5 << endl;

    // 중복 제거
    sort(numbers.begin(), numbers.end());
    numbers.erase(unique(numbers.begin(), numbers.end()), numbers.end());
    cout << "  중복 제거: ";
    for (int n : numbers) cout << n << " ";
    cout << endl;

    // 조건부 검사
    bool allPositive = all_of(numbers.begin(), numbers.end(),
                              [](int x) { return x > 0; });
    cout << "  모두 양수? " << (allPositive ? "예" : "아니오") << endl;
    cout << endl;

    // --- 7. 학생 성적 관리 ---
    cout << "--- [7] 학생 성적 관리 ---" << endl;
    vector<Student> students = {
        {"김철수", 1, {95, 88, 76}},
        {"이영희", 2, {100, 92, 98}},
        {"박민수", 3, {70, 65, 80}},
        {"정수진", 4, {88, 91, 85}},
        {"홍길동", 5, {55, 60, 72}}
    };

    // 전체 출력
    cout << "  [학생 목록]" << endl;
    for (const auto& s : students) {
        cout << "    " << s << endl;
    }

    // 평균 기준 정렬 (내림차순)
    sort(students.begin(), students.end(),
         [](const Student& a, const Student& b) {
             return a.getAverage() > b.getAverage();
         });

    cout << "\n  [성적순 정렬]" << endl;
    for (size_t i = 0; i < students.size(); i++) {
        cout << "    " << (i + 1) << "등: " << students[i] << endl;
    }

    // 80점 이상 학생
    cout << "\n  [평균 80점 이상]" << endl;
    for_each(students.begin(), students.end(), [](const Student& s) {
        if (s.getAverage() >= 80.0) {
            cout << "    " << s << endl;
        }
    });

    // 전체 평균
    double totalAvg = 0;
    for (const auto& s : students) totalAvg += s.getAverage();
    totalAvg /= students.size();
    cout << "\n  전체 평균: " << fixed << setprecision(1) << totalAvg << endl;
    cout << endl;

    // --- 8. 2차원 벡터 ---
    cout << "--- [8] 2차원 벡터 ---" << endl;
    // 3x4 행렬
    vector<vector<int>> matrix(3, vector<int>(4, 0));

    // 값 설정
    int val = 1;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            matrix[i][j] = val++;
        }
    }

    // 출력
    cout << "  3x4 행렬:" << endl;
    for (const auto& row : matrix) {
        cout << "    ";
        for (int v : row) {
            cout << setw(3) << v << " ";
        }
        cout << endl;
    }

    cout << "\n--- 완료 ---" << endl;
    return 0;
}
