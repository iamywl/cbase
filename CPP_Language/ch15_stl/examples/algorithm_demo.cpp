/**
 * Chapter 15 - 예제 3: STL 알고리즘 종합
 *
 * <algorithm> 헤더의 주요 함수들을 실습한다.
 * - 정렬: sort, stable_sort, partial_sort
 * - 검색: find, find_if, binary_search, lower_bound
 * - 변환: transform, replace, remove_if
 * - 집계: count, accumulate, min/max_element
 * - 집합: set_union, set_intersection
 * - 람다식 활용
 *
 * 컴파일: g++ -std=c++17 -o algorithm_demo algorithm_demo.cpp
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>
#include <iomanip>
#include <random>
#include <set>
using namespace std;

// 벡터 출력 헬퍼
template<typename T>
void printVec(const string& label, const vector<T>& v) {
    cout << "  " << label << ": ";
    for (const auto& val : v) cout << val << " ";
    cout << endl;
}

// 학생 구조체
struct Student {
    string name;
    int score;
    int grade;   // 학년

    friend ostream& operator<<(ostream& os, const Student& s) {
        os << s.name << "(" << s.score << ")";
        return os;
    }
};

int main() {
    cout << "========================================" << endl;
    cout << "      STL 알고리즘 종합 데모" << endl;
    cout << "========================================\n" << endl;

    // ====================================================
    // 1. 정렬 알고리즘
    // ====================================================
    cout << "=== [1] 정렬 ===" << endl;

    vector<int> nums = {38, 27, 43, 3, 9, 82, 10};
    printVec("원본", nums);

    // sort: 기본 오름차순
    sort(nums.begin(), nums.end());
    printVec("오름차순", nums);

    // sort: 내림차순
    sort(nums.begin(), nums.end(), greater<int>());
    printVec("내림차순", nums);

    // partial_sort: 상위 3개만 정렬
    vector<int> data = {50, 30, 80, 10, 90, 20, 70, 40, 60};
    partial_sort(data.begin(), data.begin() + 3, data.end());
    printVec("partial(상위3)", data);

    // 사용자 정의 정렬
    vector<Student> students = {
        {"김철수", 95, 2}, {"이영희", 88, 1}, {"박민수", 95, 3},
        {"정수진", 88, 2}, {"홍길동", 76, 1}
    };

    // stable_sort: 같은 값의 원래 순서 유지
    stable_sort(students.begin(), students.end(),
        [](const Student& a, const Student& b) {
            return a.score > b.score;
        });

    cout << "  성적순 (stable): ";
    for (const auto& s : students) cout << s << " ";
    cout << "\n" << endl;

    // ====================================================
    // 2. 검색 알고리즘
    // ====================================================
    cout << "=== [2] 검색 ===" << endl;

    vector<int> sorted = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};

    // find: 선형 검색
    auto it = find(sorted.begin(), sorted.end(), 50);
    if (it != sorted.end()) {
        cout << "  find(50): 인덱스 " << (it - sorted.begin()) << endl;
    }

    // find_if: 조건에 맞는 첫 요소
    auto it2 = find_if(sorted.begin(), sorted.end(),
        [](int x) { return x > 55; });
    if (it2 != sorted.end()) {
        cout << "  find_if(>55): " << *it2 << endl;
    }

    // binary_search: 이진 검색 (정렬 필수)
    cout << "  binary_search(70): "
         << (binary_search(sorted.begin(), sorted.end(), 70) ? "찾음" : "없음") << endl;
    cout << "  binary_search(75): "
         << (binary_search(sorted.begin(), sorted.end(), 75) ? "찾음" : "없음") << endl;

    // lower_bound / upper_bound
    auto lb = lower_bound(sorted.begin(), sorted.end(), 45);
    cout << "  lower_bound(45): " << *lb << " (45 이상인 첫 요소)" << endl;
    cout << endl;

    // ====================================================
    // 3. 개수/집계 알고리즘
    // ====================================================
    cout << "=== [3] 집계 ===" << endl;

    vector<int> grades = {95, 88, 76, 92, 100, 65, 78, 85, 91, 73};
    printVec("성적", grades);

    // count / count_if
    int count90 = count_if(grades.begin(), grades.end(),
        [](int x) { return x >= 90; });
    cout << "  90점 이상: " << count90 << "명" << endl;

    int countFail = count_if(grades.begin(), grades.end(),
        [](int x) { return x < 70; });
    cout << "  70점 미만: " << countFail << "명" << endl;

    // accumulate: 합계
    int sum = accumulate(grades.begin(), grades.end(), 0);
    cout << "  합계: " << sum << endl;
    cout << "  평균: " << fixed << setprecision(1)
         << static_cast<double>(sum) / grades.size() << endl;

    // min/max_element
    auto [minIt, maxIt] = minmax_element(grades.begin(), grades.end());
    cout << "  최저: " << *minIt << ", 최고: " << *maxIt << endl;

    // all_of, any_of, none_of
    cout << "  모두 60점 이상? "
         << (all_of(grades.begin(), grades.end(), [](int x) { return x >= 60; })
             ? "예" : "아니오") << endl;
    cout << "  100점 있음? "
         << (any_of(grades.begin(), grades.end(), [](int x) { return x == 100; })
             ? "예" : "아니오") << endl;
    cout << endl;

    // ====================================================
    // 4. 변환 알고리즘
    // ====================================================
    cout << "=== [4] 변환 ===" << endl;

    vector<int> original = {1, 2, 3, 4, 5};

    // transform: 각 요소 변환
    vector<int> squared(original.size());
    transform(original.begin(), original.end(), squared.begin(),
        [](int x) { return x * x; });
    printVec("원본", original);
    printVec("제곱", squared);

    // for_each: 각 요소에 함수 적용
    cout << "  2배: ";
    vector<int> doubled = original;
    for_each(doubled.begin(), doubled.end(), [](int& x) { x *= 2; });
    for (int x : doubled) cout << x << " ";
    cout << endl;

    // replace: 값 교체
    vector<int> replaceTest = {1, 2, 3, 2, 1, 2, 3};
    replace(replaceTest.begin(), replaceTest.end(), 2, 99);
    printVec("replace(2→99)", replaceTest);

    // remove_if + erase: 조건부 삭제
    vector<int> removeTest = {1, -2, 3, -4, 5, -6, 7};
    printVec("삭제 전", removeTest);
    removeTest.erase(
        remove_if(removeTest.begin(), removeTest.end(),
            [](int x) { return x < 0; }),  // 음수 제거
        removeTest.end()
    );
    printVec("음수 제거", removeTest);
    cout << endl;

    // ====================================================
    // 5. 순서 변경 알고리즘
    // ====================================================
    cout << "=== [5] 순서 변경 ===" << endl;

    vector<int> seq = {1, 2, 3, 4, 5, 6, 7, 8};

    // reverse: 뒤집기
    reverse(seq.begin(), seq.end());
    printVec("reverse", seq);

    // rotate: 회전
    seq = {1, 2, 3, 4, 5};
    rotate(seq.begin(), seq.begin() + 2, seq.end());
    printVec("rotate(2)", seq);  // 3 4 5 1 2

    // shuffle: 무작위 섞기
    seq = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    random_device rd;
    mt19937 gen(rd());
    shuffle(seq.begin(), seq.end(), gen);
    printVec("shuffle", seq);

    // unique: 연속 중복 제거
    vector<int> dups = {1, 1, 2, 2, 3, 3, 3, 4, 4, 5};
    dups.erase(unique(dups.begin(), dups.end()), dups.end());
    printVec("unique", dups);
    cout << endl;

    // ====================================================
    // 6. 집합 연산
    // ====================================================
    cout << "=== [6] 집합 연산 ===" << endl;

    vector<int> setA = {1, 2, 3, 4, 5};
    vector<int> setB = {3, 4, 5, 6, 7};
    printVec("집합 A", setA);
    printVec("집합 B", setB);

    // 합집합
    vector<int> unionSet;
    set_union(setA.begin(), setA.end(), setB.begin(), setB.end(),
              back_inserter(unionSet));
    printVec("A ∪ B (합집합)", unionSet);

    // 교집합
    vector<int> interSet;
    set_intersection(setA.begin(), setA.end(), setB.begin(), setB.end(),
                     back_inserter(interSet));
    printVec("A ∩ B (교집합)", interSet);

    // 차집합
    vector<int> diffSet;
    set_difference(setA.begin(), setA.end(), setB.begin(), setB.end(),
                   back_inserter(diffSet));
    printVec("A - B (차집합)", diffSet);
    cout << endl;

    // ====================================================
    // 7. 실전 예제: 성적 분석 시스템
    // ====================================================
    cout << "=== [7] 성적 분석 시스템 ===" << endl;
    vector<int> examScores = {72, 85, 91, 68, 95, 55, 78, 100, 82, 63,
                              88, 76, 94, 60, 87, 73, 99, 81, 66, 90};

    cout << "  학생 수: " << examScores.size() << "명" << endl;

    // 통계
    sort(examScores.begin(), examScores.end());
    int total = accumulate(examScores.begin(), examScores.end(), 0);
    double avg = static_cast<double>(total) / examScores.size();

    cout << "  평균: " << fixed << setprecision(1) << avg << "점" << endl;
    cout << "  중앙값: " << examScores[examScores.size() / 2] << "점" << endl;
    cout << "  최저: " << examScores.front() << "점" << endl;
    cout << "  최고: " << examScores.back() << "점" << endl;

    // 학점 분포
    int gradeA = count_if(examScores.begin(), examScores.end(),
                          [](int x) { return x >= 90; });
    int gradeB = count_if(examScores.begin(), examScores.end(),
                          [](int x) { return x >= 80 && x < 90; });
    int gradeC = count_if(examScores.begin(), examScores.end(),
                          [](int x) { return x >= 70 && x < 80; });
    int gradeD = count_if(examScores.begin(), examScores.end(),
                          [](int x) { return x >= 60 && x < 70; });
    int gradeF = count_if(examScores.begin(), examScores.end(),
                          [](int x) { return x < 60; });

    cout << "\n  [학점 분포]" << endl;
    cout << "  A (90~): ";
    for (int i = 0; i < gradeA; i++) cout << "■";
    cout << " " << gradeA << "명" << endl;
    cout << "  B (80~): ";
    for (int i = 0; i < gradeB; i++) cout << "■";
    cout << " " << gradeB << "명" << endl;
    cout << "  C (70~): ";
    for (int i = 0; i < gradeC; i++) cout << "■";
    cout << " " << gradeC << "명" << endl;
    cout << "  D (60~): ";
    for (int i = 0; i < gradeD; i++) cout << "■";
    cout << " " << gradeD << "명" << endl;
    cout << "  F (~59): ";
    for (int i = 0; i < gradeF; i++) cout << "■";
    cout << " " << gradeF << "명" << endl;

    cout << "\n--- 완료 ---" << endl;
    return 0;
}
