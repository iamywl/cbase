// smart_pointer.cpp - 스마트 포인터 예제
// 컴파일: g++ -std=c++17 -Wall smart_pointer.cpp -o smart_pointer

#include <iostream>
#include <memory>   // unique_ptr, shared_ptr
#include <string>
#include <vector>

using namespace std;

// 간단한 학생 구조체 (스마트 포인터와 함께 사용)
struct Student {
    string name;
    int age;

    // 생성자
    Student(const string& n, int a) : name(n), age(a) {
        cout << "  [생성] " << name << " 학생 객체 생성됨" << endl;
    }

    // 소멸자 - 스마트 포인터가 자동으로 호출해 줌
    ~Student() {
        cout << "  [소멸] " << name << " 학생 객체 소멸됨" << endl;
    }

    void print() const {
        cout << "  이름: " << name << ", 나이: " << age << endl;
    }
};

int main() {
    // ===== 1. unique_ptr 기본 사용 =====
    cout << "===== unique_ptr 기본 =====" << endl;
    {
        // make_unique로 생성 (C++14, 권장 방식)
        unique_ptr<int> uptr = make_unique<int>(42);
        cout << "값: " << *uptr << endl;
        cout << "주소: " << uptr.get() << endl;

        // 값 변경
        *uptr = 100;
        cout << "변경 후: " << *uptr << endl;

        // 범위(블록)를 벗어나면 자동으로 delete됨
    }
    cout << "블록 종료 - 자동 해제됨\n" << endl;

    // ===== 2. unique_ptr과 구조체 =====
    cout << "===== unique_ptr + 구조체 =====" << endl;
    {
        auto student = make_unique<Student>("홍길동", 20);
        student->print();  // -> 연산자로 멤버 접근

        // unique_ptr은 복사 불가!
        // auto student2 = student;  // 오류!

        // 소유권 이전 (move)
        auto student2 = std::move(student);
        cout << "\n소유권 이전 후:" << endl;

        if (student == nullptr) {
            cout << "  student는 이제 nullptr" << endl;
        }
        student2->print();

        // student2가 블록 끝에서 소멸됨
    }
    cout << endl;

    // ===== 3. unique_ptr 동적 배열 =====
    cout << "===== unique_ptr 동적 배열 =====" << endl;
    {
        // unique_ptr로 배열 관리
        auto arr = make_unique<int[]>(5);

        for (int i = 0; i < 5; i++) {
            arr[i] = (i + 1) * 100;
        }

        cout << "배열: ";
        for (int i = 0; i < 5; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
        // 블록 끝에서 자동으로 delete[]
    }
    cout << endl;

    // ===== 4. shared_ptr 기본 사용 =====
    cout << "===== shared_ptr 기본 =====" << endl;
    {
        auto sp1 = make_shared<Student>("김철수", 21);
        cout << "참조 카운트: " << sp1.use_count() << endl;  // 1

        {
            // 공유 (참조 카운트 증가)
            shared_ptr<Student> sp2 = sp1;
            cout << "sp2 공유 후 참조 카운트: " << sp1.use_count() << endl;  // 2

            shared_ptr<Student> sp3 = sp1;
            cout << "sp3 공유 후 참조 카운트: " << sp1.use_count() << endl;  // 3

            sp2->print();
            // sp2, sp3가 이 블록에서 소멸 → 참조 카운트 감소
        }

        cout << "내부 블록 종료 후 참조 카운트: " << sp1.use_count() << endl;  // 1
        // 아직 sp1이 있으므로 객체는 살아있음

        // sp1이 블록 끝에서 소멸 → 참조 카운트 0 → 객체 해제
    }
    cout << endl;

    // ===== 5. shared_ptr과 벡터 =====
    cout << "===== shared_ptr + 벡터 =====" << endl;
    {
        vector<shared_ptr<Student>> classroom;

        classroom.push_back(make_shared<Student>("이영희", 19));
        classroom.push_back(make_shared<Student>("박민수", 20));
        classroom.push_back(make_shared<Student>("정수진", 21));

        cout << "\n교실 학생 명단:" << endl;
        for (const auto& s : classroom) {
            s->print();
        }

        cout << "\n벡터 clear 호출 → 모든 학생 소멸:" << endl;
        classroom.clear();
    }
    cout << endl;

    // ===== 6. new/delete vs 스마트 포인터 비교 =====
    cout << "===== 비교: 수동 관리 vs 스마트 포인터 =====" << endl;

    // 수동 관리 (위험할 수 있음)
    cout << "[수동 관리]" << endl;
    Student* rawPtr = new Student("수동관리", 22);
    rawPtr->print();
    delete rawPtr;  // 반드시 delete해야 함!

    cout << endl;

    // 스마트 포인터 (안전)
    cout << "[스마트 포인터]" << endl;
    {
        auto smartPtr = make_unique<Student>("자동관리", 22);
        smartPtr->print();
        // delete 불필요! 자동으로 해제됨
    }

    cout << "\n프로그램 종료" << endl;
    return 0;
}
