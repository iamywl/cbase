#ifndef TODO_H
#define TODO_H

/**
 * Todo 클래스 선언
 *
 * 하나의 할 일 항목을 나타내는 클래스이다.
 * enum class를 사용하여 우선순위를 타입 안전하게 관리한다.
 */

#include <string>
#include <vector>
#include <iostream>
#include <ctime>
using namespace std;

// ============================================================
// 우선순위 열거형 (enum class)
// ============================================================
enum class Priority {
    HIGH = 1,     // 높음
    MEDIUM = 2,   // 보통
    LOW = 3       // 낮음
};

// 우선순위를 문자열로 변환
inline string priorityToString(Priority p) {
    switch (p) {
        case Priority::HIGH:   return "높음";
        case Priority::MEDIUM: return "보통";
        case Priority::LOW:    return "낮음";
        default:               return "알수없음";
    }
}

// 정수를 우선순위로 변환
inline Priority intToPriority(int n) {
    switch (n) {
        case 1:  return Priority::HIGH;
        case 2:  return Priority::MEDIUM;
        case 3:  return Priority::LOW;
        default: return Priority::MEDIUM;
    }
}

// ============================================================
// Todo 클래스
// ============================================================
class Todo {
private:
    int id;                // 고유 ID
    string title;          // 제목
    string description;    // 설명
    Priority priority;     // 우선순위
    bool completed;        // 완료 여부
    string createdDate;    // 생성일
    string completedDate;  // 완료일

    // 현재 시간 문자열 반환
    static string getCurrentTime() {
        time_t now = time(nullptr);
        struct tm* t = localtime(&now);
        char buf[20];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", t);
        return string(buf);
    }

public:
    // 생성자
    Todo(int id, string title, string desc, Priority priority)
        : id(id), title(title), description(desc),
          priority(priority), completed(false) {
        createdDate = getCurrentTime();
    }

    // 파일 복원용 생성자 (모든 필드 지정)
    Todo(int id, string title, string desc, Priority priority,
         bool completed, string created, string completedAt)
        : id(id), title(title), description(desc),
          priority(priority), completed(completed),
          createdDate(created), completedDate(completedAt) {
    }

    // --- 완료 처리 ---
    void markComplete() {
        completed = true;
        completedDate = getCurrentTime();
    }

    void markIncomplete() {
        completed = false;
        completedDate = "";
    }

    // --- Getter ---
    int getId() const { return id; }
    string getTitle() const { return title; }
    string getDescription() const { return description; }
    Priority getPriority() const { return priority; }
    bool isCompleted() const { return completed; }
    string getCreatedDate() const { return createdDate; }
    string getCompletedDate() const { return completedDate; }

    // --- Setter ---
    void setTitle(const string& t) { title = t; }
    void setDescription(const string& d) { description = d; }
    void setPriority(Priority p) { priority = p; }

    // --- 한 줄 요약 출력 ---
    void printShort() const {
        cout << "  " << id << ".  "
             << (completed ? "[v]" : "[ ]") << "  "
             << "[" << priorityToString(priority) << "]  "
             << title << endl;
    }

    // --- 상세 출력 ---
    void printDetail() const {
        cout << "  ┌────────────────────────────────┐" << endl;
        cout << "  │ ID:       " << id << endl;
        cout << "  │ 제목:     " << title << endl;
        cout << "  │ 설명:     " << description << endl;
        cout << "  │ 우선순위: " << priorityToString(priority) << endl;
        cout << "  │ 상태:     " << (completed ? "완료" : "미완료") << endl;
        cout << "  │ 생성일:   " << createdDate << endl;
        if (completed) {
            cout << "  │ 완료일:   " << completedDate << endl;
        }
        cout << "  └────────────────────────────────┘" << endl;
    }

    // --- 직렬화 (파일 저장용) ---
    // 형식: id|title|desc|priority|completed|created|completedDate
    string serialize() const {
        return to_string(id) + "|" + title + "|" + description + "|" +
               to_string(static_cast<int>(priority)) + "|" +
               to_string(completed ? 1 : 0) + "|" +
               createdDate + "|" + completedDate;
    }

    // --- 역직렬화 ---
    static Todo deserialize(const string& data) {
        // "|" 기준으로 파싱
        size_t pos = 0;
        vector<string> parts;
        string s = data;

        while (true) {
            size_t found = s.find('|', pos);
            if (found == string::npos) {
                parts.push_back(s.substr(pos));
                break;
            }
            parts.push_back(s.substr(pos, found - pos));
            pos = found + 1;
        }

        if (parts.size() >= 7) {
            return Todo(
                stoi(parts[0]),                         // id
                parts[1],                               // title
                parts[2],                               // description
                intToPriority(stoi(parts[3])),          // priority
                parts[4] == "1",                        // completed
                parts[5],                               // createdDate
                parts[6]                                // completedDate
            );
        }

        return Todo(0, "오류", "파싱 실패", Priority::LOW);
    }
};

#endif // TODO_H
