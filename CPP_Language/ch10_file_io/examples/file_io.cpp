// file_io.cpp - C++ 파일 입출력 예제
// 컴파일: g++ -std=c++17 -Wall file_io.cpp -o file_io

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>  // setw, setprecision

using namespace std;

// 학생 구조체
struct Student {
    string name;
    int score;
};

int main() {
    // ===== 1. 파일 쓰기 (ofstream) =====
    cout << "===== 파일 쓰기 =====" << endl;

    {
        ofstream outFile("students.txt");

        if (!outFile.is_open()) {
            cerr << "오류: students.txt 파일을 생성할 수 없습니다." << endl;
            return 1;
        }

        // 학생 데이터 쓰기
        outFile << "홍길동 95" << endl;
        outFile << "김철수 87" << endl;
        outFile << "이영희 92" << endl;
        outFile << "박민수 78" << endl;
        outFile << "정수진 88" << endl;

        outFile.close();
        cout << "students.txt 파일에 데이터를 저장했습니다." << endl;
    }

    // ===== 2. 파일 읽기 (ifstream) =====
    cout << "\n===== 파일 읽기 =====" << endl;

    {
        ifstream inFile("students.txt");

        if (!inFile.is_open()) {
            cerr << "오류: students.txt 파일을 열 수 없습니다." << endl;
            return 1;
        }

        // 구조체 벡터에 데이터 저장
        vector<Student> students;
        string name;
        int score;

        while (inFile >> name >> score) {
            students.push_back({name, score});
        }
        inFile.close();

        // 읽은 데이터 출력
        cout << left << setw(10) << "이름" << "점수" << endl;
        cout << string(20, '-') << endl;
        for (const auto& s : students) {
            cout << left << setw(10) << s.name << s.score << endl;
        }

        // 통계 계산
        int sum = 0;
        int maxScore = students[0].score;
        int minScore = students[0].score;
        string topStudent = students[0].name;
        string bottomStudent = students[0].name;

        for (const auto& s : students) {
            sum += s.score;
            if (s.score > maxScore) {
                maxScore = s.score;
                topStudent = s.name;
            }
            if (s.score < minScore) {
                minScore = s.score;
                bottomStudent = s.name;
            }
        }

        cout << "\n평균: " << fixed << setprecision(1)
             << static_cast<double>(sum) / students.size() << endl;
        cout << "최고점: " << maxScore << " (" << topStudent << ")" << endl;
        cout << "최저점: " << minScore << " (" << bottomStudent << ")" << endl;
    }

    // ===== 3. 줄 단위 읽기 (getline) =====
    cout << "\n===== 줄 단위 파일 쓰기/읽기 =====" << endl;

    {
        // 여러 줄의 텍스트 쓰기
        ofstream outFile("memo.txt");
        outFile << "C++ 파일 입출력 학습 메모" << endl;
        outFile << "============================" << endl;
        outFile << "1. ofstream으로 파일에 쓴다." << endl;
        outFile << "2. ifstream으로 파일을 읽는다." << endl;
        outFile << "3. fstream은 읽기/쓰기 모두 가능하다." << endl;
        outFile << "4. 파일을 사용한 후 반드시 닫는다." << endl;
        outFile.close();

        // 줄 단위로 읽기
        ifstream inFile("memo.txt");
        string line;
        int lineNum = 1;

        while (getline(inFile, line)) {
            cout << lineNum++ << ": " << line << endl;
        }
        inFile.close();
    }

    // ===== 4. 파일에 추가 쓰기 (append) =====
    cout << "\n===== 추가 쓰기 (append) =====" << endl;

    {
        // 기존 파일에 추가
        ofstream appendFile("students.txt", ios::app);
        appendFile << "최동훈 91" << endl;
        appendFile << "강민지 85" << endl;
        appendFile.close();

        cout << "두 명의 학생 데이터를 추가했습니다." << endl;

        // 추가된 내용 확인
        ifstream checkFile("students.txt");
        string line;
        cout << "\n전체 내용:" << endl;
        while (getline(checkFile, line)) {
            cout << "  " << line << endl;
        }
        checkFile.close();
    }

    // ===== 5. 성적 보고서 생성 =====
    cout << "\n===== 성적 보고서 생성 =====" << endl;

    {
        // 학생 데이터 다시 읽기
        ifstream inFile("students.txt");
        vector<Student> students;
        string name;
        int score;

        while (inFile >> name >> score) {
            students.push_back({name, score});
        }
        inFile.close();

        // 보고서 파일 생성
        ofstream report("report.txt");
        report << "========================================" << endl;
        report << "           성적 보고서                   " << endl;
        report << "========================================" << endl;
        report << endl;
        report << left << setw(5) << "번호"
               << setw(12) << "이름"
               << setw(8) << "점수"
               << "학점" << endl;
        report << string(35, '-') << endl;

        int sum = 0;
        for (size_t i = 0; i < students.size(); i++) {
            string grade;
            if (students[i].score >= 90) grade = "A";
            else if (students[i].score >= 80) grade = "B";
            else if (students[i].score >= 70) grade = "C";
            else grade = "F";

            report << left << setw(5) << (i + 1)
                   << setw(12) << students[i].name
                   << setw(8) << students[i].score
                   << grade << endl;

            sum += students[i].score;
        }

        report << string(35, '-') << endl;
        report << "학생 수: " << students.size() << endl;
        report << "평균 점수: " << fixed << setprecision(1)
               << static_cast<double>(sum) / students.size() << endl;
        report << "========================================" << endl;
        report.close();

        cout << "report.txt 파일에 성적 보고서를 생성했습니다." << endl;

        // 보고서 내용 출력
        ifstream readReport("report.txt");
        string line;
        while (getline(readReport, line)) {
            cout << line << endl;
        }
        readReport.close();
    }

    cout << "\n프로그램 종료. 생성된 파일: students.txt, memo.txt, report.txt" << endl;

    return 0;
}
