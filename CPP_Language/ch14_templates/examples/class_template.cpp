/**
 * Chapter 14 - 예제 2: 클래스 템플릿 (Stack 구현)
 *
 * 클래스 템플릿으로 범용 Stack을 구현한다.
 * - 기본 클래스 템플릿
 * - 비타입 템플릿 매개변수 (크기 제한)
 * - 다중 타입 매개변수 (Pair)
 * - CTAD (C++17)
 *
 * 컴파일: g++ -std=c++17 -o class_template class_template.cpp
 */

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

// ============================================================
// 1. Stack 클래스 템플릿 (동적 크기)
// ============================================================
template<typename T>
class Stack {
private:
    vector<T> data;    // 내부 저장소
    string name;       // 스택 이름 (디버깅용)

public:
    // 생성자
    Stack(string name = "Stack") : name(name) {}

    // 요소 추가 (맨 위에)
    void push(const T& value) {
        data.push_back(value);
    }

    // 요소 제거 및 반환 (맨 위에서)
    T pop() {
        if (isEmpty()) {
            throw runtime_error(name + ": 스택이 비어있습니다! (pop 불가)");
        }
        T top = data.back();
        data.pop_back();
        return top;
    }

    // 맨 위 요소 확인 (제거하지 않음)
    const T& peek() const {
        if (isEmpty()) {
            throw runtime_error(name + ": 스택이 비어있습니다! (peek 불가)");
        }
        return data.back();
    }

    // 비어있는지 확인
    bool isEmpty() const {
        return data.empty();
    }

    // 크기
    size_t size() const {
        return data.size();
    }

    // 스택 내용 출력
    void print() const {
        cout << "  " << name << " [" << data.size() << "개]: ";
        if (data.empty()) {
            cout << "(비어있음)";
        } else {
            cout << "바닥 → ";
            for (size_t i = 0; i < data.size(); i++) {
                cout << data[i];
                if (i < data.size() - 1) cout << " | ";
            }
            cout << " ← 꼭대기";
        }
        cout << endl;
    }
};

// ============================================================
// 2. FixedStack: 비타입 매개변수로 크기 제한
// ============================================================
template<typename T, int MAX_SIZE>
class FixedStack {
private:
    T data[MAX_SIZE];    // 고정 크기 배열
    int topIndex;        // 꼭대기 인덱스

public:
    FixedStack() : topIndex(-1) {}

    void push(const T& value) {
        if (topIndex >= MAX_SIZE - 1) {
            throw runtime_error("FixedStack: 스택이 가득 찼습니다! (최대: "
                                + to_string(MAX_SIZE) + ")");
        }
        data[++topIndex] = value;
    }

    T pop() {
        if (isEmpty()) {
            throw runtime_error("FixedStack: 스택이 비어있습니다!");
        }
        return data[topIndex--];
    }

    const T& peek() const {
        if (isEmpty()) {
            throw runtime_error("FixedStack: 비어있습니다!");
        }
        return data[topIndex];
    }

    bool isEmpty() const { return topIndex < 0; }
    bool isFull() const { return topIndex >= MAX_SIZE - 1; }
    int size() const { return topIndex + 1; }
    int capacity() const { return MAX_SIZE; }

    void print() const {
        cout << "  FixedStack<" << MAX_SIZE << "> [" << size() << "/"
             << MAX_SIZE << "]: ";
        for (int i = 0; i <= topIndex; i++) {
            cout << data[i];
            if (i < topIndex) cout << " | ";
        }
        if (isEmpty()) cout << "(비어있음)";
        cout << endl;
    }
};

// ============================================================
// 3. Pair 클래스 템플릿 (다중 타입 매개변수)
// ============================================================
template<typename K, typename V>
class Pair {
private:
    K key;
    V value;

public:
    Pair(K key, V value) : key(key), value(value) {}

    K getKey() const { return key; }
    V getValue() const { return value; }

    void setKey(K k) { key = k; }
    void setValue(V v) { value = v; }

    // << 연산자
    friend ostream& operator<<(ostream& os, const Pair& p) {
        os << "{" << p.key << ": " << p.value << "}";
        return os;
    }
};

// ============================================================
// 4. SimpleMap: Pair를 활용한 간단한 맵
// ============================================================
template<typename K, typename V>
class SimpleMap {
private:
    vector<Pair<K, V>> entries;

public:
    // 키-값 추가/수정
    void put(K key, V value) {
        for (auto& entry : entries) {
            if (entry.getKey() == key) {
                entry.setValue(value);
                return;
            }
        }
        entries.emplace_back(key, value);
    }

    // 키로 값 검색
    V get(K key) const {
        for (const auto& entry : entries) {
            if (entry.getKey() == key) {
                return entry.getValue();
            }
        }
        throw runtime_error("키를 찾을 수 없습니다!");
    }

    // 키 존재 여부
    bool contains(K key) const {
        for (const auto& entry : entries) {
            if (entry.getKey() == key) return true;
        }
        return false;
    }

    // 크기
    size_t size() const { return entries.size(); }

    // 출력
    void print() const {
        cout << "  {" << endl;
        for (const auto& entry : entries) {
            cout << "    " << entry << endl;
        }
        cout << "  }" << endl;
    }
};

// ============================================================
// 메인 함수
// ============================================================
int main() {
    cout << "========================================" << endl;
    cout << "      클래스 템플릿 데모 프로그램" << endl;
    cout << "========================================\n" << endl;

    // --- 1. Stack<int> ---
    cout << "--- [1] Stack<int> ---" << endl;
    Stack<int> intStack("정수스택");

    intStack.push(10);
    intStack.push(20);
    intStack.push(30);
    intStack.print();

    cout << "  peek: " << intStack.peek() << endl;
    cout << "  pop: " << intStack.pop() << endl;
    cout << "  pop: " << intStack.pop() << endl;
    intStack.print();
    cout << endl;

    // --- 2. Stack<string> ---
    cout << "--- [2] Stack<string> ---" << endl;
    Stack<string> strStack("문자열스택");

    strStack.push("첫 번째");
    strStack.push("두 번째");
    strStack.push("세 번째");
    strStack.print();

    // LIFO (Last In, First Out) 확인
    cout << "  LIFO 순서로 꺼내기:" << endl;
    while (!strStack.isEmpty()) {
        cout << "    pop: " << strStack.pop() << endl;
    }
    cout << endl;

    // --- 3. 괄호 매칭 (Stack 활용) ---
    cout << "--- [3] 괄호 매칭 검사 (Stack 활용) ---" << endl;
    auto checkBrackets = [](const string& expr) {
        Stack<char> stack("괄호스택");
        for (char c : expr) {
            if (c == '(' || c == '[' || c == '{') {
                stack.push(c);
            } else if (c == ')' || c == ']' || c == '}') {
                if (stack.isEmpty()) return false;
                char open = stack.pop();
                if ((c == ')' && open != '(') ||
                    (c == ']' && open != '[') ||
                    (c == '}' && open != '{')) {
                    return false;
                }
            }
        }
        return stack.isEmpty();
    };

    string exprs[] = {"(a + b) * [c - d]", "((a + b)", "{[()]}", "([)]"};
    for (const auto& expr : exprs) {
        cout << "  \"" << expr << "\" → "
             << (checkBrackets(expr) ? "올바름" : "오류!") << endl;
    }
    cout << endl;

    // --- 4. FixedStack (크기 제한) ---
    cout << "--- [4] FixedStack<double, 3> ---" << endl;
    FixedStack<double, 3> fixedStack;

    fixedStack.push(1.1);
    fixedStack.push(2.2);
    fixedStack.push(3.3);
    fixedStack.print();

    try {
        cout << "  4번째 push 시도... ";
        fixedStack.push(4.4);  // 오류 발생!
    } catch (const runtime_error& e) {
        cout << e.what() << endl;
    }
    cout << endl;

    // --- 5. Pair ---
    cout << "--- [5] Pair<K, V> ---" << endl;
    Pair<string, int> score("김철수", 95);
    Pair<int, string> code(404, "Not Found");

    cout << "  " << score << endl;
    cout << "  " << code << endl;
    cout << endl;

    // --- 6. SimpleMap ---
    cout << "--- [6] SimpleMap<string, int> (학생 성적) ---" << endl;
    SimpleMap<string, int> grades;
    grades.put("김철수", 95);
    grades.put("이영희", 88);
    grades.put("박민수", 92);
    grades.put("정수진", 100);

    grades.print();

    cout << "  김철수 성적: " << grades.get("김철수") << endl;
    cout << "  정수진 존재? " << (grades.contains("정수진") ? "예" : "아니오") << endl;
    cout << "  홍길동 존재? " << (grades.contains("홍길동") ? "예" : "아니오") << endl;

    // 값 수정
    grades.put("김철수", 97);
    cout << "  김철수 성적 수정 후: " << grades.get("김철수") << endl;
    cout << endl;

    // --- 7. Stack<Pair> (조합) ---
    cout << "--- [7] 템플릿 조합: Stack<Pair<string, int>> ---" << endl;
    Stack<Pair<string, int>> historyStack("작업이력");

    historyStack.push(Pair<string, int>("파일 열기", 1));
    historyStack.push(Pair<string, int>("텍스트 입력", 2));
    historyStack.push(Pair<string, int>("저장", 3));
    historyStack.print();

    cout << "  되돌리기(Undo): " << historyStack.pop() << endl;
    cout << "  되돌리기(Undo): " << historyStack.pop() << endl;
    historyStack.print();
    cout << endl;

    cout << "--- 완료 ---" << endl;
    return 0;
}
