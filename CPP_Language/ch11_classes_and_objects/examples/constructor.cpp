/**
 * Chapter 11 - 예제 2: 생성자와 소멸자 데모
 *
 * 다양한 생성자 유형과 소멸자의 동작을 확인한다.
 * - 기본 생성자
 * - 매개변수 생성자
 * - 복사 생성자
 * - 이동 생성자 (C++11)
 * - 위임 생성자
 * - 소멸자 호출 순서
 *
 * 컴파일: g++ -std=c++17 -o constructor constructor.cpp
 */

#include <iostream>
#include <string>
using namespace std;

// ============================================================
// Student 클래스: 다양한 생성자 데모
// ============================================================
class Student {
private:
    string name;
    int age;
    double* grades;    // 동적 배열 (소멸자에서 해제 필요)
    int gradeCount;

public:
    // --- 1) 기본 생성자 ---
    Student() : name("이름없음"), age(0), grades(nullptr), gradeCount(0) {
        cout << "  [기본 생성자] " << name << " 생성" << endl;
    }

    // --- 2) 매개변수 생성자 ---
    Student(string name, int age)
        : name(name), age(age), grades(nullptr), gradeCount(0) {
        cout << "  [매개변수 생성자] " << name << " (나이: " << age << ") 생성" << endl;
    }

    // --- 3) 위임 생성자: 다른 생성자를 호출 ---
    Student(string name) : Student(name, 20) {
        // Student(name, 20)을 먼저 호출한 후 실행
        cout << "  [위임 생성자] 기본 나이 20으로 설정됨" << endl;
    }

    // --- 4) 복사 생성자: 다른 객체를 복사하여 생성 ---
    Student(const Student& other)
        : name(other.name + "(복사본)"), age(other.age),
          gradeCount(other.gradeCount) {
        // 깊은 복사 (Deep Copy): 새로운 메모리를 할당하여 내용을 복사
        if (other.grades && gradeCount > 0) {
            grades = new double[gradeCount];
            for (int i = 0; i < gradeCount; i++) {
                grades[i] = other.grades[i];
            }
        } else {
            grades = nullptr;
        }
        cout << "  [복사 생성자] " << other.name << " → " << name << endl;
    }

    // --- 5) 이동 생성자 (C++11): 임시 객체의 자원을 '이동' ---
    Student(Student&& other) noexcept
        : name(std::move(other.name)), age(other.age),
          grades(other.grades), gradeCount(other.gradeCount) {
        // 원본의 포인터를 null로 만들어 이중 해제 방지
        other.grades = nullptr;
        other.gradeCount = 0;
        cout << "  [이동 생성자] " << name << " (자원 이동 완료)" << endl;
    }

    // --- 소멸자 ---
    ~Student() {
        cout << "  [소멸자] " << name << " 소멸";
        if (grades) {
            delete[] grades;
            cout << " (성적 메모리 해제)";
        }
        cout << endl;
    }

    // --- 성적 설정 ---
    void setGrades(double* g, int count) {
        if (grades) delete[] grades;  // 기존 데이터 해제

        gradeCount = count;
        grades = new double[count];
        for (int i = 0; i < count; i++) {
            grades[i] = g[i];
        }
    }

    // --- 정보 출력 ---
    void printInfo() const {
        cout << "  이름: " << name << ", 나이: " << age;
        if (grades && gradeCount > 0) {
            cout << ", 성적: [";
            for (int i = 0; i < gradeCount; i++) {
                cout << grades[i];
                if (i < gradeCount - 1) cout << ", ";
            }
            cout << "]";
        }
        cout << endl;
    }
};

// 임시 객체를 생성하여 반환하는 함수
Student createStudent() {
    Student temp("임시학생", 22);
    return temp;  // 이동 생성자 또는 RVO(Return Value Optimization) 발생
}

// ============================================================
// 메인 함수
// ============================================================
int main() {
    cout << "========================================" << endl;
    cout << "     생성자/소멸자 데모 프로그램" << endl;
    cout << "========================================\n" << endl;

    // --- 1. 기본 생성자 ---
    cout << "--- [1] 기본 생성자 ---" << endl;
    Student s1;
    s1.printInfo();
    cout << endl;

    // --- 2. 매개변수 생성자 ---
    cout << "--- [2] 매개변수 생성자 ---" << endl;
    Student s2("김철수", 19);
    s2.printInfo();
    cout << endl;

    // --- 3. 위임 생성자 ---
    cout << "--- [3] 위임 생성자 ---" << endl;
    Student s3("박영희");  // 나이는 자동으로 20
    s3.printInfo();
    cout << endl;

    // --- 4. 복사 생성자 (깊은 복사) ---
    cout << "--- [4] 복사 생성자 ---" << endl;
    double grades[] = {95.5, 88.0, 92.3};
    s2.setGrades(grades, 3);
    cout << "  원본: ";
    s2.printInfo();

    Student s4 = s2;  // 복사 생성자 호출
    cout << "  복사본: ";
    s4.printInfo();
    cout << endl;

    // --- 5. 이동 생성자 ---
    cout << "--- [5] 이동 생성자 ---" << endl;
    Student s5 = createStudent();
    s5.printInfo();
    cout << endl;

    // --- 6. 블록 스코프와 소멸자 호출 순서 ---
    cout << "--- [6] 소멸자 호출 순서 확인 ---" << endl;
    cout << "  블록 진입..." << endl;
    {
        Student a("학생A", 18);
        Student b("학생B", 19);
        Student c("학생C", 20);
        cout << "  블록 내부 - 세 객체 존재" << endl;
    }
    // 소멸 순서: c → b → a (생성의 역순!)
    cout << "  블록 탈출 완료\n" << endl;

    // --- 7. new/delete와 생성자/소멸자 ---
    cout << "--- [7] 동적 할당 ---" << endl;
    Student* ptr = new Student("동적학생", 21);
    ptr->printInfo();
    cout << "  delete 호출:" << endl;
    delete ptr;  // 명시적으로 소멸자 호출
    cout << endl;

    cout << "--- 프로그램 종료 (나머지 객체 소멸) ---" << endl;
    // s5, s4, s3, s2, s1 순서로 소멸자 호출
    return 0;
}
