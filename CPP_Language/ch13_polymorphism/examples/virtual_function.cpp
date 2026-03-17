/**
 * Chapter 13 - 예제 1: 가상 함수 (Shape → Circle, Rectangle)
 *
 * 도형 클래스 계층으로 다형성을 실습한다.
 * - virtual 함수와 동적 바인딩
 * - override 키워드
 * - 부모 포인터로 자식 객체 다루기
 * - 가상 소멸자의 중요성
 *
 * 컴파일: g++ -std=c++17 -o virtual_function virtual_function.cpp
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>    // unique_ptr
#include <cmath>     // M_PI
using namespace std;

// ============================================================
// 기본 클래스: Shape (도형)
// ============================================================
class Shape {
protected:
    string name;     // 도형 이름
    string color;    // 색상

public:
    Shape(string name, string color)
        : name(name), color(color) {
    }

    // 가상 소멸자: 부모 포인터로 delete할 때 자식 소멸자도 호출
    virtual ~Shape() {
        // cout << name << " 소멸" << endl;
    }

    // --- 가상 함수: 자식이 재정의 가능 ---
    virtual double getArea() const {
        return 0.0;
    }

    virtual double getPerimeter() const {
        return 0.0;
    }

    virtual void draw() const {
        cout << "  [" << name << "] 도형을 그립니다." << endl;
    }

    // 비가상 함수: 모든 도형이 공유하는 공통 동작
    void printInfo() const {
        cout << "  ┌─────────────────────────────┐" << endl;
        cout << "  │ 도형: " << name << endl;
        cout << "  │ 색상: " << color << endl;
        cout << "  │ 넓이: " << getArea() << endl;
        cout << "  │ 둘레: " << getPerimeter() << endl;
        draw();  // 가상 함수 호출 → 실제 타입의 draw()가 실행됨!
        cout << "  └─────────────────────────────┘" << endl;
    }

    string getName() const { return name; }
};

// ============================================================
// 파생 클래스: Circle (원)
// ============================================================
class Circle : public Shape {
private:
    double radius;

public:
    Circle(double radius, string color = "빨강")
        : Shape("원", color), radius(radius) {
    }

    // override: 부모의 가상 함수를 재정의
    double getArea() const override {
        return M_PI * radius * radius;
    }

    double getPerimeter() const override {
        return 2 * M_PI * radius;
    }

    void draw() const override {
        cout << "  │   ****" << endl;
        cout << "  │  *    *    반지름: " << radius << endl;
        cout << "  │ *   .  *" << endl;
        cout << "  │  *    *" << endl;
        cout << "  │   ****" << endl;
    }
};

// ============================================================
// 파생 클래스: Rectangle (사각형)
// ============================================================
class Rectangle : public Shape {
private:
    double width, height;

public:
    Rectangle(double width, double height, string color = "파랑")
        : Shape("사각형", color), width(width), height(height) {
    }

    double getArea() const override {
        return width * height;
    }

    double getPerimeter() const override {
        return 2 * (width + height);
    }

    void draw() const override {
        cout << "  │  ┌────────┐" << endl;
        cout << "  │  │        │  " << width << " x " << height << endl;
        cout << "  │  │        │" << endl;
        cout << "  │  └────────┘" << endl;
    }
};

// ============================================================
// 파생 클래스: Triangle (삼각형)
// ============================================================
class Triangle : public Shape {
private:
    double base, height;

public:
    Triangle(double base, double height, string color = "초록")
        : Shape("삼각형", color), base(base), height(height) {
    }

    double getArea() const override {
        return 0.5 * base * height;
    }

    double getPerimeter() const override {
        // 이등변 삼각형으로 가정
        double side = sqrt(height * height + (base / 2) * (base / 2));
        return base + 2 * side;
    }

    void draw() const override {
        cout << "  │      /\\      " << endl;
        cout << "  │     /  \\     밑변: " << base << ", 높이: " << height << endl;
        cout << "  │    /    \\" << endl;
        cout << "  │   /______\\" << endl;
    }
};

// ============================================================
// 다형성을 활용하는 함수들
// ============================================================

// 어떤 도형이든 받아서 처리 (다형성의 핵심!)
void describeShape(const Shape& shape) {
    cout << "\n  >> " << shape.getName()
         << "의 넓이는 " << shape.getArea()
         << ", 둘레는 " << shape.getPerimeter() << endl;
}

// 가장 큰 도형 찾기
const Shape* findLargest(const vector<unique_ptr<Shape>>& shapes) {
    const Shape* largest = nullptr;
    double maxArea = 0;

    for (const auto& s : shapes) {
        if (s->getArea() > maxArea) {
            maxArea = s->getArea();
            largest = s.get();
        }
    }
    return largest;
}

// ============================================================
// 메인 함수
// ============================================================
int main() {
    cout << "========================================" << endl;
    cout << "      가상 함수 & 다형성 데모" << endl;
    cout << "========================================\n" << endl;

    // --- 1. virtual 유무에 따른 차이 ---
    cout << "--- [1] 다형성 기본 ---" << endl;
    Circle circle(5.0);
    Rectangle rect(4.0, 6.0);
    Triangle tri(3.0, 4.0);

    // 부모 타입 참조로 자식 객체를 가리킴
    Shape& s1 = circle;
    Shape& s2 = rect;
    Shape& s3 = tri;

    // virtual 덕분에 실제 타입의 함수가 호출됨!
    cout << "  원 넓이: " << s1.getArea() << endl;
    cout << "  사각형 넓이: " << s2.getArea() << endl;
    cout << "  삼각형 넓이: " << s3.getArea() << endl;
    cout << endl;

    // --- 2. printInfo()에서의 다형성 ---
    cout << "--- [2] 도형 정보 출력 ---" << endl;
    // printInfo()는 비가상이지만 내부에서 가상함수(draw, getArea)를 호출
    circle.printInfo();
    cout << endl;
    rect.printInfo();
    cout << endl;
    tri.printInfo();
    cout << endl;

    // --- 3. 다형성 함수 활용 ---
    cout << "--- [3] 다형성 함수 ---" << endl;
    describeShape(circle);    // Circle 전달
    describeShape(rect);      // Rectangle 전달
    describeShape(tri);       // Triangle 전달
    cout << endl;

    // --- 4. 스마트 포인터 + 다형성 (실무 패턴) ---
    cout << "--- [4] 도형 컬렉션 (스마트 포인터) ---" << endl;
    vector<unique_ptr<Shape>> shapes;
    shapes.push_back(make_unique<Circle>(3.0, "빨강"));
    shapes.push_back(make_unique<Circle>(7.0, "노랑"));
    shapes.push_back(make_unique<Rectangle>(5.0, 8.0, "파랑"));
    shapes.push_back(make_unique<Rectangle>(2.0, 3.0, "초록"));
    shapes.push_back(make_unique<Triangle>(6.0, 4.0, "보라"));

    cout << "\n  [모든 도형 목록]" << endl;
    for (size_t i = 0; i < shapes.size(); i++) {
        cout << "  " << (i + 1) << ". " << shapes[i]->getName()
             << " - 넓이: " << shapes[i]->getArea() << endl;
    }

    // 가장 큰 도형 찾기
    const Shape* largest = findLargest(shapes);
    if (largest) {
        cout << "\n  >> 가장 큰 도형: " << largest->getName()
             << " (넓이: " << largest->getArea() << ")" << endl;
    }

    cout << "\n  [모든 도형 그리기]" << endl;
    for (const auto& s : shapes) {
        s->draw();   // 각 도형의 draw()가 호출됨 (다형성!)
        cout << endl;
    }

    // shapes가 스코프를 벗어나면 unique_ptr이 자동으로 메모리 해제
    // virtual 소멸자 덕분에 각 자식의 소멸자도 정상 호출

    cout << "--- 프로그램 종료 ---" << endl;
    return 0;
}
