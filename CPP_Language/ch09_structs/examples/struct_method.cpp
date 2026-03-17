// struct_method.cpp - C++ 구조체의 멤버 함수 예제
// 컴파일: g++ -std=c++17 -Wall struct_method.cpp -o struct_method

#include <iostream>
#include <string>
#include <vector>
#include <cmath>  // sqrt

using namespace std;

// ===== 1. 2D 좌표 구조체 =====
struct Point {
    double x = 0.0;  // 멤버 기본값 (C++11)
    double y = 0.0;

    // 생성자
    Point() = default;  // 기본 생성자 사용

    Point(double xVal, double yVal) : x(xVal), y(yVal) {}

    // 원점으로부터의 거리
    double distanceFromOrigin() const {
        return sqrt(x * x + y * y);
    }

    // 다른 점까지의 거리
    double distanceTo(const Point& other) const {
        double dx = x - other.x;
        double dy = y - other.y;
        return sqrt(dx * dx + dy * dy);
    }

    // 정보 출력
    void print() const {
        cout << "(" << x << ", " << y << ")";
    }
};

// ===== 2. 학생 구조체 =====
struct Student {
    string name;
    int studentId;
    vector<int> scores;  // 과목별 점수

    // 생성자
    Student(const string& n, int id) : name(n), studentId(id) {}

    // 점수 추가
    void addScore(int score) {
        scores.push_back(score);
    }

    // 평균 계산
    double average() const {
        if (scores.empty()) return 0.0;
        int sum = 0;
        for (const auto& s : scores) {
            sum += s;
        }
        return static_cast<double>(sum) / scores.size();
    }

    // 최고점
    int maxScore() const {
        if (scores.empty()) return 0;
        int max = scores[0];
        for (const auto& s : scores) {
            if (s > max) max = s;
        }
        return max;
    }

    // 학점 판정
    string grade() const {
        double avg = average();
        if (avg >= 90) return "A";
        if (avg >= 80) return "B";
        if (avg >= 70) return "C";
        if (avg >= 60) return "D";
        return "F";
    }

    // 정보 출력
    void print() const {
        cout << "학번: " << studentId << ", 이름: " << name << endl;
        cout << "  점수: ";
        for (const auto& s : scores) {
            cout << s << " ";
        }
        cout << endl;
        cout << "  평균: " << average()
             << ", 최고점: " << maxScore()
             << ", 학점: " << grade() << endl;
    }
};

// ===== 3. 직사각형 구조체 =====
struct Rectangle {
    double width;
    double height;

    Rectangle(double w, double h) : width(w), height(h) {}

    double area() const { return width * height; }
    double perimeter() const { return 2 * (width + height); }

    // 정사각형인지 판별
    bool isSquare() const { return width == height; }

    // 크기 비교 (넓이 기준)
    bool isLargerThan(const Rectangle& other) const {
        return area() > other.area();
    }

    void print() const {
        cout << width << " x " << height
             << " (넓이: " << area()
             << ", 둘레: " << perimeter() << ")";
        if (isSquare()) cout << " [정사각형]";
        cout << endl;
    }
};

// ===== 함수: 구조체를 매개변수로 받기 =====
// const 참조로 받아 불필요한 복사를 방지
void printClassroom(const vector<Student>& students) {
    cout << "\n===== 학급 명단 =====" << endl;
    for (const auto& s : students) {
        s.print();
        cout << endl;
    }
}

int main() {
    // ===== Point 사용 =====
    cout << "===== Point 구조체 =====" << endl;

    Point p1(3.0, 4.0);
    Point p2(7.0, 1.0);
    Point origin;  // (0, 0)

    cout << "p1 = "; p1.print(); cout << endl;
    cout << "p2 = "; p2.print(); cout << endl;
    cout << "원점 = "; origin.print(); cout << endl;

    cout << "p1에서 원점까지 거리: " << p1.distanceFromOrigin() << endl;
    cout << "p1에서 p2까지 거리: " << p1.distanceTo(p2) << endl;

    // ===== Student 사용 =====
    cout << "\n===== Student 구조체 =====" << endl;

    Student s1("홍길동", 2024001);
    s1.addScore(95);
    s1.addScore(87);
    s1.addScore(92);

    Student s2("김철수", 2024002);
    s2.addScore(78);
    s2.addScore(82);
    s2.addScore(69);

    Student s3("이영희", 2024003);
    s3.addScore(100);
    s3.addScore(95);
    s3.addScore(98);

    // 벡터에 학생 저장
    vector<Student> classroom = {s1, s2, s3};
    printClassroom(classroom);

    // ===== Rectangle 사용 =====
    cout << "===== Rectangle 구조체 =====" << endl;

    Rectangle r1(5.0, 3.0);
    Rectangle r2(4.0, 4.0);
    Rectangle r3(10.0, 2.0);

    cout << "r1: "; r1.print();
    cout << "r2: "; r2.print();
    cout << "r3: "; r3.print();

    cout << "\nr1이 r2보다 큰가? "
         << (r1.isLargerThan(r2) ? "예" : "아니오") << endl;
    cout << "r3이 r1보다 큰가? "
         << (r3.isLargerThan(r1) ? "예" : "아니오") << endl;

    return 0;
}
