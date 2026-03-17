/**
 * Chapter 15 - 예제 2: map 데모
 *
 * map을 사용한 단어 사전과 성적 관리를 구현한다.
 * - map 기본 연산 (삽입, 검색, 삭제)
 * - 순회와 정렬
 * - multimap, unordered_map 비교
 * - 실용적인 활용 예제 (단어 빈도 분석)
 *
 * 컴파일: g++ -std=c++17 -o map_demo map_demo.cpp
 */

#include <iostream>
#include <map>
#include <unordered_map>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <numeric>      // accumulate
using namespace std;

int main() {
    cout << "========================================" << endl;
    cout << "          map 데모 프로그램" << endl;
    cout << "========================================\n" << endl;

    // --- 1. 기본 map 사용 ---
    cout << "--- [1] 기본 map (학생 성적) ---" << endl;
    map<string, int> scores;

    // 삽입 방법 3가지
    scores["김철수"] = 95;                      // [] 연산자
    scores.insert({"이영희", 88});              // insert (C++11)
    scores.insert(make_pair("박민수", 92));     // make_pair
    scores.emplace("정수진", 100);              // emplace (가장 효율적)
    scores["홍길동"] = 76;

    // 출력 (키 기준 자동 정렬: 가나다순)
    cout << "  [성적표] (자동 정렬됨)" << endl;
    for (const auto& [name, score] : scores) {   // 구조적 바인딩 (C++17)
        cout << "    " << name << ": " << score << "점" << endl;
    }
    cout << endl;

    // --- 2. 검색 ---
    cout << "--- [2] 검색 ---" << endl;

    // 방법 1: find()
    string target = "이영희";
    auto it = scores.find(target);
    if (it != scores.end()) {
        cout << "  find: " << it->first << " = " << it->second << "점" << endl;
    }

    // 방법 2: count() (존재 여부만 확인)
    cout << "  count(\"홍길동\"): " << scores.count("홍길동") << " (존재)" << endl;
    cout << "  count(\"강감찬\"): " << scores.count("강감찬") << " (없음)" << endl;

    // 방법 3: [] 연산자 (주의: 없으면 기본값 0으로 생성됨!)
    // cout << scores["없는사람"];  // 0이 출력되고 "없는사람" 키가 생성됨!

    // 안전한 접근: contains() (C++20) 또는 find()
    cout << endl;

    // --- 3. 수정과 삭제 ---
    cout << "--- [3] 수정/삭제 ---" << endl;
    scores["김철수"] = 97;   // 기존 값 수정
    cout << "  김철수 성적 수정: " << scores["김철수"] << "점" << endl;

    scores.erase("홍길동");  // 키로 삭제
    cout << "  홍길동 삭제 후 크기: " << scores.size() << endl;
    cout << endl;

    // --- 4. 성적 통계 ---
    cout << "--- [4] 성적 통계 ---" << endl;
    int total = 0;
    int maxScore = 0;
    string topStudent;

    for (const auto& [name, score] : scores) {
        total += score;
        if (score > maxScore) {
            maxScore = score;
            topStudent = name;
        }
    }

    cout << "  총 학생 수: " << scores.size() << "명" << endl;
    cout << "  평균 성적: " << fixed << setprecision(1)
         << static_cast<double>(total) / scores.size() << "점" << endl;
    cout << "  최고 성적: " << topStudent << " (" << maxScore << "점)" << endl;
    cout << endl;

    // --- 5. 성적순 정렬 (값 기준) ---
    cout << "--- [5] 성적순 정렬 ---" << endl;
    // map은 키 기준 정렬이므로, 값 기준 정렬은 vector로 변환
    vector<pair<string, int>> sorted_scores(scores.begin(), scores.end());
    sort(sorted_scores.begin(), sorted_scores.end(),
         [](const auto& a, const auto& b) {
             return a.second > b.second;  // 성적 내림차순
         });

    int rank = 1;
    for (const auto& [name, score] : sorted_scores) {
        cout << "    " << rank++ << "등: " << name << " - " << score << "점" << endl;
    }
    cout << endl;

    // --- 6. 단어 빈도 분석 ---
    cout << "--- [6] 단어 빈도 분석 ---" << endl;
    string text = "나는 오늘 학교에 갔다 학교에서 공부를 했다 "
                  "오늘 날씨가 좋았다 학교 앞에서 친구를 만났다 "
                  "오늘은 좋은 하루였다 오늘 저녁은 맛있었다";

    cout << "  원문: " << text << "\n" << endl;

    map<string, int> wordCount;
    istringstream iss(text);
    string word;
    while (iss >> word) {
        wordCount[word]++;
    }

    // 빈도순 정렬
    vector<pair<string, int>> sortedWords(wordCount.begin(), wordCount.end());
    sort(sortedWords.begin(), sortedWords.end(),
         [](const auto& a, const auto& b) {
             return a.second > b.second;
         });

    cout << "  [단어 빈도]" << endl;
    for (const auto& [w, cnt] : sortedWords) {
        cout << "    " << setw(8) << left << w << " : ";
        for (int i = 0; i < cnt; i++) cout << "■";
        cout << " (" << cnt << "회)" << endl;
    }
    cout << endl;

    // --- 7. map<string, vector<int>> (과목별 성적) ---
    cout << "--- [7] 과목별 성적 관리 ---" << endl;
    map<string, vector<int>> subjectScores;

    subjectScores["수학"] = {95, 88, 76, 92, 100};
    subjectScores["영어"] = {80, 92, 85, 78, 95};
    subjectScores["과학"] = {90, 85, 88, 95, 82};
    subjectScores["국어"] = {88, 92, 78, 85, 90};

    for (const auto& [subject, grades] : subjectScores) {
        double avg = static_cast<double>(
            accumulate(grades.begin(), grades.end(), 0)) / grades.size();
        auto [minIt, maxIt] = minmax_element(grades.begin(), grades.end());

        cout << "  " << subject << ": 평균 " << fixed << setprecision(1) << avg
             << " (최저: " << *minIt << ", 최고: " << *maxIt << ")" << endl;
    }
    cout << endl;

    // --- 8. unordered_map vs map ---
    cout << "--- [8] unordered_map (해시맵) ---" << endl;
    unordered_map<string, string> dict;
    dict["apple"] = "사과";
    dict["banana"] = "바나나";
    dict["cherry"] = "체리";
    dict["dog"] = "개";
    dict["elephant"] = "코끼리";

    cout << "  [영한사전] (순서 보장 안 됨!)" << endl;
    for (const auto& [eng, kor] : dict) {
        cout << "    " << eng << " → " << kor << endl;
    }

    cout << "\n  검색: apple → " << dict["apple"] << endl;

    cout << "\n  map vs unordered_map:" << endl;
    cout << "    map:           정렬됨, 검색 O(log n), 레드-블랙 트리" << endl;
    cout << "    unordered_map: 비정렬, 검색 O(1) 평균, 해시 테이블" << endl;

    cout << "\n--- 완료 ---" << endl;
    return 0;
}
