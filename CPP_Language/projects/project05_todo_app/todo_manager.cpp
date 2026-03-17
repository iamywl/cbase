/**
 * TodoManager 클래스 구현
 *
 * STL 알고리즘을 적극 활용한다:
 * - sort: 정렬
 * - find_if: 조건부 검색
 * - count_if: 조건부 개수
 * - remove_if: 조건부 삭제
 * - partition: 분류
 */

#include "todo_manager.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <numeric>

// ============================================================
// private 헬퍼
// ============================================================

int TodoManager::findIndexById(int id) const {
    for (size_t i = 0; i < todos.size(); i++) {
        if (todos[i].getId() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// ============================================================
// 생성자
// ============================================================

TodoManager::TodoManager(string dataFile)
    : nextId(1), dataFile(dataFile) {
    loadFromFile();
}

// ============================================================
// 할 일 관리
// ============================================================

// 추가
void TodoManager::addTodo(const string& title, const string& desc,
                           Priority priority) {
    todos.emplace_back(nextId++, title, desc, priority);

    cout << "\n  [추가 완료] " << title
         << " [" << priorityToString(priority) << "]" << endl;
}

// 삭제
bool TodoManager::removeTodo(int id) {
    int idx = findIndexById(id);
    if (idx == -1) {
        cout << "  [오류] ID " << id << "을(를) 찾을 수 없습니다." << endl;
        return false;
    }

    string title = todos[idx].getTitle();
    todos.erase(todos.begin() + idx);
    cout << "  [삭제 완료] \"" << title << "\"가 삭제되었습니다." << endl;
    return true;
}

// 완료/미완료 토글
bool TodoManager::toggleComplete(int id) {
    int idx = findIndexById(id);
    if (idx == -1) {
        cout << "  [오류] ID " << id << "을(를) 찾을 수 없습니다." << endl;
        return false;
    }

    if (todos[idx].isCompleted()) {
        todos[idx].markIncomplete();
        cout << "  [변경] \"" << todos[idx].getTitle()
             << "\" → 미완료로 변경" << endl;
    } else {
        todos[idx].markComplete();
        cout << "  [완료!] \"" << todos[idx].getTitle()
             << "\" 완료 처리되었습니다!" << endl;
    }
    return true;
}

// ============================================================
// 조회
// ============================================================

// 전체 목록
void TodoManager::printAll() const {
    if (todos.empty()) {
        cout << "\n  할 일 목록이 비어있습니다. 새 할 일을 추가해보세요!" << endl;
        return;
    }

    cout << "\n  ──────────────────────────────────────────" << endl;
    cout << "   #   상태  우선순위  제목" << endl;
    cout << "  ──────────────────────────────────────────" << endl;

    for (const auto& todo : todos) {
        todo.printShort();
    }

    cout << "  ──────────────────────────────────────────" << endl;
    cout << "  총 " << todos.size() << "개"
         << " (완료: " << getCompletedCount()
         << ", 미완료: " << getIncompleteCount() << ")" << endl;
}

// 우선순위별 정렬 보기
void TodoManager::printByPriority() const {
    if (todos.empty()) {
        cout << "\n  할 일 목록이 비어있습니다." << endl;
        return;
    }

    // 복사본을 만들어 정렬 (원본 유지)
    vector<Todo> sorted = todos;

    // 정렬: 미완료 우선, 그 안에서 우선순위순
    sort(sorted.begin(), sorted.end(),
         [](const Todo& a, const Todo& b) {
             // 미완료가 먼저
             if (a.isCompleted() != b.isCompleted()) {
                 return !a.isCompleted();
             }
             // 같은 상태 내에서 우선순위순 (HIGH=1 < MEDIUM=2 < LOW=3)
             return static_cast<int>(a.getPriority()) <
                    static_cast<int>(b.getPriority());
         });

    cout << "\n  [우선순위별 정렬]" << endl;
    cout << "  ──────────────────────────────────────────" << endl;

    Priority lastPriority = Priority::HIGH;
    bool first = true;

    for (const auto& todo : sorted) {
        if (first || todo.getPriority() != lastPriority) {
            if (!first) cout << endl;
            if (!todo.isCompleted()) {
                cout << "  --- " << priorityToString(todo.getPriority())
                     << " ---" << endl;
            } else {
                cout << "  --- 완료됨 ---" << endl;
            }
            lastPriority = todo.getPriority();
            first = false;
        }
        todo.printShort();
    }
    cout << "  ──────────────────────────────────────────" << endl;
}

// 완료된 항목만
void TodoManager::printCompleted() const {
    cout << "\n  [완료된 할 일]" << endl;
    bool found = false;
    for (const auto& todo : todos) {
        if (todo.isCompleted()) {
            todo.printShort();
            found = true;
        }
    }
    if (!found) cout << "  완료된 항목이 없습니다." << endl;
}

// 미완료 항목만
void TodoManager::printIncomplete() const {
    cout << "\n  [미완료 할 일]" << endl;
    bool found = false;
    for (const auto& todo : todos) {
        if (!todo.isCompleted()) {
            todo.printShort();
            found = true;
        }
    }
    if (!found) cout << "  모든 할 일을 완료했습니다!" << endl;
}

// 상세 보기
void TodoManager::printDetail(int id) const {
    int idx = findIndexById(id);
    if (idx == -1) {
        cout << "  [오류] ID " << id << "을(를) 찾을 수 없습니다." << endl;
        return;
    }
    todos[idx].printDetail();
}

// ============================================================
// 검색
// ============================================================

vector<const Todo*> TodoManager::search(const string& keyword) const {
    vector<const Todo*> results;

    for (const auto& todo : todos) {
        // 제목 또는 설명에 키워드가 포함되어 있으면 결과에 추가
        if (todo.getTitle().find(keyword) != string::npos ||
            todo.getDescription().find(keyword) != string::npos) {
            results.push_back(&todo);
        }
    }

    return results;
}

// ============================================================
// 정리
// ============================================================

// 완료된 항목 모두 삭제
int TodoManager::clearCompleted() {
    int before = static_cast<int>(todos.size());

    // remove_if + erase 패턴 (STL 관용구)
    todos.erase(
        remove_if(todos.begin(), todos.end(),
                  [](const Todo& t) { return t.isCompleted(); }),
        todos.end()
    );

    int removed = before - static_cast<int>(todos.size());
    cout << "  [정리 완료] " << removed << "개의 완료된 항목이 삭제되었습니다." << endl;
    return removed;
}

// ============================================================
// 통계
// ============================================================

void TodoManager::printStats() const {
    int total = getTotalCount();
    int done = getCompletedCount();
    int pending = getIncompleteCount();

    cout << "\n  ════════════════════════════════" << endl;
    cout << "           TODO 통계" << endl;
    cout << "  ════════════════════════════════" << endl;
    cout << "  총 할 일:    " << total << "개" << endl;
    cout << "  완료:        " << done << "개" << endl;
    cout << "  미완료:      " << pending << "개" << endl;

    if (total > 0) {
        double rate = static_cast<double>(done) / total * 100;
        cout << "  달성률:      " << fixed << setprecision(1)
             << rate << "%" << endl;

        // 진행률 바
        int barLen = 20;
        int filled = static_cast<int>(rate / 100 * barLen);
        cout << "  진행 상황:   [";
        for (int i = 0; i < barLen; i++) {
            cout << (i < filled ? "#" : "-");
        }
        cout << "] " << setprecision(0) << rate << "%" << endl;
    }

    // 우선순위별 통계
    int highCount = count_if(todos.begin(), todos.end(),
        [](const Todo& t) { return t.getPriority() == Priority::HIGH && !t.isCompleted(); });
    int medCount = count_if(todos.begin(), todos.end(),
        [](const Todo& t) { return t.getPriority() == Priority::MEDIUM && !t.isCompleted(); });
    int lowCount = count_if(todos.begin(), todos.end(),
        [](const Todo& t) { return t.getPriority() == Priority::LOW && !t.isCompleted(); });

    cout << "\n  [미완료 우선순위 분포]" << endl;
    cout << "  높음:   ";
    for (int i = 0; i < highCount; i++) cout << "!!";
    cout << " " << highCount << "개" << endl;
    cout << "  보통:   ";
    for (int i = 0; i < medCount; i++) cout << "##";
    cout << " " << medCount << "개" << endl;
    cout << "  낮음:   ";
    for (int i = 0; i < lowCount; i++) cout << "..";
    cout << " " << lowCount << "개" << endl;

    cout << "  ════════════════════════════════" << endl;
}

// ============================================================
// 파일 입출력
// ============================================================

bool TodoManager::saveToFile() const {
    ofstream file(dataFile);
    if (!file.is_open()) {
        cout << "  [오류] 파일 저장 실패: " << dataFile << endl;
        return false;
    }

    // 첫 줄: 다음 ID
    file << nextId << endl;

    // 각 Todo 데이터
    for (const auto& todo : todos) {
        file << todo.serialize() << endl;
    }

    file.close();
    cout << "  [저장 완료] " << todos.size() << "개 항목이 저장되었습니다." << endl;
    return true;
}

bool TodoManager::loadFromFile() {
    ifstream file(dataFile);
    if (!file.is_open()) {
        return false;  // 파일이 없으면 새로 시작
    }

    file >> nextId;
    file.ignore();

    string line;
    todos.clear();
    while (getline(file, line)) {
        if (!line.empty()) {
            todos.push_back(Todo::deserialize(line));
        }
    }

    file.close();
    return true;
}

// ============================================================
// 기타
// ============================================================

int TodoManager::getTotalCount() const {
    return static_cast<int>(todos.size());
}

int TodoManager::getCompletedCount() const {
    return static_cast<int>(
        count_if(todos.begin(), todos.end(),
                 [](const Todo& t) { return t.isCompleted(); })
    );
}

int TodoManager::getIncompleteCount() const {
    return getTotalCount() - getCompletedCount();
}
