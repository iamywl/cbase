# 제9장: 구조체

## 9.1 C 스타일 구조체 (복습)

```cpp
struct Point {
    int x;
    int y;
};

int main() {
    Point p1 = {10, 20};
    cout << p1.x << ", " << p1.y << endl;
    return 0;
}
```

C++에서는 `struct` 키워드 없이 타입 이름만으로 변수를 선언할 수 있다.

```cpp
// C에서는: struct Point p1;
// C++에서는: Point p1;  (struct 생략 가능)
```

---

## 9.2 C++ 구조체의 특징

C++의 구조체는 C보다 훨씬 강력하다. **멤버 함수, 생성자, 접근 제어** 등을 가질 수 있다.

### 멤버 함수

C++에서는 구조체 안에 **함수를 정의**할 수 있다.

```cpp
struct Rectangle {
    double width;
    double height;

    // 멤버 함수: 넓이 계산
    double area() const {
        return width * height;
    }

    // 멤버 함수: 둘레 계산
    double perimeter() const {
        return 2 * (width + height);
    }

    // 멤버 함수: 정보 출력
    void print() const {
        cout << "가로: " << width << ", 세로: " << height << endl;
        cout << "넓이: " << area() << ", 둘레: " << perimeter() << endl;
    }
};
```

> `const` 키워드: 이 함수가 멤버 변수를 **변경하지 않음**을 보장한다.

### 생성자 (Constructor)

구조체 객체가 생성될 때 자동으로 호출되는 특수한 멤버 함수이다.

```cpp
struct Student {
    string name;
    int age;
    double gpa;

    // 기본 생성자
    Student() : name("미정"), age(0), gpa(0.0) {}

    // 매개변수 있는 생성자
    Student(const string& n, int a, double g)
        : name(n), age(a), gpa(g) {}

    void print() const {
        cout << name << " (" << age << "세, GPA: " << gpa << ")" << endl;
    }
};

int main() {
    Student s1;                           // 기본 생성자
    Student s2("홍길동", 20, 3.8);        // 매개변수 생성자
    Student s3 = {"김철수", 21, 3.5};     // 집합 초기화 (생성자 없이도 가능)

    s1.print();  // 미정 (0세, GPA: 0)
    s2.print();  // 홍길동 (20세, GPA: 3.8)
    return 0;
}
```

### 멤버 초기화 리스트

C++11부터 멤버 변수에 **기본값**을 직접 지정할 수 있다.

```cpp
struct Config {
    int width = 800;        // 기본값 지정 (C++11)
    int height = 600;
    bool fullscreen = false;
    string title = "My App";
};

Config cfg;  // 기본값으로 초기화됨
```

---

## 9.3 구조체와 함수

### 값 전달 vs 참조 전달

```cpp
// 값 전달 (복사 발생)
void printStudent(Student s) {
    s.print();
}

// const 참조 전달 (복사 없음, 권장)
void printStudent(const Student& s) {
    s.print();
}

// 참조 전달로 값 수정
void updateGPA(Student& s, double newGPA) {
    s.gpa = newGPA;
}
```

### 구조체와 벡터

```cpp
vector<Student> classroom;
classroom.push_back(Student("홍길동", 20, 3.8));
classroom.push_back({"김철수", 21, 3.5});  // 암시적 생성

for (const auto& student : classroom) {
    student.print();
}
```

---

## 9.4 구조체 → 클래스로의 전환 예고

C++에서 `struct`와 `class`의 **유일한 차이**는 기본 접근 제어이다:
- `struct`: 기본이 `public` (모든 곳에서 접근 가능)
- `class`: 기본이 `private` (외부에서 접근 불가)

```cpp
// 구조체 (모든 멤버가 기본적으로 public)
struct StudentStruct {
    string name;    // public
    int age;        // public
    void print();   // public
};

// 클래스 (모든 멤버가 기본적으로 private)
class StudentClass {
    string name;    // private (외부 접근 불가)
    int age;        // private

public:             // public 영역 시작
    void print();   // public (외부 접근 가능)
    void setName(const string& n) { name = n; }  // setter
    string getName() const { return name; }        // getter
};
```

> 이 교재에서는 구조체의 기본 개념까지 다루며, **클래스와 본격적인 객체지향 프로그래밍**은 후속 과정에서 학습한다. 구조체에서 멤버 함수를 사용하는 것이 클래스로 가는 첫 걸음이다.
